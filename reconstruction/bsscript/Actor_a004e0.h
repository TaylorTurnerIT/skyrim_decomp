// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none known. The origin check reports TestBit as similar to momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (CC0-1.0); those files were not opened while drafting; nothing was adapted from them.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (TestBit resembles it; found by the author's similarity scan after drafting; the body was not opened while drafting; nothing was adapted from it; CC0-1.0)
// Actor, TESObjectREFR, TESForm, ActorValueOwner, TESNPC: EXE_RTTI
// Actor::GetActorValue (the Papyrus native this unit compares): CRASHLOGGER_PDB(59818@2026.10.24); the listing is the unit's only evidence for its parameters
// TESForm::formFlags, TESObjectREFR::IsDisabled, TESObjectREFR::data, OBJ_REFR::objectReference, ActorValueOwner::GetActorValue, BSFixedString, BSFixedString::data, TESForm::sourceFiles: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Actor::Functiona004e0, Function443320, Functiona0e650, kText19952c0, kActorValueNotFound, TestBit, TESForm::unk18, TESObjectREFR::unk20, TESObjectREFR::unk60, TESNPC::unk20, TESNPC::actorValueOwner, Actor::unk98, Actor::actorValueOwner: GUESS(low)
#pragma once

#include <cstdint>

namespace BSScript
{
    class IVirtualMachine;
}

// TestBit: a flag word bit test by bit index, taking the word by value.
inline bool TestBit(std::uint32_t a_flags, std::uint32_t a_bit)
{
    return ((a_flags >> a_bit) & 1) != 0;
}

class BSFixedString
{
public:
    // 00
    const char* data;
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(std::int32_t a_value);  // 01
};

class TESForm
{
public:
    virtual ~TESForm();

    // 08
    void* sourceFiles;
    // 10
    std::uint32_t formFlags;
    // 14
    std::uint32_t formID;
    // 18
    std::uint8_t unk18[0x8];
};
static_assert(sizeof(TESForm) == 0x20, "TESForm has a vtable and 0x18 bytes of data");

// The base form of an actor reference; its actor value owner subobject sits at 0xE8.
class TESNPC : public TESForm
{
public:
    // 20
    std::uint8_t unk20[0xC8];
    // E8
    ActorValueOwner actorValueOwner;
};
static_assert(sizeof(ActorValueOwner) == 0x8, "ActorValueOwner holds only its vtable pointer");

struct OBJ_REFR
{
    // 00
    TESNPC* objectReference;
    // 08
    std::uint8_t unk08[0x18];
};

class TESObjectREFR : public TESForm
{
public:
    bool IsDisabled() const { return TestBit(formFlags, 11); }

    // 20
    std::uint8_t unk20[0x20];
    // 40
    OBJ_REFR data;
    // 60
    std::uint8_t unk60[0x38];
};
static_assert(sizeof(TESObjectREFR) == 0x98, "TESObjectREFR size");

class Actor : public TESObjectREFR
{
public:
    // Papyrus native: the value of the named actor value, read from the base form while the reference is disabled.
    static float Functiona004e0(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackId, Actor* a_self, const BSFixedString& a_name);

    // 98
    std::uint8_t unk98[0x20];
    // B8
    ActorValueOwner actorValueOwner;
};

// Looks an actor value up by its name text; the not-found value means no such actor value.
std::int32_t Function443320(const char* a_name);
constexpr std::int32_t kActorValueNotFound = 0xA4;
// Reports an error of the named script call; the text is the constant at kText19952c0.
void Functiona0e650(const char* a_name, const char* a_text, BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackId);
extern const char kText19952c0[];
