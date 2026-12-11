# 0xee0680 NiAVObject::LinkObject

<!-- tags: wall/register-schedule, method/diagnostic -->

- Function: 0xee0680 NiAVObject::LinkObject
- Label: GUESS(low)
- Outcome: unsolved
- Cause: prologue-epilogue
- Best score: 115/115 bytes, 36 of 36 instructions in order, 11 attempts
- Attempts: 11

## What differed

The body is complete and in the same order, and the size is exact: the scene-graph pointer swap,
the parent update, the flag store and the return all match. The only difference is which home slot
the prologue saves the non-volatile register to. The target saves it to the higher of the two
incoming home slots, mine saves to the lower one.

## Spellings tried that did not help

- Declaring the second parameter that the body never reads, and omitting it.
- Reading the receiver into a local pointer before the first store.
- Reordering the two member writes.
- Splitting the swap into a load, a store and a second store instead of a single assignment.
- Taking the outgoing pointer by value and by reference.

## Spelling that fixed it

none

The home slot follows from how many incoming parameters the prologue has to spill before it starts
saving registers, so it is a signature question rather than a body question. A draft that gets the
decorated name accepted with a different second parameter type is the cheapest thing to try next.
