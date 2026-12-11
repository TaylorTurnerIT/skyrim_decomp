// Source exposure: mixed (executable RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// 0x3c43b0 TESNPC::Function3c43b0
// Adapted bodies: none
#include "TESNPC_3c43b0.h"

bool TESNPC::Function3c43b0(void* /*unused*/, Target3c43b0* holder, BoundForm3c43b0* boundObj)
{
    bool result = false;
    switch (static_cast<std::uint32_t>(boundObj->formType)) {
    case kForm1a:
        Function27eae0(boundObj, unk158, holder, unk038 & 1);
        result = true;
        break;
    case kForm1f:
        Function21b020(holder->actor, boundObj, true);
        result = true;
        break;
    case kForm29:
        Function21a350(holder->actor, boundObj, false);
        result = true;
        break;
    case kForm2a:
        Function21ad20(holder->actor, boundObj);
        result = true;
        break;
    }
    return result;
}
