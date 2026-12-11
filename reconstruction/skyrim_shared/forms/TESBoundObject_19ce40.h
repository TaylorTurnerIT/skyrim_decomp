// Source exposure: mixed (community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESBoundObject: CRASHLOGGER_PDB(59818@2026.10.24)
// TESObjectREFR, TESForm, TESNPC, TESObjectREFR::GetOwner, formType: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// TESBoundObject::Function19ce40, Function2eebe0, Function3afeb0, Function1df8d0, unk00, unk08, unk1B, baseObj: GUESS(low)
// FormType, NPC: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESModel, TESBipedModelForm: EXE_RTTI; class names from the image's type-descriptor list, used as dynamic_cast targets in Function19ce40; their relation to TESBoundObject is not shown by the community header
#pragma once

#include <cstddef>
#include <cstdint>

class TESBoundObject;

enum class FormType : std::uint8_t
{
    NPC = 0x2B
};

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESForm
{
public:
    virtual ~TESForm();  // 00

    std::uint8_t unk08[0x12];  // 08
    FormType     formType;     // 1A
    std::uint8_t unk1B[0x05];  // 1B
};
static_assert(offsetof(TESForm, formType) == 0x1A, "TESForm::formType offset");
static_assert(sizeof(TESForm) == 0x20, "TESForm size");

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESNPC : public TESForm
{
public:
    std::uint32_t Function3afeb0();
};

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESObjectREFR
{
public:
    void*    Function2eebe0();
    TESForm* GetOwner() const;

    std::uint8_t    unk00[0x40];  // 00
    TESBoundObject* baseObj;      // 40
};
static_assert(offsetof(TESObjectREFR, baseObj) == 0x40, "TESObjectREFR::baseObj offset");

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESModel
{
public:
};

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();  // 00

    void* Function1df8d0(std::uint32_t a_sex);
};

class TESBoundObject : public TESForm
{
public:
    void* Function19ce40(TESObjectREFR* a_ref);
};

