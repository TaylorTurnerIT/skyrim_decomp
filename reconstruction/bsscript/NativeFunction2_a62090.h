// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h).
// Code origin: reconstruction written from the pinned image listing, on the community declarations in NativeFunctionBase.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NativeFunction2, TESQuest: EXE_RTTI
// NativeFunctionBase::MarshallAndDispatch: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Stub, stub, UnpackBool, UnpackArgument, LocalNoneVariable: GUESS(low)
#pragma once

#include "NativeFunctionBase.h"

class TESQuest;

namespace BSScript
{
    inline const Variable& LocalNoneVariable()
    {
        static Variable none;
        return none;
    }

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

    inline bool UnpackBool(const Variable& a_var)
    {
        return a_var.type.GetUnmangledRawType() == TypeInfo::kBool
            ? (a_var.value != 0)
            : false;
    }

    template <>
    inline bool UnpackArgument<bool>(const StackFrame& a_frame, std::uint32_t a_index,
        std::uint32_t a_page, IVirtualMachine&)
    {
        if (a_index < a_frame.size) {
            Variable& var = a_frame.parent->GetStackFrameVariable(&a_frame, a_index, a_page);
            return UnpackBool(var);
        }
        return false;
    }

    template <class Base, class R, class A0, class A1>
    class NativeFunction2 : public NativeFunctionBase
    {
    public:
        using Stub = R (*)(IVirtualMachine* a_vm, std::uint32_t a_stackID, Base* a_base, A0 a_arg0, A1 a_arg1);

        bool MarshallAndDispatch(Variable& a_baseValue, IVirtualMachine& a_vm, std::uint32_t a_stackID,
            Variable& a_resultValue, const StackFrame& a_frame) const override  // 16
        {
            const Stack* stack = a_frame.parent;
            std::uint32_t page = stack->GetPageForFrame(&a_frame);
            A0 arg0 = UnpackArgument<A0>(a_frame, 0, page, a_vm);
            A1 arg1 = UnpackArgument<A1>(a_frame, 1, page, a_vm);
            Stub callback = stub;
            Base* base = UnpackObject<Base>(a_baseValue, a_vm);
            if (!base) {
                return false;
            }
            R value = callback(&a_vm, a_stackID, base, arg0, arg1);
            Variable result = PackObject(value, a_vm);
            a_resultValue = result;
            return true;
        }

        Stub stub;  // 50
    };

    template <class Base, class A0, class A1>
    class NativeFunction2<Base, void, A0, A1> : public NativeFunctionBase
    {
    public:
        using Stub = void (*)(IVirtualMachine* a_vm, std::uint32_t a_stackID, Base* a_base, A0 a_arg0, A1 a_arg1);

        bool MarshallAndDispatch(Variable& a_baseValue, IVirtualMachine& a_vm, std::uint32_t a_stackID,
            Variable& a_resultValue, const StackFrame& a_frame) const override  // 16
        {
            const Stack* stack = a_frame.parent;
            std::uint32_t page = stack->GetPageForFrame(&a_frame);
            A0 arg0 = UnpackArgument<A0>(a_frame, 0, page, a_vm);
            A1 arg1 = UnpackArgument<A1>(a_frame, 1, page, a_vm);
            Stub callback = stub;
            bool success = true;
            Base* base = UnpackObject<Base>(a_baseValue, a_vm);
            if (base) {
                callback(&a_vm, a_stackID, base, arg0, arg1);
            } else {
                success = false;
            }
            Variable result(LocalNoneVariable());
            a_resultValue = result;
            return success;
        }

        Stub stub;  // 50
    };

    extern template class NativeFunction2<TESQuest, void, std::uint32_t, bool>;
}
