// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSShaderRenderTargets, CreateRenderTarget: CRASHLOGGER_PDB(59818@2026.10.24)
// RenderTargetProperties, width, height, format, copyable, supportUnorderedAccess, allowMipGeneration, unk0F, mipLevel, textureTarget, unk18: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// RendererTarget, g_rendererTarget, g_renderTargetInfo, renderTargetData: GUESS(low)
#pragma once

#include <cstdint>

struct RenderTargetProperties
{
    std::uint32_t width;                   // 00
    std::uint32_t height;                  // 04
    std::uint32_t format;                  // 08
    bool          copyable;                // 0C
    bool          supportUnorderedAccess;  // 0D
    bool          allowMipGeneration;      // 0E
    bool          unk0F;                   // 0F
    std::int32_t  mipLevel;                // 10
    std::uint32_t textureTarget;           // 14
    std::uint32_t unk18;                   // 18
};
static_assert(sizeof(RenderTargetProperties) == 0x1C, "RenderTargetProperties size");

struct RendererTarget
{
    void CreateRenderTarget(std::int32_t a_index, const char* a_info, const RenderTargetProperties& a_properties);
};

extern RendererTarget g_rendererTarget;
extern const char     g_renderTargetInfo[];

class BSShaderRenderTargets
{
public:
    void CreateRenderTarget(std::int32_t a_index, const RenderTargetProperties& a_properties);

    RenderTargetProperties renderTargetData[114];  // 00
};
