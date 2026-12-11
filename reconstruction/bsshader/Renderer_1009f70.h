// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Renderer, IDXGISwapChain, Present: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Renderer::End, StopTimer, presentInterval: CRASHLOGGER_PDB(59818@2026.10.24)
// RenderWindow, RendererState, StartTimer, GetPerformanceCounter, swapChain, unknown00, g_fpsCapEnabled, g_perfCounterScale, g_lastPresentTick, kFrameIntervalTarget, g_currentRenderWindow, g_rendererState, g_frameCount, g_inFrame, Unk_00, Unk_01, Unk_02, Unk_03, Unk_04, Unk_05, Unk_06, Unk_07: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

extern "C" __declspec(dllimport) void __stdcall Sleep(std::uint32_t a_milliseconds);

void         StopTimer(std::uint32_t a_timerId);
void         StartTimer(std::uint32_t a_timerId);
std::int64_t GetPerformanceCounter();

struct IDXGISwapChain
{
    virtual void         Unk_00();
    virtual void         Unk_01();
    virtual void         Unk_02();
    virtual void         Unk_03();
    virtual void         Unk_04();
    virtual void         Unk_05();
    virtual void         Unk_06();
    virtual void         Unk_07();
    virtual std::int32_t Present(std::uint32_t a_syncInterval, std::uint32_t a_flags);
};

struct RenderWindow
{
    std::uint8_t    unknown00[0x18];  // 00
    IDXGISwapChain* swapChain;        // 18
};
static_assert(offsetof(RenderWindow, swapChain) == 0x18, "RenderWindow::swapChain offset");

struct RendererState
{
    std::uint8_t  unknown00[0x30];  // 00
    std::uint32_t presentInterval;  // 30
};
static_assert(offsetof(RendererState, presentInterval) == 0x30, "RendererState::presentInterval offset");

extern bool               g_fpsCapEnabled;
extern float              g_perfCounterScale;
extern std::int64_t       g_lastPresentTick;
extern const float        kFrameIntervalTarget;
extern RenderWindow*      g_currentRenderWindow;
extern RendererState*     g_rendererState;
extern std::uint32_t      g_frameCount;
extern bool               g_inFrame;

class Renderer
{
public:
    void End();  // compared: 0x1009f70
};
