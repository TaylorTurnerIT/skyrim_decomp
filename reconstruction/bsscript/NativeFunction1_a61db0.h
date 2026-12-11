// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h).
// Code origin: explicit instantiation of the dispatcher template, written from the pinned image listing on the community declarations in NativeFunctionBase.h.
// SPDX-License-Identifier: CC0-1.0
// TESQuest: EXE_RTTI; the template argument of the owning class, as its RTTI records it
// UnpackArgument, PackObject: GUESS(low)
#pragma once

#include "NativeFunction1.h"

class TESQuest;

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

    inline Variable PackObject(bool a_src, IVirtualMachine&)
    {
        TypeInfo type(TypeInfo::kBool);
        Variable result(type);
        result.value = a_src ? 1u : 0u;
        return result;
    }

    // Instantiated in the matching .cpp.
    extern template class NativeFunction1<TESQuest, bool, std::uint32_t>;
}
