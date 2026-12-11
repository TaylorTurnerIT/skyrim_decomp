// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; member names and offsets from CommonLibSSE-NG declarations.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESQuest, TESQuestStage, TESQuestStageItem: EXE_RTTI
// TESQuest::executedStages, BSSimpleList, BSString, QUEST_STAGE_DATA, QUEST_STAGE_DATA::index: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESQuest::Function3d8d30, TESQuestStage::Function3e1610, TESQuestStageItem::Function3e1cd0, TESQuestStageItem::unk16, TESQuestStage::unk04, BSSimpleList::value, BSSimpleList::link, BSString::Function10d710, BSString::text, BSString::length, BSString::capacity, TESQuest::vftable, TESQuest::unk08, TESQuest::unk0F8: GUESS(low)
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

class BSString
{
public:
    // Stores a copy of the text (out of line).
    bool Function10d710(const char* textValue, std::uint32_t copyLength = 0);

    char* text;
    std::uint16_t length;
    std::uint16_t capacity;
};

class TESQuestStageItem
{
public:
    // Builds the log text of the entry for the quest (out of line).
    const char* Function3e1cd0(TESQuest* quest);

    std::uint8_t unk00[0x16];
    // 16
    std::uint8_t unk16;
};

struct QUEST_STAGE_DATA
{
    std::uint16_t index;
    std::uint8_t flags;
    std::uint8_t unk03;
};

class TESQuestStage
{
public:
    // Finds the log entry with the given index (out of line).
    TESQuestStageItem* Function3e1610(std::uint8_t entryIndex);

    QUEST_STAGE_DATA data;
};

class TESQuest
{
public:
    // Writes the log text of one log entry of an executed stage into the string; leaves it empty when nothing is found.
    void Function3d8d30(BSString* outText, std::uint16_t stageIndex, std::uint8_t entryIndex);

    void* vftable;
    std::uint8_t unk08[0xE0];
    // E8
    BSSimpleList<TESQuestStage*> executedStages;
    std::uint8_t unk0F8[0x170];
};

static_assert(offsetof(TESQuest, executedStages) == 0xE8, "stage list at 0xE8");
