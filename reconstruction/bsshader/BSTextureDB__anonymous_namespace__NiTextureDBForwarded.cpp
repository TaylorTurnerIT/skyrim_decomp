// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from pinned-image observations.
// 0xfd7dd0 BSTextureDB__anonymous_namespace__NiTextureDBForwarded::Func3_140D3C590
// Adapted bodies: none
#include "BSTextureDB__anonymous_namespace__NiTextureDBForwarded.h"

// Forward a texture lookup request to the database loader with cubemap loading disabled.
std::uint32_t BSTextureDB__anonymous_namespace__NiTextureDBForwarded::Func3_140D3C590(
    const char*   a_path,
    void*         a_outTexture,
    bool          a_demand,
    bool          a_isHeightMap,
    std::uint32_t a_mode,
    bool          a_keepSource)
{
    return ForwardTextureRequest(a_path, a_outTexture, a_demand, a_isHeightMap, a_mode, a_keepSource, false);
}
