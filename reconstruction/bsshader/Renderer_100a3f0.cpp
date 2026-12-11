// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x100a3f0 BSGraphics::Renderer::SetClearColors
// Adapted bodies: none
#include "Renderer_100a3f0.h"

namespace BSGraphics
{
    // Save the current RGBA clear color and replace it with the supplied components.
    void Renderer::SetClearColors(float a_r, float a_g, float a_b, float a_a)
    {
        g_previousClearColor[0] = data.clearColor[0];
        g_previousClearColor[1] = data.clearColor[1];
        g_previousClearColor[2] = data.clearColor[2];
        g_previousClearColor[3] = data.clearColor[3];
        data.clearColor[0] = a_r;
        data.clearColor[1] = a_g;
        data.clearColor[2] = a_b;
        data.clearColor[3] = a_a;
    }
}
