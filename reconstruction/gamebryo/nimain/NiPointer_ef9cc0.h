// Source exposure: mixed (community headers; pinned-image analysis).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: adapted from CommonLibSSE-NG (smart-pointer layout; atomic retain and release bodies).
// Adapted bodies: NiPointer::Retain and NiPointer::Release, following NiRefObject::IncRefCount and NiRefObject::DecRefCount (CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiRefObject.cpp, MIT).
// NiPointer: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// _ptr: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <intrin.h>

template <class T>
class NiPointer
{
public:
	static void Retain(T* a_obj) noexcept
	{
		if (a_obj != nullptr) {
			// atomic reference count increment, as in CommonLibSSE-NG NiRefObject::IncRefCount
			_InterlockedIncrement(reinterpret_cast<volatile long*>(&a_obj->_refCount));
		}
	}

	static void Release(T* a_obj) noexcept
	{
		if (a_obj != nullptr) {
			// atomic reference count decrement, as in CommonLibSSE-NG NiRefObject::DecRefCount
			if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&a_obj->_refCount)) == 0) {
				a_obj->DeleteThis();
			}
		}
	}

	NiPointer() noexcept : _ptr(nullptr) {}

	NiPointer(T* a_object) noexcept : _ptr(a_object)
	{
		Retain(_ptr);
	}

	NiPointer(const NiPointer& a_other) noexcept : _ptr(a_other._ptr)
	{
		Retain(_ptr);
	}

	~NiPointer()
	{
		if (T* const obj = _ptr) {
			Release(obj);
		}
	}

	NiPointer& operator=(T* a_object)
	{
		T* old = _ptr;
		if (old != a_object) {
			if (a_object) {
				// atomic reference count increment, as in CommonLibSSE-NG NiRefObject::IncRefCount
				_InterlockedIncrement(reinterpret_cast<volatile long*>(&a_object->_refCount));
			}
			_ptr = a_object;
			if (old) {
				// atomic reference count decrement, as in CommonLibSSE-NG NiRefObject::DecRefCount
				const long count = _InterlockedDecrement(reinterpret_cast<volatile long*>(&old->_refCount));
				if (count == 0) {
					old->DeleteThis();
				}
			}
		}
		return *this;
	}

	NiPointer& operator=(const NiPointer& a_other)
	{
		T* old = _ptr;
		T* obj = a_other._ptr;
		if (old != obj) {
			if (obj) {
				// atomic reference count increment, as in CommonLibSSE-NG NiRefObject::IncRefCount
				_InterlockedIncrement(reinterpret_cast<volatile long*>(&obj->_refCount));
			}
			_ptr = obj;
			if (old) {
				// atomic reference count decrement, as in CommonLibSSE-NG NiRefObject::DecRefCount
				const long count = _InterlockedDecrement(reinterpret_cast<volatile long*>(&old->_refCount));
				if (count == 0) {
					old->DeleteThis();
				}
			}
		}
		return *this;
	}

	operator T*() const noexcept { return _ptr; }
	T* get() const noexcept { return _ptr; }
	T* operator->() const noexcept { return _ptr; }
	explicit operator bool() const noexcept { return _ptr != nullptr; }
	bool operator==(T* a_rhs) const noexcept { return _ptr == a_rhs; }
	bool operator!=(T* a_rhs) const noexcept { return _ptr != a_rhs; }

	T* _ptr;  // 00
};
