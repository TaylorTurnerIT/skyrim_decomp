// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x128fa50 Obj128fa50::Text128fa50
// CI hash: 0x128fa50 ?Text128fa50@Obj128fa50@@QEBAPEBDXZ
// Adapted bodies: none.
#include "Obj128fa50.h"

// The target's text, or an empty string when the target is gone.
const char* Obj128fa50::Text128fa50() const
{
    std::shared_ptr<Target128fa50> target = LockTarget128fa50(*this);
    if (!target) {
        return EmptyText1b58020::text;
    }
    return target->Text128fa50();
}
