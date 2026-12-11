// Source exposure: mixed (pinned image, 2013 map, CommonLibSSE-NG@b93280e and existing tree declarations).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original partial declarations from the labelled sources and observed use.
// Adapted bodies: none.
// Script: STANDIN SYMBOLS(tesv-2013-map)
// TESObjectREFR: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// g_31dfb70: GUESS(low); existing tree spellings.
// Script_tls_0x600, g_fmt1837188: GUESS(low)
// ConditionFormType: GUESS(low); stand-in holder for NG FormType::ActorCharacter, missing from the shared TESForm.h.
// TESObjectREFR::AsActor: GUESS(low); existing tree helper.
// ActorCharacter: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// kHasSpokenFlag: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); TESForm record flag, include/RE/T/TESForm.h.
// Actor: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectREFR::unk20: GUESS(low)
// Actor::unkA0: GUESS(low)
#pragma once

#include <cstdint>
#include "../../../../reconstruction/skyrim_shared/forms/TESForm.h"
#include "../../../../reconstruction/skyrim/interface/ConsoleLog_90f1b0.h"

constexpr std::uint32_t kHasSpokenFlag = 1u << 6;

namespace ConditionFormType
{
    constexpr auto ActorCharacter = static_cast<FormType>(0x3E);
}

class Actor;

class TESObjectREFR : public TESForm
{
public:
    Actor* AsActor();

    std::uint8_t unk20[128];  // 20
};

class Actor : public TESObjectREFR
{
    std::uint8_t unkA0[96];  // A0
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == ConditionFormType::ActorCharacter ? static_cast<Actor*>(this) : nullptr;
}

class Script
{
public:
    static bool GetTalkedToPCConditionFunction(TESObjectREFR*, void*, void*, double&);
};

extern __declspec(thread) bool Script_tls_0x600;
extern ConsoleLog* g_31dfb70;
extern const char g_fmt1837188[];
