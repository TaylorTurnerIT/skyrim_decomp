// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Actor, IVirtualMachine: EXE_RTTI
// Actor::GetEquippedItemType (the Papyrus native this unit compares), TESForm::GetEquippedItemTypeId, WritePapyrusLog: CRASHLOGGER_PDB(59818@2026.10.24); WritePapyrusLog is named only, its parameters follow the call in the listing
// AIProcess, AIProcess::GetEquippedLeftHand, AIProcess::GetEquippedRightHand, Actor::currentProcess, IVirtualMachine::TraceStack, TESForm: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Actor::Functiona00940, kText19953d8, kText1995420, TESForm::vfptr00, TESForm::unk18, TESForm::unk1B, Actor::unk00, IVirtualMachine::Slot01, SlotNN: GUESS(low)
// TESForm::sourceFiles, TESForm::formFlags, TESForm::formID, TESForm::formType: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstdint>

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Slot01();
        virtual void TraceStack(const char* a_text, std::uint32_t a_stackId, std::uint32_t a_severity);  // 02
    };
}

class TESForm
{
public:
    // Returns the equipment type id of this form.
    std::int16_t GetEquippedItemTypeId();

    // 00
    void* vfptr00;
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

class AIProcess
{
public:
    TESForm* GetEquippedLeftHand();
    TESForm* GetEquippedRightHand();
};

class Actor
{
public:
    // Papyrus native: the equipment type id of the form held in the given hand (0 left, 1 right).
    static std::int32_t Functiona00940(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackId, Actor* a_self, std::int32_t a_hand);

    // 00
    std::uint8_t unk00[0xF8];
    // F8
    AIProcess* currentProcess;
};

extern const char kText19953d8[];
extern const char kText1995420[];

// Writes a script log line for the actor; the text and stack are those of the failing call.
void WritePapyrusLog(Actor* a_actor, const char* a_text, BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackId, std::uint32_t a_severity);
