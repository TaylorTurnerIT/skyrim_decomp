"""The bot pins a new origin/main itself (MainWatcher) and the service asks for it only when auto-deploying."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import pr_bot_deploy  # noqa: E402
import pr_bot_service as service  # noqa: E402

ENV = {**os.environ, 'GIT_AUTHOR_NAME': 'f', 'GIT_AUTHOR_EMAIL': 'f@example.invalid',
       'GIT_COMMITTER_NAME': 'f', 'GIT_COMMITTER_EMAIL': 'f@example.invalid'}


def git(cwd, *args):
    return subprocess.run(['git', *args], cwd=cwd, capture_output=True, text=True, check=True, env=ENV).stdout.strip()


class WatcherTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name)
        self.origin = self.dir / 'origin'
        self.source = self.dir / 'source'
        self.origin.mkdir()
        git(self.origin, 'init', '-q', '-b', 'main')
        self.first = self.commit('first')
        git(self.dir, 'clone', '-q', str(self.origin), str(self.source))
        self.pin = self.dir / 'approved-revision'
        self.pin.write_text(self.first + '\n')
        self.deployed, self.logged = [], []

    def commit(self, name):
        (self.origin / name).write_text(name)
        git(self.origin, 'add', '.')
        git(self.origin, 'commit', '-q', '-m', name)
        return git(self.origin, 'rev-parse', 'HEAD')

    def watcher(self, fail=False):
        def deploy(revision, root, source, python, pin, sample_limit):
            self.deployed.append(revision)
            if fail:
                raise ValueError('dry run failed; candidate was not deployed')
            pr_bot_deploy.write_pin(pin, revision)
        return pr_bot_deploy.MainWatcher(self.dir, self.source, sys.executable, self.pin, 10, deploy_fn=deploy,
                                         log=lambda *a, **k: self.logged.append(a[0]))

    def test_an_unchanged_origin_costs_no_replay(self):
        watcher = self.watcher()
        self.assertEqual(watcher.check(), 'current')
        self.assertEqual(self.deployed, [])

    def test_a_new_origin_head_is_replayed_and_pinned_once(self):
        watcher = self.watcher()
        second = self.commit('second')
        self.assertEqual(watcher.check(), 'pinned')
        self.assertEqual(self.pin.read_text().strip(), second)
        self.assertEqual(watcher.check(), 'current')
        self.assertEqual(self.deployed, [second])
        self.assertIn(second[:10], self.logged[0])

    def test_a_failed_replay_is_not_repeated_until_origin_moves(self):
        watcher = self.watcher(fail=True)
        second = self.commit('second')
        self.assertEqual([watcher.check() for _ in range(3)], ['failed'] * 3)
        self.assertEqual(self.deployed, [second])
        self.assertEqual(self.pin.read_text().strip(), self.first)
        third = self.commit('third')
        self.assertEqual(watcher.check(), 'failed')
        self.assertEqual(self.deployed, [second, third])

    def test_an_unreachable_origin_is_reported_and_changes_nothing(self):
        watcher = self.watcher()
        git(self.source, 'remote', 'set-url', 'origin', str(self.dir / 'missing'))
        self.assertEqual(watcher.check(), 'unreachable')
        self.assertEqual(self.deployed, [])

    def test_a_missing_pin_file_is_pinned(self):
        watcher = self.watcher()
        self.pin.unlink()
        self.assertEqual(watcher.check(), 'pinned')
        self.assertEqual(self.pin.read_text().strip(), self.first)


class WatchHoldTests(unittest.TestCase):
    def test_only_an_explicit_zero_holds_the_pinned_revision(self):
        sys.path.insert(0, str(ROOT / 'tools'))
        import pr_bot
        self.assertTrue(pr_bot.watch_main_held({'SR_BOT_WATCH_MAIN': '0'}))
        self.assertTrue(pr_bot.watch_main_held({'SR_BOT_WATCH_MAIN': ' 0 '}))
        for env in ({}, {'SR_BOT_WATCH_MAIN': ''}, {'SR_BOT_WATCH_MAIN': '1'}, {'SR_BOT_WATCH_MAIN': 'no'}):
            self.assertFalse(pr_bot.watch_main_held(env))


class ServiceArgumentsTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.source = self.root / 'src'
        for path in (self.root, self.source):
            path.mkdir(exist_ok=True)
        git(self.source, 'init', '-q', '-b', 'main')
        (self.source / 'tools').mkdir()
        (self.source / 'tools/pr_bot.py').write_text('')
        git(self.source, 'add', '.')
        git(self.source, 'commit', '-q', '-m', 'x')
        self.head = git(self.source, 'rev-parse', 'HEAD')
        (self.root / 'approved-revision').write_text(self.head + '\n')

    def config(self, auto_deploy):
        path = self.root / 'service.toml'
        path.write_text(f'login = "maintainer"\ncheckout = "{self.root}"\nbot_source = "{self.source}"\n'
                        'runners_config = "r.json"\ntarget_image = "t.exe"\nfunction_table = "f.jsonl"\n'
                        f'auto_deploy = {"true" if auto_deploy else "false"}\n')
        return service.load_config(path)

    def test_only_an_auto_deploying_service_asks_the_bot_to_watch_origin(self):
        for auto, expected in ((False, False), (True, True)):
            with self.subTest(auto_deploy=auto):
                config = self.config(auto)
                if auto:
                    git(self.source, 'remote', 'add', 'origin', str(self.source))
                    ran = self.root / 'deploy-ran'
                    stub = self.root / 'bin'
                    stub.mkdir(exist_ok=True)
                    (stub / 'pr_bot_deploy.py').write_text(f'open({str(ran)!r}, "w").close()\n')
                    # The restart-time check finds origin/main already pinned: no synchronous replay.
                    with patch.object(service, 'SCRIPT', stub / 'pr_bot_service.py'):
                        argv = service.start_command(config, dict(os.environ))
                    self.assertFalse(ran.exists())
                else:
                    argv = service.start_command(config, dict(os.environ))
                self.assertEqual('--watch-main' in argv, expected)
                self.assertIn('--restart-on', argv)
                if expected:
                    self.assertEqual(argv[argv.index('--watch-main') + 1], str(service.WATCH_MAIN_EVERY))


if __name__ == '__main__':
    unittest.main()
