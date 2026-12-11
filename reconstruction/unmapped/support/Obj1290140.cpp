// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1290140 Obj1290140::Text1290140
// CI hash: 0x1290140 ?Text1290140@Obj1290140@@QEBAPEBDXZ
// Adapted bodies: none.
#include "Obj1290140.h"

// The target's text, or an empty string when the target is gone.
const char* Obj1290140::Text1290140() const
{
    std::shared_ptr<Target1290140> target = LockTarget1290140(*this);
    if (!target) {
        return EmptyText1b58020::text;
    }
    return target->Text1290140();
}
