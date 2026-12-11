// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x128fc90 Obj128fc90::Text128fc90
// CI hash: 0x128fc90 ?Text128fc90@Obj128fc90@@QEBAPEBDXZ
// Adapted bodies: none.
#include "Obj128fc90.h"

// The target's text, or an empty string when the target is gone.
const char* Obj128fc90::Text128fc90() const
{
    std::shared_ptr<Target128fc90> target = LockTarget128fc90(*this);
    if (!target) {
        return EmptyText1b58020::text;
    }
    return target->Text128fc90();
}
