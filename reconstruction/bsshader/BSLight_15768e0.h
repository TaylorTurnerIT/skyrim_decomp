// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSLight, BSLight::~BSLight, BSLight::Unk_02, BSLight::Unk_03, NiLight, NiRTTI, NiPoint3, NiBound, GetRTTI, light, radius, center: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSLight::IsInRange: CRASHLOGGER_PDB(59818@2026.10.24)
// NiLight, NiRTTI, NiPoint3, NiBound: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// PosAdjustState, posAdjust, g_renderMode, g_zeroPoint, g_posAdjustState, NiRTTI_NiDirectionalLight, worldTranslate, Unk_00, Unk_01, unknown08, unknownAC, unknown10, unknown50: GUESS(low)
#pragma once

#include <cstdint>
#include "declarations/NiRefObject.h"

class NiRTTI;

struct NiPoint3
{
    float x;                                 // 00
    float y;                                 // 04
    float z;                                 // 08
};

struct NiBound
{
    NiPoint3 center;                         // 00
    float radius;                            // 0C
};

class NiLight
{
public:
    virtual void Unk_00();                   // 00
    virtual void Unk_01();                   // 01
    virtual const NiRTTI* GetRTTI() const;   // 02

    std::uint8_t unknown08[0x98];            // 08
    NiPoint3 worldTranslate;                 // A0
    std::uint8_t unknownAC[0x7C];            // AC
    NiPoint3 radius;                         // 128
};

struct PosAdjustState
{
    std::uint8_t unknown00[0x2E8];           // 00
    NiPoint3 posAdjust;                      // 2E8
};

extern const NiRTTI NiRTTI_NiDirectionalLight;
extern std::uint32_t g_renderMode;
extern const NiPoint3 g_zeroPoint;
extern PosAdjustState* g_posAdjustState;

class BSLight : public NiRefObject
{
public:
    virtual ~BSLight();                      // 00
    virtual bool Unk_02(NiLight* a_light);   // 02
    virtual bool Unk_03();                   // 03
    bool IsInRange(const NiBound& a_bound, NiLight* a_light, float a_radiusScale);  // compared: 0x15768e0

    std::uint8_t unknown10[0x38];            // 10
    NiLight* light;                          // 48
    std::uint8_t unknown50[0xF0];            // 50
};
static_assert(sizeof(BSLight) == 0x140, "BSLight size");
