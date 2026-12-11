// Source exposure: mixed (community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESObjectREFR, NiAVObject: EXE_RTTI
// NiAVObject::LookupBoneNodeByName: CRASHLOGGER_PDB(59818@2026.10.24)
// BSFixedString: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectREFR::Function2e7640, NiAVObject::flagsF4, NiAVObject::SetBitZero, NiAVObject::unk00, FixedStrings2e7640, FixedStrings2e7640::Instance1544f0, FixedStrings2e7640::unk000, FixedStrings2e7640::unk220, FixedStrings2e7640::unk258, root, enable, strings, bone, set: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

struct BSFixedString
{
    const char* data;
};

class NiAVObject
{
public:
    NiAVObject* LookupBoneNodeByName(const BSFixedString& nodeName, bool searchBelow);

    // Sets or clears bit 0 of the flag word.
    void SetBitZero(bool set)
    {
        if (set) {
            flagsF4 |= 1u;
        } else {
            flagsF4 &= ~1u;
        }
    }

    // 00
    std::uint8_t unk00[0xF4];
    // F4
    std::uint32_t flagsF4;
};
static_assert(0xF4 == offsetof(NiAVObject, flagsF4), "flag word offset");

class FixedStrings2e7640
{
public:
    static FixedStrings2e7640* Instance1544f0();

    // 000
    std::uint8_t unk000[0x220];
    // 220
    BSFixedString unk220;
    // 228
    std::uint8_t unk228[0x30];
    // 258
    BSFixedString unk258;
};
static_assert(0x258 == offsetof(FixedStrings2e7640, unk258), "second name offset");

class TESObjectREFR
{
public:
    // Sets bit 0 of the flag word on two named nodes below root: to enable on the first and to its inverse on the second.
    void Function2e7640(NiAVObject* root, bool enable);
};
