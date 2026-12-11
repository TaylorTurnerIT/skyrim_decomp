// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSLight, BSLight::~BSLight, BSLight::Unk_02, BSLight::Unk_03, NiLight, BSTriShape, BSShaderProperty, BSShaderPropertyLightData, lightData: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSLight::ClearGeometryList, BSShaderPropertyLightData::RemoveLight, shaderProperty: CRASHLOGGER_PDB(59818@2026.10.24)
// NiLight, BSTriShape, BSShaderProperty, BSShaderPropertyLightData: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTriShapeList, BSTriShapeListItem, next, prev, element, head, tail, count, RemoveAll, GetNext, unknown10, unknown30, unknown00, unknown128: GUESS(low)
#pragma once

#include <cstdint>
#include "declarations/NiRefObject.h"

class BSLight;
class NiLight;

class BSShaderPropertyLightData
{
public:
    void RemoveLight(BSLight* a_light);
};

class BSShaderProperty
{
public:
    std::uint8_t unknown00[0x70];            // 00
    BSShaderPropertyLightData* lightData;    // 70
};

class BSTriShape
{
public:
    std::uint8_t unknown00[0x128];           // 00
    BSShaderProperty* shaderProperty;        // 128
};

struct BSTriShapeListItem
{
    BSTriShapeListItem* next;                // 00
    BSTriShapeListItem* prev;                // 08
    BSTriShape* element;                     // 10
};

class BSTriShapeList
{
public:
    BSTriShape* const& GetNext(BSTriShapeListItem*& a_pos) const
    {
        BSTriShape* const& elem = a_pos->element;
        a_pos = a_pos->next;
        return elem;
    }

    void RemoveAll();

    BSTriShapeListItem* head;                // 00
    BSTriShapeListItem* tail;                // 08
    std::uint32_t count;                     // 10
    std::uint32_t unknown14;                 // 14
};

class BSLight : public NiRefObject
{
public:
    virtual ~BSLight();                      // 00
    virtual bool Unk_02(NiLight* a_light);   // 02
    virtual bool Unk_03();                   // 03
    void ClearGeometryList();                // compared: 0x1576870

    std::uint8_t unknown10[0x8];             // 10
    BSTriShapeList geomList;                 // 18
    std::uint8_t unknown30[0x110];           // 30
};
static_assert(sizeof(BSLight) == 0x140, "BSLight size");
