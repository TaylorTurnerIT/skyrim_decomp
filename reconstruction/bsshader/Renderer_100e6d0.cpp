// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x100e6d0 BSGraphics::Renderer::SaveRenderTargetToFile
// Adapted bodies: none
#include "Renderer_100e6d0.h"

namespace BSGraphics
{
    // Fetch the swap-chain back buffer or indexed render-target texture and write it to disk.
    void Renderer::SaveRenderTargetToFile(std::uint32_t a_renderTarget, const char* a_filePath, std::uint32_t a_textureFileFormat)
    {
        ID3D11Texture2D* texture = nullptr;
        if (a_renderTarget == 0) {
            g_currentRenderWindow->swapChain->GetBuffer(0, g_iidID3D11Texture2D, reinterpret_cast<void**>(&texture));
        } else {
            texture = data.renderTargets[a_renderTarget].texture;
        }
        SaveTextureToFile(texture, a_filePath, a_textureFileFormat);
    }
}
