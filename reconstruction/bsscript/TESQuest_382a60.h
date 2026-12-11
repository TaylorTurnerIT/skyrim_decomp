// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; member names and offsets from CommonLibSSE-NG declarations.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESQuest, TESQuestStage, BGSQuestObjective: EXE_RTTI
// TESQuest::executedStages, TESQuest::objectives, BSSimpleList: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESQuest::Function382a60, TESQuestStage::Function3e19b0, BGSQuestObjective::Function39b500, BSSimpleList::value, BSSimpleList::link, TESQuest::vftable, TESQuest::unk08, TESQuest::unk108: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class TESQuest;

template <class T>
struct BSSimpleList
{
    T value;
    BSSimpleList* link;
};

class TESQuestStage
{
public:
    // Runs the stage for the quest (out of line).
    void Function3e19b0(TESQuest* quest, bool option);
};

class BGSQuestObjective
{
public:
    // Moves the objective to the given state (out of line).
    void Function39b500(std::uint32_t state);
};

class TESQuest
{
public:
    // Runs every executed stage again, then resets every objective; always returns 1.
    std::int32_t Function382a60();

    void* vftable;
    std::uint8_t unk08[0xE0];
    // E8
    BSSimpleList<TESQuestStage*> executedStages;
    // F8
    BSSimpleList<BGSQuestObjective*> objectives;
    std::uint8_t unk108[0x160];
};

static_assert(offsetof(TESQuest, executedStages) == 0xE8, "stage list at 0xE8");
static_assert(offsetof(TESQuest, objectives) == 0xF8, "objective list at 0xF8");
