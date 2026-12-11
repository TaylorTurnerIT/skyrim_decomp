// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1015470 BSGraphics::RenderTargetManager::UpdateDepthStencilRenderTarget
// CI hash: 0x1015470 ?UpdateDepthStencilRenderTarget@RenderTargetManager@BSGraphics@@QEAAXHAEBUDepthStencilTargetProperties@2@@Z
// Adapted bodies: none
#include "RenderTargetManager_1015470.h"

namespace BSGraphics
{
    // Store the 16-byte depth-stencil target properties at the indexed slot and forward creation to the renderer.
    void RenderTargetManager::UpdateDepthStencilRenderTarget(std::int32_t a_index, const DepthStencilTargetProperties& a_properties)
    {
        depthStencilTargetData[a_index] = a_properties;
        g_rendererTarget.CreateDepthStencilRenderTarget(a_index, g_depthStencilTargetInfo, a_properties);
    }
}
