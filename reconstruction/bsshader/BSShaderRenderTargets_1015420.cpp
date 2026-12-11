// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1015420 BSShaderRenderTargets::CreateRenderTarget
// Adapted bodies: none
#include "BSShaderRenderTargets_1015420.h"

// Store the 28-byte render target properties at the indexed slot and forward creation to the renderer.
void BSShaderRenderTargets::CreateRenderTarget(std::int32_t a_index, const RenderTargetProperties& a_properties)
{
    renderTargetData[a_index] = a_properties;
    g_rendererTarget.CreateRenderTarget(a_index, g_renderTargetInfo, a_properties);
}
