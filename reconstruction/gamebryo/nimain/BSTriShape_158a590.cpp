// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x158a590 BSLODMultiIndexTriShape::sub_141330500
// Adapted bodies: none
#include "BSTriShape_158a590.h"

void BSLODMultiIndexTriShape::sub_141330500(BSLODMultiIndexTriShape* a_dest, NiCloningProcess& a_cloning)
{
    BSMultiIndexTriShape::CopyMembers(a_dest, a_cloning);
    for (std::uint32_t i = 0; i < 2; ++i) {
        for (std::uint32_t j = 0; j < 3; ++j) {
            a_dest->lodCounts[j][i] = lodCounts[j][i];
        }
    }
    a_dest->lodMode = lodMode;
}
