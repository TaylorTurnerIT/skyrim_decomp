// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h).
// Code origin: reconstruction written from the pinned image listing, on the community declarations in NativeFunctionBase.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NativeFunction4, TESObjectREFR, TESForm: EXE_RTTI
// NativeFunctionBase::MarshallAndDispatch: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Stub, stub, UnpackBool, UnpackArgument, PackObject: GUESS(low)
#pragma once

#include "NativeFunctionBase.h"

class TESForm;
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

    template <>
    inline TESObjectREFR* UnpackArgument<TESObjectREFR*>(const StackFrame& a_frame, std::uint32_t a_index,
        std::uint32_t a_page, IVirtualMachine& a_vm)
    {
        if (a_index < a_frame.size) {
            Variable& var = a_frame.parent->GetStackFrameVariable(&a_frame, a_index, a_page);
            return UnpackObject<TESObjectREFR>(var, a_vm);
        }
        return nullptr;
    }

    inline Variable PackObject(bool a_src, IVirtualMachine&)
    {
        TypeInfo type(TypeInfo::kBool);
        Variable result(type);
        result.value = a_src ? 1u : 0u;
        return result;
    }

    template <class Base, class R, class A0, class A1, class A2, class A3>
    class NativeFunction4 : public NativeFunctionBase
    {
    public:
        using Stub = R (*)(IVirtualMachine* a_vm, std::uint32_t a_stackID, Base* a_base,
            A0 a_arg0, A1 a_arg1, A2 a_arg2, A3 a_arg3);

        bool MarshallAndDispatch(Variable& a_baseValue, IVirtualMachine& a_vm, std::uint32_t a_stackID,
            Variable& a_resultValue, const StackFrame& a_frame) const override  // 16
        {
            const Stack* stack = a_frame.parent;
            std::uint32_t page = stack->GetPageForFrame(&a_frame);
            A0 arg0 = UnpackArgument<A0>(a_frame, 0, page, a_vm);
            A1 arg1 = UnpackArgument<A1>(a_frame, 1, page, a_vm);
            A2 arg2 = UnpackArgument<A2>(a_frame, 2, page, a_vm);
            A3 arg3 = UnpackArgument<A3>(a_frame, 3, page, a_vm);
            Stub callback = stub;
            Base* base = UnpackObject<Base>(a_baseValue, a_vm);
            if (!base) {
                return false;
            }
            R value = callback(&a_vm, a_stackID, base, arg0, arg1, arg2, arg3);
            Variable result = PackObject(value, a_vm);
            a_resultValue = result;
            return true;
        }

        Stub stub;  // 50
    };

    extern template class NativeFunction4<TESObjectREFR, bool, TESForm*, std::uint32_t, bool, TESObjectREFR*>;
}
