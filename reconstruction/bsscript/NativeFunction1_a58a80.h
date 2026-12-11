// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h).
// Code origin: explicit instantiation of the dispatcher template, written from the pinned image listing on the community declarations in NativeFunctionBase.h.
// SPDX-License-Identifier: CC0-1.0
// TESObjectREFR: EXE_RTTI; the template argument of the owning class, as its RTTI records it
// UnpackArgument: GUESS(low)
#pragma once

#include "NativeFunction1.h"

class TESObjectREFR;

namespace BSScript
{
    template <>
    inline std::uint32_t UnpackArgument<std::uint32_t>(const StackFrame& a_frame, std::uint32_t a_index,
        std::uint32_t a_page, IVirtualMachine&)
    {
        if (a_index < a_frame.size) {
            Variable& var = a_frame.parent->GetStackFrameVariable(&a_frame, a_index, a_page);
            std::int32_t value = (var.type.GetUnmangledRawType() == TypeInfo::kInt)
                ? static_cast<std::int32_t>(var.value)
                : 0;
            return value >= 0 ? static_cast<std::uint32_t>(value) : 0u;
        }
        return 0u;
    }

    // Instantiated in the matching .cpp.
    extern template class NativeFunction1<TESObjectREFR, void, std::uint32_t>;
}
