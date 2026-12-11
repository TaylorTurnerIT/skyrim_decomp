// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h).
// Code origin: reconstruction written from the pinned image listing, on the community declarations in NativeFunctionBase.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NativeFunction2, TESObjectREFR, BSFixedString: EXE_RTTI
// NativeFunctionBase::MarshallAndDispatch: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Stub, stub, GetString, EmptyFixedString, UnpackSInt, UnpackArgument: GUESS(low)
#pragma once

#include "NativeFunctionBase.h"

class TESObjectREFR;

namespace BSScript
{
    const BSFixedString& GetString(const Variable& a_var);
    const BSFixedString& EmptyFixedString();

    template <>
    inline const BSFixedString& UnpackArgument<const BSFixedString&>(const StackFrame& a_frame,
        std::uint32_t a_index, std::uint32_t a_page, IVirtualMachine&)
    {
        if (a_index < a_frame.size) {
            return GetString(a_frame.parent->GetStackFrameVariable(&a_frame, a_index, a_page));
        }
        return EmptyFixedString();
    }

    inline std::int32_t UnpackSInt(const Variable& a_var)
    {
        TypeInfo::RawType type = a_var.type.GetUnmangledRawType();
        if (type == TypeInfo::kInt) {
            return static_cast<std::int32_t>(a_var.value);
        }
        return 0;
    }

    template <>
    inline std::int32_t UnpackArgument<std::int32_t>(const StackFrame& a_frame, std::uint32_t a_index,
        std::uint32_t a_page, IVirtualMachine&)
    {
        if (a_index < a_frame.size) {
            Variable& var = a_frame.parent->GetStackFrameVariable(&a_frame, a_index, a_page);
            return UnpackSInt(var);
        }
        return 0;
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
            Variable result(NoneVariable());
            a_resultValue = result;
            return success;
        }

        Stub stub;  // 50
    };

    extern template class NativeFunction2<TESObjectREFR, void, const BSFixedString&, std::int32_t>;
}
