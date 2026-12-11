// Source exposure: mixed (binary-analysis of the pinned image, community-headers, sibling-fnv).
// Code origin: adapted in part; TESObjectCELL::SetDetachTime is adapted from momusdigital/fnv_decomp@2b07cb3e (cited below), the other members are an original reconstruction from binary analysis, a second partial view of the class (see TESObjectCELL.h).
// Adapted bodies: TESObjectCELL::SetDetachTime (momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// Sibling pins: AGENTS.md ('Keep private inputs private') lists momusdigital/fnv_decomp@2b07cb3e (CC0-1.0) and momusdigital/f3_decomp@f5bac1b5 (CC0-1.0) as permitted sibling pins.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/tesobjectcell.cpp:6609
// SetDetachTime: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// TESObjectCELL, TESForm, BaseFormComponent, ExtraDataList, EXTERIOR_DATA, LOADED_CELL_DATA, BSTArray, BGSWaterUpdateI, TESDataHandler, AddChange, RemoveChange, cellFlags, extraList, cellX, cellY, loadedData, waterObjects, exterior, spinLock: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// ExitReferenceListLock: COMMUNITY(meh321/AddressLibraryDatabase@0379cb6, permission)
// ExitReferenceListLock source: docs/authorizations.md: "meh321's Address Library database and its name lists may be used: the maintainer reports that the author agreed on Discord (maintainer statement, 2026-11-12, recorded by the orchestrator; no written licence file exists, so cite it as \"used with the author's permission as reported by the maintainer\")."
// Unload, UnloadCellMopp: CRASHLOGGER_PDB(59818@2026.10.24)
// SetDisabled: CRASHLOGGER_PDB(59818@2026.10.24)
// Function2c09a0, Function2c1330, Function2cc340, Function16f140, Function16f000, Function3fccc0, Function7dc990, Function5266e0, Function1c2280, Function77a9e0, Unk16f140, Unk31DEF30, Unk219E570, Unk21A05D8, UnkD8Elem, WaterObjElem, SaveLoadView, unk340, unk44, unk46, unkD8, unk108, unk16C, unk170, unk174, g_unk31DEF30, g_unk21A05D8, g_unk219E570, g_dataHandler, waterUpdate, ExtraDataList::SetDetachTime, SetUnk16C, SetUnk170, SetUnk174: GUESS(low) STANDIN
// TESObjectCELL::GetCoordinates: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// gBGSSaveLoadGame, unk340: GUESS(low); not taken from the sibling, whose names for the save-load object and its flag word differ.
#pragma once

#include "FlagWord.h"
#include "bscore/BSSpinLock.h"
#include <cstddef>
#include <cstdint>

class TESObjectCELL;

// View of the save game object; one flag word is read.
class SaveLoadView {
public:
    std::uint8_t  unk00[0x340];  // 000
    std::uint32_t unk340;        // 340
};

// 39 virtual slots precede the one called.
class Unk16f140 {
public:
    virtual void U00(); virtual void U01(); virtual void U02(); virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06(); virtual void U07();
    virtual void U08(); virtual void U09(); virtual void U0A(); virtual void U0B(); virtual void U0C(); virtual void U0D(); virtual void U0E(); virtual void U0F();
    virtual void U10(); virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14(); virtual void U15(); virtual void U16(); virtual void U17();
    virtual void U18(); virtual void U19(); virtual void U1A(); virtual void U1B(); virtual void U1C(); virtual void U1D(); virtual void U1E(); virtual void U1F();
    virtual void U20(); virtual void U21(); virtual void U22(); virtual void U23(); virtual void U24(); virtual void U25(); virtual void U26();
    virtual void* U27();  // 27
};

class Unk31DEF30 {
public:
    void Function3fccc0(void* a_arg);
};

class Unk21A05D8 {
public:
    void Function7dc990();
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESDataHandler {
public:
    bool Function1c2280();
};

struct Unk219E570 {
    void Function77a9e0(TESObjectCELL* a_cell, bool a_arg1, bool a_arg2);
};

extern SaveLoadView* gBGSSaveLoadGame;
extern Unk31DEF30* g_unk31DEF30;
extern Unk21A05D8* g_unk21A05D8;
extern TESDataHandler* g_dataHandler;
extern Unk219E570* g_unk219E570;

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESForm : public BaseFormComponent {
public:
    virtual void Unk_04();
    virtual void ClearData();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual bool AddChange(std::uint32_t a_changeFlags);     // 0A
    virtual void RemoveChange(std::uint32_t a_changeFlags);  // 0B
};

struct EXTERIOR_DATA {
    std::int32_t cellX;  // 00
    std::int32_t cellY;  // 04
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class ExtraDataList {
public:
    void SetDetachTime(std::uint32_t a_time);
    Unk16f140* Function16f140();
    void Function16f000(void* a_arg);

    std::uint8_t unk00[0x18];  // 00
};

struct LOADED_CELL_DATA {
    std::uint8_t  unk000[0x16C];  // 000
    std::uint32_t unk16C;         // 16C
    std::uint32_t unk170;         // 170
    std::uint32_t unk174;         // 174
};

template <class T>
struct BSTArray {
    T*            data;      // 00
    std::uint32_t capacity;  // 08
    std::uint32_t unk0C;     // 0C
    std::uint32_t size;      // 10
    std::uint32_t unk14;     // 14
};

namespace BGSWaterCollisionManager {
class BGSWaterUpdateI {
public:
    void SetDisabled(bool a_disabled);
};
}

struct UnkD8Elem {
    void Function5266e0(bool a_arg);
};

// The water update interface sits at +0x20.
struct WaterObjElem {
    std::uint8_t                              unk00[0x20];  // 00
    BGSWaterCollisionManager::BGSWaterUpdateI waterUpdate;  // 20
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESObjectCELL : public TESForm {
public:
    void SetDetachTime(std::uint32_t a_time, bool a_force);
    void Unload();
    void Function2cc340();
    void UnloadCellMopp();
    void ExitReferenceListLock();
    void Function2c09a0(bool a_arg1, bool a_arg2);
    void Function2c1330(bool a_arg);

    void GetCoordinates(std::int32_t& a_x, std::int32_t& a_y)
    {
        EXTERIOR_DATA* ext = (cellFlags & 1) ? nullptr : exterior;
        if (ext) {
            a_x = ext->cellX;
            a_y = ext->cellY;
            return;
        }
        a_x = 0;
        a_y = 0;
    }

    void SetUnk170(std::uint32_t a_val)
    {
        if (loadedData) {
            loadedData->unk170 = a_val;
        }
    }

    void SetUnk16C(std::uint32_t a_val)
    {
        if (loadedData) {
            loadedData->unk16C = a_val;
        }
    }

    void SetUnk174(std::uint32_t a_val)
    {
        if (loadedData) {
            loadedData->unk174 = a_val;
        }
    }

    std::uint8_t            unk008[0x38];  // 008
    std::uint16_t           cellFlags;     // 040
    std::uint8_t            unk042[2];     // 042
    std::uint8_t            unk44;         // 044
    std::uint8_t            unk45;         // 045
    std::uint8_t            unk46;         // 046
    std::uint8_t            unk47;         // 047
    ExtraDataList           extraList;     // 048
    std::uint8_t            unk060[0x8];   // 060
    EXTERIOR_DATA*          exterior;      // 068
    std::uint8_t            unk070[0x68];  // 070
    BSTArray<UnkD8Elem*>    unkD8;         // 0D8
    BSTArray<WaterObjElem*> waterObjects;  // 0F0
    BSTArray<WaterObjElem*> unk108;        // 108
    BSSpinLock              spinLock;      // 120
    std::uint8_t            unk128[0x8];   // 128
    LOADED_CELL_DATA*       loadedData;    // 130
};
static_assert(offsetof(TESObjectCELL, cellFlags) == 0x40, "cell flags offset");
static_assert(offsetof(TESObjectCELL, extraList) == 0x48, "cell extra list offset");
static_assert(offsetof(TESObjectCELL, exterior) == 0x68, "cell exterior offset");
static_assert(offsetof(TESObjectCELL, unkD8) == 0xD8, "cell array offset");
static_assert(offsetof(TESObjectCELL, spinLock) == 0x120, "cell lock offset");
static_assert(offsetof(TESObjectCELL, loadedData) == 0x130, "cell loaded data offset");
