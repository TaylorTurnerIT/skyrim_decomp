// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x128fb70 Obj128fb70::Text128fb70
// CI hash: 0x128fb70 ?Text128fb70@Obj128fb70@@QEBAPEBDXZ
// Adapted bodies: none.
#include "Obj128fb70.h"

// The target's text, or an empty string when the target is gone.
const char* Obj128fb70::Text128fb70() const
{
    std::shared_ptr<Target128fb70> target = LockTarget128fb70(*this);
    if (!target) {
        return EmptyText1b58020::text;
    }
    return target->Text128fb70();
}
