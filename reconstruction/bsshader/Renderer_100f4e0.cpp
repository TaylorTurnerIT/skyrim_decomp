// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100f4e0 Renderer::DispatchCSShader
// Adapted bodies: none
#include "Renderer_100f4e0.h"

// Flush compute state, bind the compute shader and constant buffer, and dispatch the thread groups.
void Renderer::DispatchCSShader(ComputeShader* a_shader, std::uint32_t a_threadGroupCountX, std::uint32_t a_threadGroupCountY, std::uint32_t a_threadGroupCountZ)
{
    UpdateComputeState(true);
    g_rendererContext->CSSetShader(a_shader->shader, nullptr, 0);
    g_rendererContext->CSSetConstantBuffers(0, 1, &g_computeConstantBuffer);
    g_rendererContext->Dispatch(a_threadGroupCountX, a_threadGroupCountY, a_threadGroupCountZ);
}
