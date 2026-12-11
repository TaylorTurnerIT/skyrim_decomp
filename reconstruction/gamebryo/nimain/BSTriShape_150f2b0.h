// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGeometry, BSTriShape, BSShaderProperty, BSShaderPropertyLightData, BSLight, lightData, flags: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTriShape::AttachToLights, BSShaderPropertyLightData::PushLightListFence, BSShaderPropertyLightData::PopLightListFence, BSLight::AttachGeometry, shaderProperty: CRASHLOGGER_PDB(59818@2026.10.24)
// kLightsAttachedFlag, unknown00, unknown08, unknownF8, unknown130: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

class BSTriShape;

class BSLight
{
public:
    void AttachGeometry(BSTriShape* a_geometry);
};

class BSShaderPropertyLightData
{
public:
    void PushLightListFence();
    void PopLightListFence(BSTriShape* a_geometry);
};

class BSShaderProperty
{
public:
    std::uint8_t               unknown00[0x70];  // 00
    BSShaderPropertyLightData* lightData;        // 70
};

class BSTriShape
{
public:
    static constexpr std::uint32_t kLightsAttachedFlag = 0x400000;

    virtual ~BSTriShape();

    bool AttachToLights(void* a_unk, BSLight** a_lights);  // compared: 0x150f2b0

    std::uint8_t      unknown08[0xEC];   // 008
    std::uint32_t     flags;             // 0F4
    std::uint8_t      unknownF8[0x30];   // 0F8
    BSShaderProperty* shaderProperty;    // 128
    std::uint8_t      unknown130[0x30];  // 130
};
static_assert(offsetof(BSTriShape, flags) == 0x0F4, "flags offset");
static_assert(offsetof(BSTriShape, shaderProperty) == 0x128, "shaderProperty offset");
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");
