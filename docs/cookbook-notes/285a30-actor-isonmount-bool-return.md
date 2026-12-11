# 0x285a30 Actor::IsOnMount

<!-- tags: wall/control-flow, wall/register-schedule, method/diagnostic -->

- Function: 0x285a30 Actor::IsOnMount
- Label: GUESS(low) (extra-data type and the extra-data kind are both guesses)
- Outcome: unsolved
- Cause: branch-layout
- Best score: 115/115 bytes, whole body matching, 36 attempts
- Attempts: 36

## What differed

Everything up to the last two instructions matches: the flag test, the lock acquisition, the
guarded lookup, saving its byte result, the lock release with its null check, and the epilogue
addresses are all identical, and the total size is exact. Only the final return differs. The
target tests the saved byte, jumps over a `mov` that returns one, and falls through to a `xor`
that returns zero. My build emits a single `setne` on the same byte and returns that.

## Spellings tried that did not help

- Returning the saved `bool` directly, and branching on it with two `return` statements.
- A braced scope so the guard closes before the branch: correct order, but still `setne`.
- `unsigned char` and `std::int32_t` locals, with and without an explicit `? 1 : 0`.
- Comparing with a literal one: that gave `cmp` plus `sete` at the same size.
- `if/else` instead of `if` plus a trailing `return`, and a `bool` result variable set in a branch.

## Spelling that fixed it

none

This looks like the compiler choosing a value-producing return for a single-byte result whenever it
can reach it with one instruction, where the original was written so the two returns are far enough
apart to keep the branch. Worth starting a fresh attempt from a sibling in the same class that
returns a byte through a guard rather than from the body itself.
