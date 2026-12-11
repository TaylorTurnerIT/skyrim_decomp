// Source exposure: mixed (image RTTI; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the group layout and pointer helpers are adapted from the accepted ActorKnowledge_7c4030 unit, and the array declarations from the accepted ActorKnowledge_7c4750 unit, both in this repository (MIT).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// ActorKnowledge, NiRefObject, DetectionState, DetectionListener: EXE_RTTI
// listeners, BSTArray, BSTArrayBase, BSTArrayHeapAllocator, NiPointer: CRASHLOGGER_PDB(59818@2026.10.24)
// owner, target, factionFightReaction, shouldAttackTargetTimeStamp, detectionState, flags, detectionQueuedTimeStamp: CRASHLOGGER_PDB(59818@2026.10.24); the record's own fields
// AddReference, DropReference, references, Assign, pointee, IAllocatorFunctor, Grow, Resize, Release, Allocate, Reallocate, Deallocate, _data, _capacity, _size, allocator, Data, Append, AppendSlot: GUESS(low); helper names used by this unit
// AddListener: GUESS(low); the listener-array append this address performs
#pragma once

#include <cstdint>
#include <intrin.h>
#include <new>

class BSTArrayBase
{
public:
    class IAllocatorFunctor
    {
    public:
        virtual bool Grow(std::uint32_t count, std::uint32_t elementSize) const = 0;
        virtual bool Resize(std::uint32_t newCount, std::uint32_t oldCount, std::uint32_t first,
                            std::uint32_t moved, std::uint32_t elementSize) const = 0;
        virtual void Release() const = 0;
        virtual ~IAllocatorFunctor() {}
    };

    std::uint32_t AppendSlot(const IAllocatorFunctor& allocator, std::uint32_t capacity,
                             std::uint32_t elementSize);

    std::uint32_t _size;  // 00
};

class BSTArrayHeapAllocator
{
public:
    bool Allocate(std::uint32_t count, std::uint32_t elementSize);
    bool Reallocate(std::uint32_t newCount, std::uint32_t oldCount, std::uint32_t first,
                    std::uint32_t moved, std::uint32_t elementSize);
    void Deallocate();

    void*         _data;      // 00
    std::uint32_t _capacity;  // 08
};

template <class Allocator>
struct BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
{
public:
    explicit BSTArrayAllocatorFunctor(Allocator* owner) : allocator(owner) {}

    bool Grow(std::uint32_t count, std::uint32_t elementSize) const override
    {
        return allocator->Allocate(count, elementSize);
    }
    bool Resize(std::uint32_t newCount, std::uint32_t oldCount, std::uint32_t first,
                std::uint32_t moved, std::uint32_t elementSize) const override
    {
        return allocator->Reallocate(newCount, oldCount, first, moved, elementSize);
    }
    void Release() const override { allocator->Deallocate(); }

    Allocator* allocator;  // 08
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* Data() const { return static_cast<T*>(_data); }

    template <class Arg>
    void Append(Arg value)
    {
        const std::uint32_t index =
            AppendSlot(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), _capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (Data() + index) T(value);
        }
    }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void Destroy();

    void AddReference()
    {
        // the reference count is shared between threads
        _InterlockedIncrement(&references);
    }
    void DropReference()
    {
        // the reference count is shared between threads
        if (_InterlockedDecrement(&references) == 0) {
            Destroy();
        }
    }

    // 08
    // the reference count is shared between threads
    long references;
};

class DetectionState : public NiRefObject
{
};

class DetectionListener : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    explicit NiPointer(T* object) : pointee(object)
    {
        if (pointee) {
            pointee->AddReference();
        }
    }

    void Assign(T* replacement)
    {
        T* const previous = pointee;
        if (previous != replacement) {
            if (replacement) {
                replacement->AddReference();
            }
            pointee = replacement;
            if (previous) {
                previous->DropReference();
            }
        }
    }

    T* pointee;  // 00
};

class ActorKnowledge : public NiRefObject
{
public:
    virtual ~ActorKnowledge();

    void AddListener(DetectionListener* a_listener);

    std::uint32_t owner;                  // 10
    std::uint32_t target;                 // 14
    std::uint32_t factionFightReaction;   // 18
    float         shouldAttackTargetTimeStamp;  // 1C
    NiPointer<DetectionState> detectionState;  // 20
    BSTArray<NiPointer<DetectionListener>> listeners;  // 28
    std::uint32_t flags;                  // 40
    float         detectionQueuedTimeStamp;  // 44
};
static_assert(0x48 == sizeof(ActorKnowledge), "knowledge record spans 0x48 bytes");
