// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf1bf50 NiAdditionalGeometryData::IsEqual
// Adapted bodies: none
#include "NiAdditionalGeometryData_f1bf50.h"

#include <cstring>

// Compare vertex counts, data streams, and backing block against another NiObject.
bool NiAdditionalGeometryData::IsEqual(NiObject* a_object)
{
    if (!NiObject::IsEqual(a_object)) {
        return false;
    }

    auto* other = static_cast<NiAdditionalGeometryData*>(a_object);
    if (numVertices != other->numVertices) {
        return false;
    }
    if (numStreams != other->numStreams) {
        return false;
    }

    for (std::uint32_t i = 0; i < numStreams; ++i) {
        const NiAGDDataStream& rhs = other->dataStreams[i];
        const NiAGDDataStream& lhs = dataStreams[i];
        if (lhs.unknown01 != rhs.unknown01 ||
            lhs.unknown02 != rhs.unknown02 ||
            lhs.unknown04 != rhs.unknown04 ||
            lhs.unknown03 != rhs.unknown03 ||
            lhs.unknown08 != rhs.unknown08 ||
            lhs.unknown00 != rhs.unknown00) {
            return false;
        }
    }

    // BUG: original returns false when sizes match and memcmp reports equality, and true otherwise.
    if (dataBlockSize == other->dataBlockSize &&
        std::memcmp(dataBlock, other->dataBlock, dataBlockSize) == 0) {
        return false;
    }

    return true;
}
