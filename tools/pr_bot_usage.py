#!/usr/bin/env python3
"""Token use of the pr-bot's review calls: parse what each CLI reports, log it, and sum the log.

    python3 tools/pr_bot_usage.py [--since 24h] [--root CHECKOUT | --log FILE]

The bot appends one JSON line per model call to <checkout>/.local/pr-bot/usage.jsonl; this command only reads it.
Counting never decides a review: a report that cannot be parsed is logged with null counts and a reason.

`input_tokens` includes cached input, and `total_tokens` is input plus output. Reasoning is part of output.
"""
import argparse
import collections
import datetime
import json
import os
from pathlib import Path
import re
import sys
import threading
import time

ROOT = Path(__file__).resolve().parents[1]
LOG_NAME = 'usage.jsonl'
COUNTS = ('input_tokens', 'cached_input_tokens', 'cache_write_input_tokens', 'output_tokens',
          'reasoning_output_tokens', 'total_tokens')
# The bot names a review's output file pr<number>-<head>.txt, with -c<index> for one chunk of a large PR.
REVIEW_FILE = re.compile(r'pr(\d+)-([0-9a-f]{6,40})(?:-c(\d+))?\.txt')
# What `codex exec` prints on stderr without --json. It leaves cached input out.
CODEX_TEXT_TOTAL = re.compile(r'^tokens used\r?\n[ \t]*([0-9][0-9,]*)[ \t]*\r?$', re.M)
PERIOD = re.compile(r'(\d+)([mhd])')


def counts(**known):
    return {name: known.get(name) for name in COUNTS}


def whole(value):
    return value if isinstance(value, int) and not isinstance(value, bool) and value >= 0 else None


def json_objects(text):
    """The lines of `text` that are JSON objects."""
    for line in text.splitlines():
        if line.startswith('{'):
            try:
                value = json.loads(line)
            except ValueError:
                continue
            if isinstance(value, dict):
                yield value


def codex_errors(stdout, stderr):
    """The errors of a codex run as `ERROR...` lines: from stderr, and from the stdout events --json writes instead."""
    errors = [line for line in stderr.decode(errors='replace').splitlines() if line.startswith('ERROR')]
    for event in json_objects(stdout.decode(errors='replace')):
        if event.get('type') == 'error':
            message = event.get('message')
        elif event.get('type') == 'turn.failed' and isinstance(event.get('error'), dict):
            message = event['error'].get('message')
        else:
            continue
        if isinstance(message, str) and message.strip():
            errors.append('ERROR: ' + ' '.join(message.split()))
    return errors


def codex_usage(stdout, stderr):
    """(counts, reason): from the last `turn.completed` event of --json, else the stderr total."""
    for event in reversed(list(json_objects(stdout.decode(errors='replace')))):
        usage = event.get('usage')
        if event.get('type') != 'turn.completed' or not isinstance(usage, dict):
            continue
        given, made = whole(usage.get('input_tokens')), whole(usage.get('output_tokens'))
        if given is not None and made is not None:
            return counts(input_tokens=given, output_tokens=made, total_tokens=given + made,
                          cached_input_tokens=whole(usage.get('cached_input_tokens')),
                          cache_write_input_tokens=whole(usage.get('cache_write_input_tokens')),
                          reasoning_output_tokens=whole(usage.get('reasoning_output_tokens'))), None
    totals = CODEX_TEXT_TOTAL.findall(stderr.decode(errors='replace'))
    if totals:
        return counts(total_tokens=int(totals[-1].replace(',', ''))), 'text total only; it excludes cached input'
    return counts(), 'codex reported no usage'


def claude_result(stdout):
    """The `result` object of `claude -p --output-format json`, or None when the output is something else."""
    raw = stdout.decode(errors='replace').strip()
    # The last line alone covers a notice printed ahead of the JSON; a list is the verbose form.
    for candidate in (raw, raw.rsplit('\n', 1)[-1]):
        try:
            value = json.loads(candidate)
        except ValueError:
            continue
        for item in reversed(value if isinstance(value, list) else [value]):
            if isinstance(item, dict) and item.get('type') == 'result':
                return item
    return None


def claude_reply(stdout):
    """(text, failure): the text `--output-format text` would have printed, or why the CLI reports an error.

    Output that is not a result object is passed through unchanged, so a format change loses the counts and
    not the review.
    """
    event = claude_result(stdout)
    if event is None:
        return stdout.decode(errors='replace'), None
    result = event.get('result')
    if event.get('is_error') or not isinstance(result, str):
        why = result if isinstance(result, str) and result.strip() else str(event.get('subtype') or 'error')
        return None, why.strip().splitlines()[-1][:200]
    return result + '\n', None


def claude_usage(stdout):
    """(counts, list-price cost in USD, reason). `modelUsage` covers every model the run used, so it comes first."""
    event = claude_result(stdout)
    if event is None:
        return counts(), None, 'claude output is not a JSON result'
    cost = event.get('total_cost_usd')
    cost = cost if isinstance(cost, (int, float)) and not isinstance(cost, bool) else None
    by_model = event.get('modelUsage')
    rows = [(row.get('inputTokens'), row.get('cacheCreationInputTokens'), row.get('cacheReadInputTokens'),
             row.get('outputTokens'), row.get('thinkingTokens'))
            for row in (by_model.values() if isinstance(by_model, dict) else ()) if isinstance(row, dict)]
    usage = event.get('usage')
    if not rows and isinstance(usage, dict):
        details = usage.get('output_tokens_details')
        rows = [(usage.get('input_tokens'), usage.get('cache_creation_input_tokens'),
                 usage.get('cache_read_input_tokens'), usage.get('output_tokens'),
                 details.get('thinking_tokens') if isinstance(details, dict) else None)]
    if not rows or any(whole(row[0]) is None or whole(row[3]) is None for row in rows):
        return counts(), cost, 'claude reported no usage'
    fresh, written, read, made, thought = (sum(whole(row[i]) or 0 for row in rows) for i in range(5))
    given = fresh + written + read
    return counts(input_tokens=given, cached_input_tokens=read, cache_write_input_tokens=written,
                  output_tokens=made, reasoning_output_tokens=thought, total_tokens=given + made), cost, None


class TokenMeter:
    """Tokens since the last report and since this process started, for the poll's report line."""

    def __init__(self, clock=time.time):
        self.clock, self.lock = clock, threading.Lock()
        self.since = clock()
        self.window, self.total = collections.Counter(), collections.Counter()

    def add(self, entry):
        tokens = entry.get('total_tokens')
        with self.lock:
            for tally in (self.window, self.total):
                tally.update(calls=1, tokens=tokens or 0, cached=entry.get('cached_input_tokens') or 0,
                             uncounted=int(tokens is None))

    @staticmethod
    def words(tally):
        missing = f', {tally["uncounted"]} without a count' if tally['uncounted'] else ''
        return f'{tally["tokens"]} ({tally["cached"]} cached; calls: {tally["calls"]}{missing})'

    def report(self):
        """The window's totals and the running totals; the window then starts again."""
        with self.lock:
            minutes = (self.clock() - self.since) / 60
            line = f'model tokens in {minutes:.0f} min: {self.words(self.window)}; since start: {self.words(self.total)}'
            self.since, self.window = self.clock(), collections.Counter()
            return line


WRITE_LOCK = threading.Lock()


def append(log, entry):
    log = Path(log)
    log.parent.mkdir(parents=True, exist_ok=True)
    with WRITE_LOCK, open(log, 'a', encoding='utf-8') as handle:
        handle.write(json.dumps(entry) + '\n')


def record(meter, log, reviewer, model, effort, out, seconds, result=None, why=None):
    """Count and log one call; returns the line the bot prints. `result` is None for a call that never returned.

    Never raises: accounting does not decide a review.
    """
    try:
        usage, cost, reason = counts(), None, why
        ok = result is not None and result.returncode == 0
        if result is not None:
            try:
                if reviewer == 'codex':
                    usage, reason = codex_usage(result.stdout, result.stderr)
                else:
                    usage, cost, reason = claude_usage(result.stdout)
                    ok = ok and claude_reply(result.stdout)[1] is None
            except Exception as exc:  # whatever a CLI prints, the call is still logged
                reason = f'usage not parsed ({type(exc).__name__})'
            if result.returncode:
                reason = f'exit {result.returncode}' + (f'; {reason}' if reason else '')
        name = REVIEW_FILE.fullmatch(Path(out).name)
        entry = {'time': datetime.datetime.now(datetime.timezone.utc).isoformat(timespec='seconds'),
                 'reviewer': reviewer, 'model': model, 'effort': effort,
                 'pr': int(name[1]) if name else None, 'head': name[2] if name else None,
                 'chunk': int(name[3]) if name and name[3] else None,
                 'wall_seconds': round(seconds, 1), 'ok': ok, **usage, 'cost_usd': cost, 'reason': reason}
        meter.add(entry)
        where = f' pr {entry["pr"]}' if entry['pr'] else ''
        where += f' chunk {entry["chunk"]}' if entry['chunk'] is not None else ''
        tokens = (f'{entry["total_tokens"]} tokens' if entry['total_tokens'] is not None
                  else f'no token count ({reason})')
        line = f'usage: {reviewer} {model}{where}: {tokens}, {seconds:.0f}s'
        append(log, entry)
        return line
    except Exception as exc:
        return f'usage: {reviewer} call not recorded ({type(exc).__name__}: {str(exc)[:160]})'


def period(text):
    found = PERIOD.fullmatch(text)
    if not found or not int(found[1]):
        raise argparse.ArgumentTypeError('give a positive number with m, h or d, for example 30m, 24h or 7d')
    return int(found[1]) * {'m': 60, 'h': 3600, 'd': 86400}[found[2]]


def read_log(path):
    """([(end time as epoch seconds, entry)], number of unreadable lines)."""
    entries, bad = [], 0
    with open(path, encoding='utf-8', errors='replace') as handle:
        for line in handle:
            if not line.strip():
                continue
            try:
                entry = json.loads(line)
                entries.append((datetime.datetime.fromisoformat(entry['time']).timestamp(), entry))
            except (ValueError, KeyError, TypeError):
                bad += 1
    return entries, bad


def summary(entries, now, since=None):
    """The report lines. The hourly rate is over the period asked for, or over the log's age when that is shorter."""
    chosen = [(at, e) for at, e in entries if since is None or at >= now - since]
    if not chosen:
        return ['no model calls in this period']
    began = min(at - (e.get('wall_seconds') or 0) for at, e in entries)
    if since is not None:
        began = max(began, now - since)
    hours = max(now - began, 60) / 3600
    groups = collections.defaultdict(collections.Counter)
    for _, e in chosen:
        for key in ((str(e.get('reviewer')), str(e.get('model'))), ('all', '')):
            groups[key].update(calls=1, uncounted=int(whole(e.get('total_tokens')) is None),
                               **{name: whole(e.get(name)) or 0 for name in COUNTS})
    head = ('reviewer', 'model', 'calls', 'no count', 'input', 'cached', 'output', 'total', 'tokens/hour')
    rows = [head]
    for key in sorted(groups, key=lambda k: (k[0] == 'all', k)):
        t = groups[key]
        rows.append((*key, str(t['calls']), str(t['uncounted']), f'{t["input_tokens"]:,}',
                     f'{t["cached_input_tokens"]:,}', f'{t["output_tokens"]:,}', f'{t["total_tokens"]:,}',
                     f'{t["total_tokens"] / hours:,.0f}'))
    widths = [max(len(row[i]) for row in rows) for i in range(len(head))]
    return [f'rate over the last {hours:.2f} hours'] + [
        '  '.join(cell.ljust(w) if i < 2 else cell.rjust(w) for i, (cell, w) in enumerate(zip(row, widths)))
        for row in rows]


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--since', type=period, help='only calls that ended in this period, for example 30m, 24h or 7d')
    where = p.add_mutually_exclusive_group()
    where.add_argument('--root', type=Path, help='checkout holding .local (default $SR_BOT_ROOT, else this one)')
    where.add_argument('--log', type=Path, help='the usage log itself')
    a = p.parse_args(argv)
    log = a.log or Path(a.root or os.environ.get('SR_BOT_ROOT') or ROOT) / '.local/pr-bot' / LOG_NAME
    try:
        entries, bad = read_log(log)
    except OSError as exc:
        print(f'pr-bot usage: cannot read {log}: {exc.strerror}', file=sys.stderr)
        return 1
    print('\n'.join(summary(entries, time.time(), a.since)))
    if bad:
        print(f'unreadable lines skipped: {bad}')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
