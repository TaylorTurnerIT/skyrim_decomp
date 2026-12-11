// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x158deb0 BSSubIndexTriShapeLike::sub_141333E80
// Adapted bodies: none
#include "BSTriShape_158deb0.h"

void BSSubIndexTriShapeLike::sub_141333E80(BSSubIndexTriShapeLike* a_dest, NiCloningProcess& a_cloning)
{
    BSTriShape::CopyMembers(a_dest, a_cloning);
    if (data178) {
        a_dest->data178 = new std::uint32_t[count168];
        for (std::uint32_t i = 0; i < count168; ++i) {
            a_dest->data178[i] = data178[i];
        }
    } else {
        a_dest->data178 = nullptr;
    }
}
