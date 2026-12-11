// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// RendererShadowState: STANDIN COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// RendererShadowState::GetViewDepthRange: CRASHLOGGER_PDB(59818@2026.10.24)
// ViewDepthRange, gViewDepthRange: GUESS(low)
#pragma once

#include <cstdint>

struct ViewDepthRange
{
    ViewDepthRange() {}

    float viewNear;  // 00
    float viewFar;   // 04
};

extern ViewDepthRange gViewDepthRange;

class RendererShadowState
{
public:
    ViewDepthRange GetViewDepthRange();  // compared: 0x101d730
};
