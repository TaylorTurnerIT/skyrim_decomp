// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none known. The slot's operator= and Drop follows, same shape, CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiSmartPointer.h:78 (NiPointer::operator=), src/RE/N/NiRefObject.cpp:28 (NiRefObject::DecRefCount), src/RE/N/NiRefObject.cpp:22 (NiRefObject::IncRefCount) (MIT); those bodies were not opened.
// NiAVObject, NiObjectNET, NiObject, NiRefObject: EXE_RTTI
// NiAVObject::collisionObject, NiCollisionObject::Unk_25, NiCollisionObject::sceneObject: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiObjectNET::name, NiObjectNET::controllers, NiObjectNET::extra: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiAVObject::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// NiObject::Slot02..NiObject::Slot24, NiCollisionObject, NiPointerSlotee1250, NiAVObject::unk30, NiAVObject::unk48, NiObjectNET::unk28, NiRefObject::refCount, NiRefObject::unk0C: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

class NiAVObject;

class NiRefObject
{
public:
    NiRefObject();
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // volatile: the count is changed with locked instructions, so other threads share it.
    volatile long refCount;  // 08
    std::uint32_t unk0C;     // 0C
};
static_assert(sizeof(NiRefObject) == 0x10, "ref object size");

class NiObject : public NiRefObject
{
public:
    NiObject();
    ~NiObject() override;

    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
};

// Stand-in for the collision object; the slot that clears the back reference is the only member used.
class NiCollisionObject : public NiObject
{
public:
    virtual void Unk_25(NiAVObject* a_sceneObject);
};

// Owning pointer to a collision object (reference counted).
class NiPointerSlotee1250
{
public:
    NiPointerSlotee1250() : object(nullptr) {}

    ~NiPointerSlotee1250()
    {
        if (object) {
            Drop(object);
        }
    }

    NiPointerSlotee1250& operator=(NiCollisionObject* a_object)
    {
        NiCollisionObject* const previous = object;
        if (previous != a_object) {
            if (a_object) {
                // locked add: the count is shared between threads
                _InterlockedIncrement(&a_object->refCount);
            }
            object = a_object;
            if (previous) {
                Drop(previous);
            }
        }
        return *this;
    }

    NiCollisionObject* operator->() const { return object; }
    explicit operator bool() const { return object != nullptr; }

    NiCollisionObject* object;

private:
    static void Drop(NiCollisionObject* a_object)
    {
        // locked subtract: the count is shared between threads
        const long remaining = _InterlockedDecrement(&a_object->refCount);
        if (remaining == 0) {
            a_object->DeleteThis();
        }
    }
};

class NiObjectNET : public NiObject
{
public:
    NiObjectNET();
    ~NiObjectNET() override;

    // 10
    void* name;
    // 18
    void* controllers;
    // 20
    void* extra;
    // 28
    std::uint8_t unk28[0x8];
};
static_assert(sizeof(NiObjectNET) == 0x30, "net object size");

class NiAVObject : public NiObjectNET
{
public:
    NiAVObject();

    ~NiAVObject() override;

    // 30
    std::uint8_t unk30[0x10];
    // 40
    NiPointerSlotee1250 collisionObject;
    // 48
    std::uint8_t unk48[0xC8];
};
static_assert(sizeof(NiAVObject) == 0x110, "av object size");
static_assert(offsetof(NiAVObject, collisionObject) == 0x40, "collision object position");
