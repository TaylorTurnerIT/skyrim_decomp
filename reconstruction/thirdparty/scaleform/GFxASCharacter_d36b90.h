// Source exposure: mixed (the pinned image listing; CrashLogger PDB names; community member names).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none known. The origin check reports TestBit as similar to momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (CC0-1.0); that file was not opened while drafting and nothing was adapted from it.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (resembles TestBit, found by the author's similarity scan after drafting; the body was not opened while drafting; nothing was adapted from it; CC0-1.0)
// GFxASCharacter, GFxMovieRoot: STANDIN CRASHLOGGER_PDB(59818@2026.10.24); unit-local partial copies
// GFxMovieRoot::flags: CRASHLOGGER_PDB(59818@2026.10.24)
// GFxASCharacter::unk0B0, GFxASCharacter::unk0B8, GFxMovieRoot::unk25E4: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GFxASCharacter::Functiond36b90, GFxASCharacter::Functiond36b00, GFxASCharacter::flags, GFxMovieRoot::Functiond4ff00, GFxMovieRoot::unk2B60, TestBit, unk0000, unk00, unkC0: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class GFxASCharacter;

// Reports whether a bit of a flag word is set, taking the word by value.
inline bool TestBit(std::uint32_t flagWord, std::uint32_t bit)
{
    return ((flagWord >> bit) & 1) != 0;
}

// Unit-local partial copy: only the members this unit uses.
class GFxMovieRoot
{
public:
    // Notifies the root about a character (out of line).
    void Functiond4ff00(GFxASCharacter* character);

    std::uint8_t unk0000[0x25E0];
    // 25E0
    std::uint32_t flags;
    std::uint8_t unk25E4[0x57C];
    // 2B60
    GFxASCharacter* unk2B60;
};
static_assert(offsetof(GFxMovieRoot, flags) == 0x25E0, "root flags at 0x25E0");
static_assert(offsetof(GFxMovieRoot, unk2B60) == 0x2B60, "root link at 0x2B60");

// Unit-local partial copy: only the two links and the flags word this unit uses.
class GFxASCharacter
{
public:
    // Handles the character for the root (out of line).
    void Functiond36b00(GFxMovieRoot* movieRoot);

    // Takes the character out of its list, drops the pending flag and marks the root.
    void Functiond36b90(GFxMovieRoot* movieRoot);

    std::uint8_t unk00[0xB0];
    // B0
    GFxASCharacter* unk0B0;
    // B8
    GFxASCharacter* unk0B8;
    std::uint8_t unkC0[0x28];
    // E8
    std::uint32_t flags;
};
static_assert(offsetof(GFxASCharacter, unk0B0) == 0xB0, "first link at 0xB0");
static_assert(offsetof(GFxASCharacter, unk0B8) == 0xB8, "second link at 0xB8");
static_assert(offsetof(GFxASCharacter, flags) == 0xE8, "flags at 0xE8");
