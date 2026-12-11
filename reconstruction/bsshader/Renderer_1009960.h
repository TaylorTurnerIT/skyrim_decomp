// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGraphics, Renderer, UpdateViewPort: CRASHLOGGER_PDB(59818@2026.10.24)
// RenderTargetManager, State: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiRectFloat, Viewport, RendererShadowState, GetCubeMapWidth, GetCubeMapHeight, GetRenderTargetWidth, GetRenderTargetHeight, g_state, g_renderTargetManager, g_shadowState, dynamicResScaleX, dynamicResScaleY, dynamicResDisabled, dirtyStateFlags, activeCubeMapTarget, viewport, normalizedViewport, topLeftX, topLeftY, width, height, left, right, top, bottom, unknown00, unknown04, unknown44, unknown80, unknown11C: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

namespace BSGraphics
{
    struct NiRectFloat
    {
        float left;    // 00
        float right;   // 04
        float top;     // 08
        float bottom;  // 0C
    };
    static_assert(sizeof(NiRectFloat) == 0x10, "NiRectFloat size");

    struct Viewport
    {
        float topLeftX;  // 00
        float topLeftY;  // 04
        float width;     // 08
        float height;    // 0C
    };
    static_assert(sizeof(Viewport) == 0x10, "Viewport size");

    struct State
    {
        std::uint8_t  unknown00[0x114];     // 000
        float         dynamicResScaleX;     // 114
        float         dynamicResScaleY;     // 118
        std::uint8_t  unknown11C[0x0C];     // 11C
        std::uint32_t dynamicResDisabled;   // 128
    };
    static_assert(offsetof(State, dynamicResScaleX) == 0x114, "dynamicResScaleX offset");
    static_assert(offsetof(State, dynamicResScaleY) == 0x118, "dynamicResScaleY offset");
    static_assert(offsetof(State, dynamicResDisabled) == 0x128, "dynamicResDisabled offset");

    struct RendererShadowState
    {
        std::uint32_t dirtyStateFlags;      // 000
        std::uint8_t  unknown04[0x3C];      // 004
        std::int32_t  activeCubeMapTarget;  // 040
        std::uint8_t  unknown44[0x2C];      // 044
        Viewport      viewport;             // 070
        std::uint8_t  unknown80[0x530];     // 080
        NiRectFloat   normalizedViewport;   // 5B0
    };
    static_assert(offsetof(RendererShadowState, activeCubeMapTarget) == 0x40, "activeCubeMapTarget offset");
    static_assert(offsetof(RendererShadowState, viewport) == 0x70, "viewport offset");
    static_assert(offsetof(RendererShadowState, normalizedViewport) == 0x5B0, "normalizedViewport offset");

    class RenderTargetManager
    {
    public:
        std::uint32_t GetCubeMapWidth();
        std::uint32_t GetCubeMapHeight();
        std::uint32_t GetRenderTargetWidth();
        std::uint32_t GetRenderTargetHeight();
    };

    extern State               g_state;
    extern RenderTargetManager g_renderTargetManager;
    extern RendererShadowState g_shadowState;

    class Renderer
    {
    public:
        void UpdateViewPort(std::uint32_t a_width, std::uint32_t a_height, bool a_fullResolution);
    };
}
