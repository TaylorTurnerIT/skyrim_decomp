// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none known. The origin check reports TestBit as similar to momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (CC0-1.0); those files were not opened while drafting; nothing was adapted from them.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (TestBit resembles it; found by the author's similarity scan after drafting; the body was not opened while drafting; nothing was adapted from it; CC0-1.0)
// PlayerCharacter, Actor, ActorValueOwner: EXE_RTTI
// Character::UpdateCachedValueData, Character::UpdateMovementSpeed: CRASHLOGGER_PDB(59818@2026.10.24); the listing places both callees on this object; they are called here as members of the unit's class
// ActorValueOwner, ActorValueOwner::GetActorValue: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// PlayerCharacter::Function6c67c0, PlayerCharacter::UpdateCachedValueData, PlayerCharacter::UpdateMovementSpeed, PlayerCharacter::Function74ce20, PlayerCharacter::unk00Block, PlayerCharacter::actorValueOwner, kInventoryWeight6c67c0, TestBit, SettingsHolder3223e18, SettingsHolder3223e18::unk00, SettingsHolder3223e18::flags340, g_settingsHolder3223e18, g_actor31df300, g_player3230778, SlotNN: GUESS(low)
#pragma once

#include <cstdint>

// TestBit: a flag word bit test by bit index, taking the word by value.
inline bool TestBit(std::uint32_t a_flags, std::uint32_t a_bit)
{
    return ((a_flags >> a_bit) & 1) != 0;
}

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(std::int32_t a_value);  // 01
};

struct SettingsHolder3223e18
{
    // 00
    std::uint8_t unk00[0x340];
    // 340
    std::uint32_t flags340;
};

class PlayerCharacter
{
public:
    static constexpr std::int32_t kInventoryWeight6c67c0 = 0x1F;

    // Refreshes cached values, then for the player reference reports when a falling value crosses the current inventory weight.
    void Function6c67c0(void* a_source, float a_before, float a_change);

    void UpdateCachedValueData();
    void UpdateMovementSpeed();
    void Function74ce20(bool a_flag);

    // 00
    std::uint8_t unk00Block[0xB8];
    // B8
    ActorValueOwner actorValueOwner;
};

extern SettingsHolder3223e18* g_settingsHolder3223e18;
extern PlayerCharacter* g_actor31df300;
extern PlayerCharacter* g_player3230778;
