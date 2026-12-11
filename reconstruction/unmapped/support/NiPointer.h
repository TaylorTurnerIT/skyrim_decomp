// Build sse-steam-1-7-104. Source exposure: mixed (binary-analysis of the pinned image listing, community headers, sibling source).
// Code origin: adapted in part; the declaration follows the community header, NiPointer::~NiPointer is adapted from the siblings below, the other bodies are written from the declaration's observed behavior.
// Sibling pins: AGENTS.md ('Keep private inputs private') lists momusdigital/fnv_decomp@2b07cb3e (CC0-1.0) and momusdigital/f3_decomp@f5bac1b5 (CC0-1.0) as permitted sibling pins.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: NiPointer::~NiPointer (momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp, CC0-1.0; momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp, CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp (adapted: NiPointer::~NiPointer; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp (adapted: NiPointer::~NiPointer; CC0-1.0)
// NiPointer, NiPointer::get, NiPointer::reset, IncRefCount, DecRefCount, _ptr: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// NiPointer::~NiPointer: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// NiPointer::~NiPointer: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// Shared by the units that hold counted pointers. T supplies IncRefCount and DecRefCount.
#pragma once

template <class T>
class NiPointer
{
public:
    NiPointer() noexcept : _ptr(nullptr) {}

    explicit NiPointer(T* a_ptr) noexcept : _ptr(a_ptr)
    {
        if (_ptr) {
            _ptr->IncRefCount();
        }
    }

    NiPointer(const NiPointer& a_rhs) : _ptr(a_rhs._ptr)
    {
        if (_ptr) {
            _ptr->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (_ptr) {
            _ptr->DecRefCount();
        }
    }

    NiPointer& operator=(T* a_ptr)
    {
        if (_ptr != a_ptr) {
            T* oldPtr = _ptr;
            if (a_ptr) {
                a_ptr->IncRefCount();
            }
            _ptr = a_ptr;
            if (oldPtr) {
                oldPtr->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& a_rhs)
    {
        T* oldPtr = _ptr;
        T* newPtr = a_rhs._ptr;
        if (oldPtr != newPtr) {
            if (newPtr) {
                newPtr->IncRefCount();
            }
            _ptr = newPtr;
            if (oldPtr) {
                oldPtr->DecRefCount();
            }
        }
        return *this;
    }

    T* get() const noexcept { return _ptr; }
    T* operator->() const noexcept { return _ptr; }
    operator T*() const noexcept { return _ptr; }
    explicit operator bool() const noexcept { return _ptr != nullptr; }

    void reset()
    {
        if (_ptr) {
            _ptr->DecRefCount();
        }
        _ptr = nullptr;
    }

    T* _ptr;  // 00
};
