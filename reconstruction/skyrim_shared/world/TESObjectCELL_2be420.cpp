// Source exposure: mixed (sibling source; community declarations; CrashLogger PDB names; Address Library name list; the pinned image listing).
// Code origin: adapted in part; TESObjectCELL::SetDetachTime is adapted from momusdigital/fnv_decomp@2b07cb3e (cited below), the other functions are an original reconstruction from binary analysis.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling pins: AGENTS.md ('Keep private inputs private') lists momusdigital/fnv_decomp@2b07cb3e (CC0-1.0) and momusdigital/f3_decomp@f5bac1b5 (CC0-1.0) as permitted sibling pins.
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Adapted bodies: TESObjectCELL::SetDetachTime (momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/tesobjectcell.cpp:6609
// SetDetachTime: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// 0x2be420 TESObjectCELL::Unload
// CI hash: 0x2be420 ?Unload@TESObjectCELL@@QEAAXXZ
// 0x2be610 TESObjectCELL::SetDetachTime
// CI hash: 0x2be610 ?SetDetachTime@TESObjectCELL@@QEAAXI_N@Z
// 0x2c09a0 TESObjectCELL::Function2c09a0
// CI hash: 0x2c09a0 ?Function2c09a0@TESObjectCELL@@QEAAX_N0@Z
// 0x2c1330 TESObjectCELL::Function2c1330
// CI hash: 0x2c1330 ?Function2c1330@TESObjectCELL@@QEAAX_N@Z
#include "TESObjectCELL_2be420.h"
#include "bscore/AutoMemContext.h"

void TESObjectCELL::Unload()
{
    AutoMemContext memContext(0x6A);
    Unk16f140*     obj = extraList.Function16f140();
    if (obj && g_unk31DEF30) {
        g_unk31DEF30->Function3fccc0(obj->U27());
    }
    unk44 = 1;
    Function2cc340();
    UnloadCellMopp();
    g_unk21A05D8->Function7dc990();
    extraList.Function16f000(nullptr);
    SetUnk170(0);
    SetUnk16C(0);
    SetUnk174(0);
    unk44 = 0;
    unk46 = 0;
}

void TESObjectCELL::SetDetachTime(std::uint32_t a_time, bool a_force)
{
    if (!FlagWord::IsBitSet(gBGSSaveLoadGame->unk340, 1) || a_time == 0 || a_force) {
        extraList.SetDetachTime(a_time);
    }
    if (a_time != 0) {
        AddChange(ChangeFlags::kDetachTime);
        if (!(cellFlags & 1)) {
            std::int32_t x;
            std::int32_t y;
            GetCoordinates(x, y);
            if (x < INT8_MIN || x > INT8_MAX || y < INT8_MIN || y > INT8_MAX) {
                AddChange(ChangeFlags::kExteriorShort);
            } else {
                AddChange(ChangeFlags::kExteriorChar);
            }
        }
    } else {
        RemoveChange(ChangeFlags::kExteriorShort | ChangeFlags::kExteriorChar | ChangeFlags::kDetachTime);
    }
}

void TESObjectCELL::Function2c09a0(bool a_arg1, bool a_arg2)
{
    if (dataHandler && !dataHandler->Function1c2280()) {
        spinLock.Lock(0);
        g_unk219E570->Function77a9e0(this, a_arg1, a_arg2);
        ExitReferenceListLock();
    }
}

void TESObjectCELL::Function2c1330(bool a_arg)
{
    for (std::uint32_t i = 0; i < unkD8.size; ++i) {
        unkD8.data[i]->Function5266e0(a_arg);
    }
    for (std::uint32_t i = 0; i < waterObjects.size; ++i) {
        waterObjects.data[i]->waterUpdate.SetDisabled(a_arg);
    }
    for (std::uint32_t i = 0; i < unk108.size; ++i) {
        unk108.data[i]->waterUpdate.SetDisabled(a_arg);
    }
}
