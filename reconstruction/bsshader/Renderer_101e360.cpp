// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x101e360 Renderer::Function101e360
// Adapted bodies: none
#include "Renderer_101e360.h"

// Advance the subpixel jitter sample when temporal antialiasing is active, or zero it otherwise.
void Renderer::Function101e360()
{
    if (g_jitterConfig->driver->enabled) {
        jitterIndex = (jitterIndex + 1) & 7;
        jitterX = jitterTableX[jitterIndex];
        jitterY = jitterTableY[jitterIndex];
        float scaledX = (jitterX * 2.0f - 1.0f) / static_cast<float>(width);
        float scaledY = (jitterY * 2.0f - 1.0f) / static_cast<float>(height);
        prevJitterX = scaledX;
        prevJitterY = scaledY;
        jitterX = scaledX;
        jitterY = scaledY;
    } else {
        jitterX = 0.0f;
        jitterY = 0.0f;
    }
}
