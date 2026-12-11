// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSLight, BSLight::~BSLight, BSLight::Unk_02, BSLight::Unk_03, NiLight: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSLight::PushGeometryListFence, geomListFence: CRASHLOGGER_PDB(59818@2026.10.24)
// NiLight: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTriShapeListItem, BSTriShapeList, ScopedMemoryContext, next, prev, element, head, tail, count, fenceItem, g_tlsMemoryContext, previous, unknown10, unknown2C, unknown38, unknown70: GUESS(low)
#pragma once

#include <cstdint>
#include "declarations/NiRefObject.h"

class NiLight;

struct BSTriShapeListItem
{
    BSTriShapeListItem* next;                // 00
    BSTriShapeListItem* prev;                // 08
    void* element;                           // 10
};

extern __declspec(thread) std::int32_t g_tlsMemoryContext;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(std::int32_t a_context)
        : previous(g_tlsMemoryContext)
    {
        g_tlsMemoryContext = a_context;
    }

    ~ScopedMemoryContext()
    {
        g_tlsMemoryContext = previous;
    }

    std::int32_t previous;                   // 00
};

class BSTriShapeList
{
public:
    void PushFenceHead()
    {
        BSTriShapeListItem* item = fenceItem;
        item->prev = nullptr;
        item->next = head;
        if (head) {
            head->prev = item;
        } else {
            tail = item;
        }
        ++count;
        head = item;
    }

    BSTriShapeListItem* head;                // 00
    BSTriShapeListItem* tail;                // 08
    std::uint32_t count;                     // 10
    std::uint32_t unknown14;                 // 14
    BSTriShapeListItem* fenceItem;           // 18
};

class BSLight : public NiRefObject
{
public:
    virtual ~BSLight();                      // 00
    virtual bool Unk_02(NiLight* a_light);   // 02
    virtual bool Unk_03();                   // 03
    void PushGeometryListFence();            // compared: 0x1577100

    std::uint8_t unknown10[0x8];             // 10
    BSTriShapeList geomList;                 // 18
    std::uint8_t unknown38[0x30];            // 38
    BSTriShapeListItem* geomListFence;       // 68
    std::uint8_t unknown70[0xD0];            // 70
};
static_assert(sizeof(BSLight) == 0x140, "BSLight size");
