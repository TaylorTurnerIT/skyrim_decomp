// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// PlayerCharacter, PlayerCamera, ControlMap, UserEvents: EXE_RTTI
// ControlMap::LoadStoredControls, SendHUDMessage::PopHUDMode: CRASHLOGGER_PDB(59818@2026.10.24); both are named only, their parameters follow the listing
// BSFixedString, UserEvents: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// PlayerCharacter::Function75e030, PlayerCharacter::unk9D4, PlayerCharacter::Function763f20, PlayerCamera::Function8f9bb0, InputTarget3245338, InputTarget3245338::Function931430, UserEvents::unk00, UserEvents::entry78, UserEvents::entry90, UserEvents::entry250, UserEvents::unk88, UserEvents::unkA0, kText191c180, g_playerCamera31a5478, g_controlMap31a5690, g_userEvents32048d0, g_inputTarget3245338, BSFixedString::text, SlotNN: GUESS(low)
#pragma once

#include <cstdint>

struct BSFixedString
{
    // 00
    const char* text;
};

class PlayerCamera
{
public:
    void Function8f9bb0();
};

class ControlMap
{
public:
    void LoadStoredControls();
};

class SendHUDMessage
{
public:
    static void PopHUDMode(const char* a_modeText);
};

// The object that receives the user event names this unit hands over.
class InputTarget3245338
{
public:
    void Function931430(const BSFixedString* a_entry);
};

struct UserEvents
{
    // 00
    std::uint8_t unk00[0x78];
    // 78
    BSFixedString entry78;
    // 80
    std::uint8_t unk80[0x10];
    // 90
    BSFixedString entry90;
    // 98
    std::uint8_t unk98[0x1B8];
    // 250
    BSFixedString entry250;
};

extern PlayerCamera* g_playerCamera31a5478;
extern ControlMap* g_controlMap31a5690;
extern UserEvents* g_userEvents32048d0;
extern InputTarget3245338* g_inputTarget3245338;
extern const char kText191c180[];

class PlayerCharacter
{
public:
    static void Function763f20(std::uint32_t a_arg);

    // Calls the camera, control map, HUD message, static helper and input target helpers in turn and stores 0xFFFFFFFF in unk9D4.
    void Function75e030();

    // 00
    std::uint8_t unk00[0x9D4];
    // 9D4
    std::uint32_t unk9D4;
};
