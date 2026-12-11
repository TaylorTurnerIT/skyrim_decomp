// Source exposure: mixed (the pinned image listing; CrashLogger PDB names; community member names).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xd36b90 GFxASCharacter::Functiond36b90
// Adapted bodies: none known. The origin check reports TestBit as similar to momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (CC0-1.0); that file was not opened while drafting and nothing was adapted from it.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (resembles TestBit, found by the author's similarity scan after drafting; the body was not opened while drafting; nothing was adapted from it; CC0-1.0)
#include "GFxASCharacter_d36b90.h"

void GFxASCharacter::Functiond36b90(GFxMovieRoot* movieRoot)
{
    if (TestBit(flags, 21)) {
        movieRoot->Functiond4ff00(this);
        flags &= ~(1u << 21);
    }
    Functiond36b00(movieRoot);
    if (unk0B0) {
        unk0B0->unk0B8 = unk0B8;
    }
    if (unk0B8) {
        unk0B8->unk0B0 = unk0B0;
    } else if (movieRoot->unk2B60 == this) {
        movieRoot->unk2B60 = unk0B0;
    }
    unk0B8 = nullptr;
    unk0B0 = nullptr;
    movieRoot->flags |= 0x400;
}
