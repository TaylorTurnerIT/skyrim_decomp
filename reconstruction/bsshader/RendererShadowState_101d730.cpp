// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x101d730 RendererShadowState::GetViewDepthRange
// Adapted bodies: none
#include "RendererShadowState_101d730.h"

// Return the active view depth range from shadow state.
ViewDepthRange RendererShadowState::GetViewDepthRange()
{
    return gViewDepthRange;
}
