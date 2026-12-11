// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// BSGraphics, RenderTargetManager, SetCubeMapRenderTarget: CRASHLOGGER_PDB(59818@2026.10.24)
// Renderer, UpdateViewPort: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// RendererShadowState, DIRTY_RENDERTARGET, stateUpdateFlags, cubeMapRenderTarget, cubeMapRenderTargetView, setCubeMapRenderTargetMode: STANDIN COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// g_shadowState, g_renderer, unknown04, unknown48: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

namespace BSGraphics
{
    constexpr std::uint32_t DIRTY_RENDERTARGET = 0x1;

    struct RendererShadowState
    {
        std::uint32_t stateUpdateFlags;            // 00
        std::uint8_t  unknown04[0x3C];             // 04
        std::uint32_t cubeMapRenderTarget;         // 40
        std::uint32_t cubeMapRenderTargetView;     // 44
        std::uint8_t  unknown48[0x24];             // 48
        std::uint32_t setCubeMapRenderTargetMode;  // 6C
    };
    static_assert(offsetof(RendererShadowState, cubeMapRenderTarget) == 0x40, "cubeMapRenderTarget offset");
    static_assert(offsetof(RendererShadowState, setCubeMapRenderTargetMode) == 0x6C, "setCubeMapRenderTargetMode offset");

    class Renderer
    {
    public:
        void UpdateViewPort(std::uint32_t a_unk1, std::uint32_t a_unk2, bool a_unk3);
    };

    extern RendererShadowState g_shadowState;
    extern Renderer            g_renderer;

    class RenderTargetManager
    {
    public:
        void SetCubeMapRenderTarget(std::uint32_t a_target, std::uint32_t a_mode, std::uint32_t a_view, bool a_updateViewport);
    };
}
