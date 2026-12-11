// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x3d0dc0 TESQuest::SetStage
// Adapted bodies: none
#include "TESQuest_3d0dc0.h"

bool TESQuest::SetStage(std::uint16_t stageIndex)
{
    bool result = false;
    if (data.flags & QUEST_DATA::kEnabled) {
        TESQuestStage* found = nullptr;
        auto* node = &executedStages;
        do {
            if (!node || !(node->link || node->value)) {
                break;
            }
            TESQuestStage* stage = node->value;
            if (stage->data.index == stageIndex) {
                found = stage;
            } else {
                node = node->link;
            }
        } while (!found);
        if (found) {
            if (stageIndex > currentStage) {
                currentStage = stageIndex;
            }
            result = found->Function3e19b0(this, false);
            AddChange(1u << 31);
        }
    }
    return result;
}
