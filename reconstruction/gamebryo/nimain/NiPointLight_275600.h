// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiPointLight, NiLight, NiObject, NiRTTI, TES, TESObjectCELL, DeleteThis, GetRTTI, constAttenuation, linearAttenuation, quadraticAttenuation, interiorCell, name: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiPointLight::SetLightAttenuation: CRASHLOGGER_PDB(59818@2026.10.24)
// NiLight, NiObject, NiRTTI, TES, TESObjectCELL: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiIsKindOf, NiDynamicCastPointLight, NiRTTI_NiPointLight, g_attenuationFlags, g_tes, g_bUseAttenSettings, g_fConstAttenValue, g_iLinearMethod, g_fLinearValue, g_fLinearRadiusMult, g_iQuadMethod, g_fQuadValue, g_fQuadRadiusMult, base, unknown00, unknown08, unknown10: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class TESObjectCELL;

struct NiRTTI
{
    const char* name;                        // 00
    const NiRTTI* base;                      // 08
};

class NiObject
{
public:
    virtual ~NiObject();                     // 00
    virtual void DeleteThis();               // 01
    virtual const NiRTTI* GetRTTI() const;   // 02

    std::uint8_t unknown08[0x8];             // 08
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

class NiLight : public NiObject
{
public:
    std::uint8_t unknown10[0x130];           // 10
};
static_assert(sizeof(NiLight) == 0x140, "NiLight size");

class TES
{
public:
    std::uint8_t unknown00[0xC0];            // 00
    TESObjectCELL* interiorCell;             // C0
};

extern const NiRTTI NiRTTI_NiPointLight;
extern std::uint8_t g_attenuationFlags;
extern TES* g_tes;
extern std::uint8_t g_bUseAttenSettings;
extern float g_fConstAttenValue;
extern std::uint32_t g_iLinearMethod;
extern float g_fLinearValue;
extern float g_fLinearRadiusMult;
extern std::uint32_t g_iQuadMethod;
extern float g_fQuadValue;
extern float g_fQuadRadiusMult;

class NiPointLight : public NiLight
{
public:
    static void SetLightAttenuation(NiLight* a_light, std::uint32_t a_radius);  // compared: 0x275600

    float constAttenuation;                  // 140
    float linearAttenuation;                 // 144
    float quadraticAttenuation;              // 148
};
static_assert(offsetof(NiPointLight, constAttenuation) == 0x140, "constAttenuation offset");
static_assert(offsetof(NiPointLight, linearAttenuation) == 0x144, "linearAttenuation offset");
static_assert(offsetof(NiPointLight, quadraticAttenuation) == 0x148, "quadraticAttenuation offset");
static_assert(sizeof(NiPointLight) == 0x150, "NiPointLight size");

inline bool NiIsKindOf(const NiRTTI* a_rtti, const NiObject* a_object)
{
    if (!a_object) {
        return false;
    }
    for (const NiRTTI* cur = a_object->GetRTTI(); cur; cur = cur->base) {
        if (cur == a_rtti) {
            return true;
        }
    }
    return false;
}

inline NiPointLight* NiDynamicCastPointLight(NiObject* a_object)
{
    return NiIsKindOf(&NiRTTI_NiPointLight, a_object)
        ? static_cast<NiPointLight*>(a_object)
        : nullptr;
}
