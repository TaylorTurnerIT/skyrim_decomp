// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Character, PlayerCharacter, IAnimationGraphManagerHolder: EXE_RTTI
// Character::GetPitch: CRASHLOGGER_PDB(59818@2026.10.24); the unit file is named for PlayerCharacter by the queue, the PDB places the function in Character
// IAnimationGraphManagerHolder, IAnimationGraphManagerHolder::GetGraphVariableImpl1, IAnimationGraphManagerHolder::GetGraphVariableImpl3, BSFixedString, OBJ_REFR::angle, TESObjectREFR::data: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// PlayerCharacter (an empty stand-in for the class the queue named), TESForm::unk18, TESForm::unk1B, BSHandleRefObject::refCount08, BSHandleRefObject::unk0C, AnimationGraphEventSink, Character::unk40Block, Character::angleX, AnimationVariableNames1544f0, AnimationVariableNames1544f0::unk00, AnimationVariableNames1544f0::pitchName550, AnimationVariableNames1544f0::unk558, AnimationVariableNames1544f0::flagName5B0, Function1544f0, IAnimationGraphManagerHolder::SlotNN: GUESS(low)
// TESForm::sourceFiles, TESForm::formFlags, TESForm::formID, TESForm::formType: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstdint>

class BSFixedString
{
public:
    // 00
    const char* data;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B(); virtual void Slot0C();
    virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F();
    virtual bool GetGraphVariableImpl1(const BSFixedString& a_variableName, float& a_out) const;  // 10
    virtual bool GetGraphVariableImpl2(const BSFixedString& a_variableName, std::int32_t& a_out) const;  // 11
    virtual bool GetGraphVariableImpl3(const BSFixedString& a_variableName, bool& a_out) const;  // 12
};

// The table of animation variable names this unit reads two names from.
struct AnimationVariableNames1544f0
{
    // 00
    std::uint8_t unk00[0x550];
    // 550
    BSFixedString pitchName550;
    // 558
    std::uint8_t unk558[0x58];
    // 5B0
    BSFixedString flagName5B0;
};

AnimationVariableNames1544f0* Function1544f0();

class TESForm
{
public:
    virtual ~TESForm();

    // 08
    void* sourceFiles;
    // 10
    std::uint32_t formFlags;
    // 14
    std::uint32_t formID;
    // 18
    std::uint16_t unk18;
    // 1A
    std::uint8_t formType;
    // 1B
    std::uint8_t unk1B[0x5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    // 08
    std::int32_t refCount08;
    // 0C
    std::uint32_t unk0C;
};

class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

class Character : public TESForm, public BSHandleRefObject, public AnimationGraphEventSink, public IAnimationGraphManagerHolder
{
public:
    // The pitch angle: the animation graph's value, negated, while the graph flag is set; otherwise the stored angle.
    float GetPitch();

    // 40
    std::uint8_t unk40Block[0x8];
    // 48
    float angleX;
};

// Stand-in for the class the queue named for this unit.
class PlayerCharacter : public Character
{
};
