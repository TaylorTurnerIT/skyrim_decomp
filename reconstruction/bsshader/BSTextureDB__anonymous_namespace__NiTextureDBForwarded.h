// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from pinned-image observations.
// BSTextureDB__anonymous_namespace__NiTextureDBForwarded, Func3_140D3C590: CRASHLOGGER_PDB(59818@2026.10.24)
// ForwardTextureRequest: GUESS(low)
#pragma once

#include <cstdint>

std::uint32_t ForwardTextureRequest(
    const char*   a_path,
    void*         a_outTexture,
    bool          a_demand,
    bool          a_isHeightMap,
    std::uint32_t a_mode,
    bool          a_keepSource,
    bool          a_cube);

class BSTextureDB__anonymous_namespace__NiTextureDBForwarded
{
public:
    std::uint32_t Func3_140D3C590(
        const char*   a_path,
        void*         a_outTexture,
        bool          a_demand,
        bool          a_isHeightMap,
        std::uint32_t a_mode,
        bool          a_keepSource);  // compared: 0xfd7dd0
};
