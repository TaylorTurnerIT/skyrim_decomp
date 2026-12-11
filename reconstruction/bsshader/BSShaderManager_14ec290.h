// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSShaderManager: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSShaderManager::SetRenderMode: CRASHLOGGER_PDB(59818@2026.10.24)
// RenderMode, g_currentRenderMode, g_renderModeTableA, g_renderModeTableB, g_activeRenderModeEntryA, g_activeRenderModeEntryB: GUESS(low)
#pragma once

#include <cstdint>

enum RenderMode : std::uint32_t
{
    kNormal = 0
};

extern RenderMode g_currentRenderMode;
extern void*      g_renderModeTableA[30];
extern void*      g_renderModeTableB[30];
extern void*      g_activeRenderModeEntryA;
extern void*      g_activeRenderModeEntryB;

class BSShaderManager
{
public:
    static void SetRenderMode(RenderMode a_renderMode);  // compared: 0x14ec290
};
