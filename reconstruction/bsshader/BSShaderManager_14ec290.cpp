// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x14ec290 BSShaderManager::SetRenderMode
// Adapted bodies: none
#include "BSShaderManager_14ec290.h"

// Store the active render mode and select its mode-specific table entries with index-zero fallbacks.
void BSShaderManager::SetRenderMode(RenderMode a_renderMode)
{
    g_currentRenderMode = a_renderMode;

    void* entryA = g_renderModeTableA[a_renderMode];
    if (!entryA) {
        entryA = g_renderModeTableA[0];
    }
    g_activeRenderModeEntryA = entryA;

    void* entryB = g_renderModeTableB[a_renderMode];
    if (!entryB) {
        entryB = g_renderModeTableB[0];
    }
    g_activeRenderModeEntryB = entryB;
}
