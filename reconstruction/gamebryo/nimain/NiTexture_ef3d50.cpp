// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xef3d50 NiTexture::~NiTexture
// Adapted bodies: none
#include "NiTexture_ef3d50.h"

NiTexture::~NiTexture()
{
    EnterCriticalSection(&g_textureListLock);
    if (g_textureListHead == this) {
        g_textureListHead = next;
    }
    if (g_textureListTail == this) {
        g_textureListTail = prev;
    }
    if (prev) {
        prev->next = next;
    }
    if (next) {
        next->prev = prev;
    }
    LeaveCriticalSection(&g_textureListLock);
}
