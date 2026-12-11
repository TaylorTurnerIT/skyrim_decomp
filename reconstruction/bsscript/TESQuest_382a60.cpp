// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; member names and offsets from CommonLibSSE-NG declarations.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x382a60 TESQuest::Function382a60
// Adapted bodies: none
#include "TESQuest_382a60.h"

std::int32_t TESQuest::Function382a60()
{
    for (auto* node = &executedStages; node && (node->link || node->value);) {
        TESQuestStage* stage = node->value;
        stage->Function3e19b0(this, true);
        node = node->link;
    }
    for (auto* node = &objectives; node && (node->link || node->value);) {
        BGSQuestObjective* objective = node->value;
        objective->Function39b500(1);
        objective->Function39b500(3);
        node = node->link;
    }
    return 1;
}
