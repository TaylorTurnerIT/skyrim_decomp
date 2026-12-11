// Source exposure: mixed (community declarations and implementation source; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers; spinlock helpers adapted in the header; BSTArray container layout follows the in-tree ShadowSceneNode.h pattern.
// Adapted bodies: BSSpinLock::Lock, BSSpinLock::Unlock in Renderer_116ac80.h (CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/B/BSAtomic.cpp, MIT); AutoMemContext in Renderer_116ac80.h follows the in-tree AutoMemContext.h pattern.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x116ac80 BSGraphics::Renderer::MenuManagerDrawInterfaceStartHook
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
#include "Renderer_116ac80.h"

namespace BSGraphics
{
    // Configure interface render targets, draw visible Scaleform menus from the topmost boundary, and restore render state.
    void Renderer::MenuManagerDrawInterfaceStartHook(UI* a_menuManager)
    {
        AutoMemContext memContext(0x46);
        if (!a_menuManager->menuSystemVisible) {
            return;
        }

        const float savedGamma = g_displayGamma;
        g_displayGamma = 1.0f;

        BSBatchRenderer::ClearAlphaGeometryGroups();
        g_renderer.SetPerFrameBuffers();
        g_savedDepthStencilTarget = g_renderTargetManager.GetDepthStencilTarget_MAIN();

        if (g_renderTargetManager.GetCurrentRenderTarget() == -1) {
            g_renderTargetManager.SetRenderTarget(0, 1, 0, true);
        }
        g_renderTargetManager.SetRenderTarget(1, 7, 3, true);

        if (g_renderTargetManager.GetCurrentRenderTarget() == 0) {
            g_shadowState.SetAlphaBlendModeExtra(12);
            g_renderTargetManager.SetRenderTarget(2, -1, 3, true);
        } else {
            g_renderTargetManager.SetRenderTarget(2, GetImageSpaceRenderTarget_TAAMASK_SSRMASK_SWAP(), 3, true);
        }

        g_renderTargetManager.SetDepthStencilRenderTarget(
            g_renderTargetManager.GetDepthStencilTarget_MAIN(), 3, 0, false);
        g_renderer.UpdateRenderTargetsAndStates(false);

        g_scaleformManager->renderer->BeginDisplay();
        {
            BSAutoLock lockGuard(g_renderLock);

            BSTArray<GPtr<IMenu>>::iterator it = a_menuManager->menuStack.last();
            while (!a_menuManager->menuStack.empty() &&
                   it != a_menuManager->menuStack.begin() &&
                   !(*it)->TopmostRenderedMenu()) {
                --it;
            }

            while (!a_menuManager->menuStack.empty() && it != a_menuManager->menuStack.end()) {
                if (*it) {
                    g_renderer.UpdateViewPort(
                        g_graphicsState.screenWidth,
                        g_graphicsState.screenHeight,
                        false);
                    (*it)->PostDisplay();
                }
                ++it;
            }

            g_scaleformManager->renderer->EndDisplay();

            if (g_renderTargetManager.GetCurrentRenderTarget() != 0) {
                g_imageSpaceManager->ApplyEffect(34, 1, 0, nullptr);
            } else {
                g_shadowState.SetAlphaBlendModeExtra(1);
            }

            g_displayGamma = savedGamma;
            g_renderTargetManager.SetRenderTarget(1, -1, 3, true);
            g_renderTargetManager.SetRenderTarget(2, -1, 3, true);
            DrainRenderPassDeferredFreeQueue();
        }
    }
}
