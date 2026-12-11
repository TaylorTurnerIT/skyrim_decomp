// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGraphics, RenderTargetManager, DepthStencilTargetProperties, depthStencilTargetData, width, height, arraySize: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// UpdateDepthStencilRenderTarget: CRASHLOGGER_PDB(59818@2026.10.24)
// RendererTarget, CreateDepthStencilRenderTarget, g_rendererTarget, g_depthStencilTargetInfo, flags, unknown00: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

namespace BSGraphics
{
    struct DepthStencilTargetProperties
    {
        std::uint32_t width;
        std::uint32_t height;
        std::uint32_t arraySize;
        std::uint32_t flags;
    };
    static_assert(sizeof(DepthStencilTargetProperties) == 0x10, "DepthStencilTargetProperties size");

    struct RendererTarget
    {
        void CreateDepthStencilRenderTarget(std::int32_t a_index, const char* a_info, const DepthStencilTargetProperties& a_properties);
    };

    extern RendererTarget g_rendererTarget;
    extern const char     g_depthStencilTargetInfo[];

    class RenderTargetManager
    {
    public:
        void UpdateDepthStencilRenderTarget(std::int32_t a_index, const DepthStencilTargetProperties& a_properties);

        std::uint8_t                 unknown00[0xCB0];            // 000
        DepthStencilTargetProperties depthStencilTargetData[12];  // CB0
    };
    static_assert(offsetof(RenderTargetManager, depthStencilTargetData) == 0xCB0, "depthStencilTargetData offset");
}
