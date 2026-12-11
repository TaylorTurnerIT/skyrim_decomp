# 0x8f6810 FurnitureCameraState::End

<!-- tags: wall/constant, wall/register-schedule, method/diagnostic -->

- Function: 0x8f6810 FurnitureCameraState::End
- Label: GUESS(low)
- Outcome: unsolved
- Cause: operand-order
- Best score: 120 bytes against 118, 7 attempts
- Attempts: 7

## What differed

The frame, the unwind cookie, both calls and the reference release all match, and every operand is
the right type. The only difference is where the constant zero handed to the second callee is
materialised: the target clears the register after loading the byte argument, mine clears it
before, which also makes the build two bytes longer.

## Spellings tried that did not help

- Passing the flag as the second parameter instead of the third.
- Widening the byte to a wider integer before the call so the zero argument would be promoted.
- Reading the byte into a named local first, and reordering the call's arguments.
- Releasing the reference by hand with no destructor, and releasing after the guard.

## Spelling that fixed it

none

This is the compiler's right-to-left argument walk setting the constant argument up before the
byte is loaded, presumably because the constant is treated as addressable and the byte is not. The
target shows them in source order, which suggests the zero was not a literal at the call site but
a variable the compiler could not hoist.
