// Source exposure: mixed (community headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESObjectREFR: EXE_RTTI
// BSFixedString, TESObjectREFR::data, OBJ_REFR, OBJ_REFR::objectReference, TESBoundObject, TESBoundObject::formType: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectREFR::Function2fd880, TESObjectREFR::Function2eeb70, TESObjectREFR::unk00, TESObjectREFR::HasSearchableBase, TESBoundObject::unk00, NiAVObject2fd880, NiAVObject2fd880::Function549600, NameTarget2fd880, NameTarget2fd880::Function19ebc0, SearchResult2fd880, root, sink, name, result, pooledName, start, searchable, found, kFormType24, kFormType28, kFormType29, kFormType36, kFormType50, kFormType51: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class BSFixedString
{
public:
    BSFixedString() :
        data(nullptr) {}
    ~BSFixedString();

    // 00
    const char* data;
};

class TESBoundObject
{
public:
    // 00
    std::uint8_t unk00[0x1A];
    // 1A
    std::uint8_t formType;
};

struct OBJ_REFR
{
    // 00
    TESBoundObject* objectReference;
};

class SearchResult2fd880;

class NiAVObject2fd880
{
public:
    bool Function549600(SearchResult2fd880* start, BSFixedString* outName);
};

class NameTarget2fd880
{
public:
    void Function19ebc0(const char* pooledName, bool flag);
};

class TESObjectREFR
{
public:
    static constexpr std::uint8_t kFormType24 = 24;
    static constexpr std::uint8_t kFormType28 = 28;
    static constexpr std::uint8_t kFormType29 = 29;
    static constexpr std::uint8_t kFormType36 = 36;
    static constexpr std::uint8_t kFormType50 = 50;
    static constexpr std::uint8_t kFormType51 = 51;

    // True when the base object exists and has one of six form types.
    bool HasSearchableBase() const
    {
        const TESBoundObject* base = data.objectReference;
        if (!base) {
            return false;
        }
        const std::uint8_t type = base->formType;
        return type == kFormType24 || type == kFormType28 || type == kFormType29 ||
               type == kFormType36 || type == kFormType50 || type == kFormType51;
    }

    SearchResult2fd880* Function2eeb70();

    // Looks a name up from root (starting at what Function2eeb70 returns for a searchable base, else nothing) and passes it to sink.
    bool Function2fd880(NiAVObject2fd880* root, NameTarget2fd880* sink);

    // 00
    std::uint8_t unk00[0x40];
    // 40
    OBJ_REFR data;
};
static_assert(0x40 == offsetof(TESObjectREFR, data), "reference data offset");
