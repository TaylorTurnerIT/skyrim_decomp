// Source exposure: mixed (pinned image, 2013 map, CommonLibSSE-NG@b93280e, AddressLibraryDatabase@0379cb6, CrashLogger PDB 59818@2026.10.24 and existing tree declarations).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original partial declarations from the labelled sources and observed use.
// Adapted bodies: BSTArrayBase::size, treated as adapted from CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/B/BSTArray.h:40, MIT. The same BSTArrayBase::size body also appears in powerof3/CommonLibSSE@654e55f include/RE/B/BSTArray.h:49 (GPL-3.0). No code was adapted from the fork.
// Script: STANDIN SYMBOLS(tesv-2013-map)
// TESObjectREFR: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// g_31dfb70: GUESS(low); existing tree spellings.
// Script_tls_0x600, g_fmt1837080, g_fmt18370b0: GUESS(low)
// ConditionFormType: GUESS(low); stand-in holder for NG FormType::FormList, missing from the shared TESForm.h.
// FormList: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESBoundObject: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESBoundObject::unk20: GUESS(low)
// BSTArray, BSTArrayHeapAllocator, BSTArrayBase: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTArrayHeapAllocator::_data, BSTArrayBase::_size, BSTArrayBase::size, BSTArray::begin, BSTArray::end: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTArrayHeapAllocator::unk08, T: GUESS(low)
// BGSListForm: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BGSListForm::forms: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESContainer, InventoryChanges: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectREFR::GetContainer: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectREFR::GetInventoryChanges: COMMUNITY(meh321/AddressLibraryDatabase@0379cb6, permission) OBSERVED; same address 0x22b2c0 as the GetInventoryChanges declaration with a form-type parameter in the shared reference-class header; this callback passes no such argument.
// InventoryChanges::GetItemCount: CRASHLOGGER_PDB(59818@2026.10.24)
// TESObjectREFR::unk20: GUESS(low)
#pragma once

#include <cstdint>
#include "../../../../reconstruction/skyrim_shared/forms/TESForm.h"
#include "../../../../reconstruction/skyrim/interface/ConsoleLog_90f1b0.h"

namespace ConditionFormType
{
    constexpr auto FormList = static_cast<FormType>(0x5B);
}

class TESBoundObject : public TESForm
{
public:
    std::uint8_t unk20[16];  // 20
};

class BSTArrayHeapAllocator
{
public:
    void* _data;  // 00
    std::uint32_t unk08; // 08, keeps the size base at 0x10
};

class BSTArrayBase
{
public:
    constexpr std::uint32_t size() const noexcept
    {
        return _size;
    }

    std::uint32_t _size;  // 00
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    constexpr T* begin() const noexcept
    {
        if (size() == 0)
        {
            return nullptr;
        }
        return static_cast<T*>(_data);
    }

    constexpr T* end() const noexcept
    {
        if (size() == 0)
        {
            return nullptr;
        }
        return static_cast<T*>(_data) + size();
    }
};

class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> forms;  // 20
};

class TESContainer;

class InventoryChanges
{
public:
    // These callbacks use the count as a signed 32-bit value.
    std::int32_t GetItemCount(TESBoundObject*);
};

class TESObjectREFR : public TESForm
{
public:
    TESContainer* GetContainer() const;
    InventoryChanges* GetInventoryChanges() const;

    std::uint8_t unk20[128];  // 20
};

class Script
{
public:
    static bool GetItemCountConditionFunction(TESObjectREFR*, void*, void*, double&);
};

extern __declspec(thread) bool Script_tls_0x600;
extern ConsoleLog* g_31dfb70;
extern const char g_fmt1837080[];
extern const char g_fmt18370b0[];
