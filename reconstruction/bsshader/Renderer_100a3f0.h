// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGraphics, Renderer, RendererData, clearColor, data: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// SetClearColors, g_previousClearColor, unknown00: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

namespace BSGraphics
{
    extern float g_previousClearColor[4];

    struct RendererData
    {
        std::uint8_t unknown00[0x27C8];  // 0000
        float        clearColor[4];      // 27C8
    };
    static_assert(offsetof(RendererData, clearColor) == 0x27C8, "clearColor offset");

    class Renderer
    {
    public:
        void SetClearColors(float a_r, float a_g, float a_b, float a_a);

        std::uint8_t unknown00[0x10];  // 00
        RendererData data;             // 10
    };
    static_assert(offsetof(Renderer, data) == 0x10, "Renderer::data offset");
}
