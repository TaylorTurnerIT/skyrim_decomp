// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations on shared NativeFunction1 declarations.
// NativeFunction1, TESObjectREFR: EXE_RTTI
// UnpackArgument, PackObject: GUESS(low)
#pragma once

#include "NativeFunction1.h"

class TESObjectREFR;

namespace BSScript
{
    template <>
    inline bool UnpackArgument<bool>(const StackFrame& a_frame, std::uint32_t a_index,
        std::uint32_t a_page, IVirtualMachine&)
    {
        if (a_index < a_frame.size) {
            Variable& var = a_frame.parent->GetStackFrameVariable(&a_frame, a_index, a_page);
            if (var.type.GetUnmangledRawType() == TypeInfo::kBool) {
                return var.value != 0;
            }
        }
        return false;
    }

    inline Variable PackObject(bool a_src, IVirtualMachine&)
    {
        TypeInfo type(TypeInfo::kBool);
        Variable result(type);
        result.value = a_src ? 1u : 0u;
        return result;
    }

    extern template class NativeFunction1<TESObjectREFR, bool, bool>;
}
