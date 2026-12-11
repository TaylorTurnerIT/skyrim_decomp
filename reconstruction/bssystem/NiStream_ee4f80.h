// Source exposure: mixed (community declarations; a sibling decompilation file opened while drafting; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/gamebryo2.2/corelibs/nimain/nitlargearray.inl:60 (line 60 is the first line of that file's set-at helper, a member function whose body ends at line 78; it has the same branch shape as NiObjectTable::SetAt; the file was opened while drafting, after that branch structure was already written; nothing was adapted from it; CC0-1.0)
// NiStream: EXE_RTTI
// NiStream::Functionee4f80, NiStream::loadedCount, NiObjectTable, NiObjectTable::SetAt, NiObjectTable::data, NiObjectTable::capacity, NiObjectTable::freeIdx, NiObjectTable::size, NiObjectTable::growthSize, NiRefObject, NiRefObject::refCount, NiObjectPtr: GUESS(low)
// NiStream::objects, NiRefObject::DeleteThis: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

// Reference counted base of the stream objects; the count sits right after the vtable pointer.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // volatile: the count is changed with locked instructions, so other threads share it.
    volatile long refCount;  // 08
    std::uint32_t unk0C;     // 0C
};
static_assert(sizeof(NiRefObject) == 0x10, "ref object size");

// Owning pointer; the count is changed with locked instructions because other threads share it.
class NiObjectPtr
{
public:
    NiObjectPtr(NiRefObject* a_object)
    {
        object = a_object;
        if (object) {
            // locked add: the count is shared between threads
            _InterlockedIncrement(&object->refCount);
        }
    }

    NiObjectPtr(const NiObjectPtr& a_other) : NiObjectPtr(a_other.object) {}

    ~NiObjectPtr()
    {
        if (object) {
            Release(object);
        }
    }

    NiObjectPtr& operator=(NiRefObject* a_object)
    {
        NiRefObject* const previous = object;
        if (previous != a_object) {
            if (a_object) {
                // locked add: the count is shared between threads
                _InterlockedIncrement(&a_object->refCount);
            }
            object = a_object;
            if (previous) {
                Release(previous);
            }
        }
        return *this;
    }

    NiObjectPtr& operator=(const NiObjectPtr& a_other) { return *this = a_other.object; }
    bool operator==(const NiObjectPtr& a_other) const { return object == a_other.object; }
    bool operator!=(const NiObjectPtr& a_other) const { return object != a_other.object; }

    NiRefObject* object;

private:
    static void Release(NiRefObject* a_object)
    {
        // locked subtract: the count is shared between threads
        const long remaining = _InterlockedDecrement(&a_object->refCount);
        if (remaining == 0) {
            a_object->DeleteThis();
        }
    }
};

// The growable table of loaded objects: slots, a used extent and a count of filled slots.
// The element type is a parameter; an empty slot is one equal to an element built from null.
template <class T>
class NiObjectTable
{
public:
    virtual ~NiObjectTable();

    // Stores an element in a slot, extending the used extent and keeping the filled-slot count current.
    void SetAt(std::uint32_t a_index, const T& a_element)
    {
        if (a_index >= freeIdx) {
            freeIdx = a_index + 1;
            if (a_element != T(nullptr)) {
                ++size;
            }
        } else if (a_element != T(nullptr)) {
            if (data[a_index] == T(nullptr)) {
                ++size;
            }
        } else if (data[a_index] != T(nullptr)) {
            --size;
        }
        data[a_index] = a_element;
    }

    // 08
    T* data;
    // 10
    std::uint32_t capacity;
    // 14
    std::uint32_t freeIdx;
    // 18
    std::uint32_t size;
    // 1C
    std::uint32_t growthSize;
};
static_assert(sizeof(NiObjectTable<NiObjectPtr>) == 0x20, "table size");

class NiStream
{
public:
    virtual ~NiStream();  // 00

    // Stores a loaded object in the slot the load index points at.
    void Functionee4f80(NiRefObject* a_object);

    // 008
    std::uint8_t unk008[0x210];
    // 218
    NiObjectTable<NiObjectPtr> objects;
    // 238
    std::uint8_t unk238[0xA8];
    // 2E0
    std::uint32_t loadedCount;
};
static_assert(offsetof(NiStream, objects) == 0x218, "objects table position");
static_assert(offsetof(NiStream, loadedCount) == 0x2E0, "load index position");
