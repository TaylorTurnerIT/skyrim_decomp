// Source exposure: mixed (the pinned image listing, CrashLogger PDB names, names from the 2013 linker map).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// 0x3dacb0 TESQuest::Function3dacb0
// Adapted bodies: none
#include "TESQuest_3dacb0.h"

void TESQuest::Function3dacb0(std::int32_t kind, BGSDialogueBranch* branch)
{
    if (branch && !branchedDialogue[kind].Contains(branch)) {
        branchedDialogue[kind].Insert(branch, nullptr);
    }
}
