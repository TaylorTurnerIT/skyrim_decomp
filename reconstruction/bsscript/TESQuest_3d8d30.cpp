// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; member names and offsets from CommonLibSSE-NG declarations.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x3d8d30 TESQuest::Function3d8d30
// Adapted bodies: none
#include "TESQuest_3d8d30.h"

void TESQuest::Function3d8d30(BSString* outText, std::uint16_t stageIndex, std::uint8_t entryIndex)
{
    outText->Function10d710(nullptr);
    for (auto* node = &executedStages; node; node = node->link) {
        TESQuestStage* stage = node->value;
        if (stage && stage->data.index == stageIndex) {
            TESQuestStageItem* entry = stage->Function3e1610(entryIndex);
            if (entry && entry->unk16) {
                outText->Function10d710(entry->Function3e1cd0(this));
            }
            return;
        }
    }
}
