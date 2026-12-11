// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x1009f70 Renderer::End
// Adapted bodies: none
#include "Renderer_1009f70.h"

// Finish the current frame, throttle if frame-rate capping is active, and present the swap chain.
void Renderer::End()
{
    StopTimer(1);

    if (g_fpsCapEnabled) {
        float secondsPerTick = g_perfCounterScale;
        float elapsed = static_cast<float>(GetPerformanceCounter() - g_lastPresentTick) * secondsPerTick;
        float minFrameTime = kFrameIntervalTarget;
        for (;;) {
            if (elapsed >= minFrameTime) {
                break;
            }
            Sleep(0);
            secondsPerTick = g_perfCounterScale;
            elapsed = static_cast<float>(GetPerformanceCounter() - g_lastPresentTick) * secondsPerTick;
        }
    }

    g_currentRenderWindow->swapChain->Present(g_rendererState->presentInterval, 0);

    if (g_fpsCapEnabled) {
        g_lastPresentTick = GetPerformanceCounter();
    }

    ++g_frameCount;
    g_inFrame = false;
    StartTimer(1);
}
