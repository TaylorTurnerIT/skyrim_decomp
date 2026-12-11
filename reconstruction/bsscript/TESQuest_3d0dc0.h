// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESQuest, TESQuestStage: EXE_RTTI
// TESQuest::SetStage: CRASHLOGGER_PDB(59818@2026.10.24)
// TESQuest::currentStage, TESQuest::data, TESQuest::executedStages, TESForm::AddChange, TESQuestStage::data, QUEST_STAGE_DATA, QUEST_STAGE_DATA::index, QUEST_STAGE_DATA::flags, QUEST_DATA, QUEST_DATA::questDelayTime, QUEST_DATA::flags, QUEST_DATA::priority, QUEST_DATA::questType, BSSimpleList: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESQuestStage::Function3e19b0, QUEST_STAGE_DATA::unk03, QUEST_DATA::Flag, QUEST_DATA::kEnabled, BSSimpleList::value, BSSimpleList::link, TESForm::Slot00, Slot01, Slot02, Slot03, Slot04, Slot05, Slot06, Slot07, Slot08, Slot09, TESForm::unk18, TESForm::unk1B, TESQuest::unk24, TESQuest::unk28, TESQuest::unk54, TESQuest::unk70, BSTArray::unk0C, BSTArray::unk14, TESQuest::unkE0, TESQuest::unk0F8, TESQuest::unk22A: GUESS(low)
// TESQuest::lastVisitorID, TESQuest::instanceData, TESQuest::currentInstanceID, TESQuest::aliases, BSTArray, BSTArray::data, BSTArray::capacity, BSTArray::size: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESForm::sourceFiles, TESForm::formFlags, TESForm::formID, TESForm::formType: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstddef>
#include <cstdint>

class TESQuest;

struct QUEST_STAGE_DATA
{
    std::uint16_t index;
    // 02
    std::uint8_t flags;
    std::uint8_t unk03;
};

class TESQuestStage
{
public:
    // Runs the stage for the quest (out of line); reports whether it ran.
    bool Function3e19b0(TESQuest* quest, bool option);

    QUEST_STAGE_DATA data;
};

template <class T>
struct BSSimpleList
{
    T value;
    BSSimpleList* link;
};

class TESForm
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    // 0A
    virtual bool AddChange(std::uint32_t changeFlags);

    // 08
    void* sourceFiles;
    // 10
    std::uint32_t formFlags;
    // 14
    std::uint32_t formID;
    // 18
    std::uint16_t unk18;
    // 1A
    std::uint8_t formType;
    // 1B
    std::uint8_t unk1B[0x5];
};
static_assert(sizeof(TESForm) == 0x20, "form header size");

struct QUEST_DATA
{
    enum Flag : std::uint16_t
    {
        kEnabled = 1 << 0
    };

    float questDelayTime;
    // 04
    std::uint16_t flags;
    std::int8_t priority;
    std::uint8_t questType;
};

template <class T>
struct BSTArray
{
    // 00
    T* data;
    // 08
    std::uint32_t capacity;
    // 0C
    std::uint32_t unk0C;
    // 10
    std::uint32_t size;
    // 14
    std::uint32_t unk14;
};
static_assert(sizeof(BSTArray<void*>) == 0x18, "array size");

class TESQuest : public TESForm
{
public:
    // Moves the quest to the given stage when that stage was executed and the quest is enabled; reports whether the stage ran.
    bool SetStage(std::uint16_t stageIndex);

    // 20
    std::uint32_t lastVisitorID;
    // 24
    std::uint32_t unk24;
    // 28
    std::uint8_t unk28[0x10];
    // 38
    BSTArray<void*> instanceData;
    // 50
    std::uint32_t currentInstanceID;
    // 54
    std::uint32_t unk54;
    // 58
    BSTArray<void*> aliases;
    // 70
    std::uint8_t unk70[0x68];
    // D8
    QUEST_DATA data;
    std::uint8_t unkE0[8];
    // E8
    BSSimpleList<TESQuestStage*> executedStages;
    std::uint8_t unk0F8[0x130];
    // 228
    std::uint16_t currentStage;
    std::uint8_t unk22A[0x3E];
};

static_assert(offsetof(TESQuest, data) == 0xD8, "quest data at 0xD8");
static_assert(offsetof(TESQuest, executedStages) == 0xE8, "stage list at 0xE8");
static_assert(offsetof(TESQuest, currentStage) == 0x228, "current stage at 0x228");
