// Source exposure: mixed (community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and declarations only; no Scaleform SDK source was used; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// GASObject, GASObjectInterface, GASRefCountBase, unk08, unk18: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GASValue, GASValue::~GASValue, GASValue::DropRefs: CRASHLOGGER_PDB(59818@2026.10.24)
// kFirstReferenceType: GUESS(low)
// GFxSprite: STANDIN GUESS(low); placeholder for the queued owner, the function's real owner is ObjectToValued62970
// ObjectToValued62970, ObjectToValued62970::Functiond62970, result, object, GASValue::SetAsObject, GASValue::SetUndefined, type, kUndefined, GetObjectType, kObjectType0B, InterfaceSlot01, Slot00, Slot01, unk00, unk01, unk10: GUESS(low)
#pragma once

#include <cstdint>

class GASRefCountBase
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual ~GASRefCountBase();

    // 08
    void* unk08;
    // 10
    std::uint32_t unk10;
    // 18
    std::uint64_t unk18;
};

class GASObjectInterface
{
public:
    // Object kind this unit turns into an object value (its Scaleform name is not known).
    static constexpr int kObjectType0B = 0xB;

    virtual ~GASObjectInterface();
    virtual void InterfaceSlot01();
    virtual int GetObjectType() const;
};

class GASObject : public GASRefCountBase, public GASObjectInterface
{
};

class GASValue
{
public:
    // Value type tag of an undefined value.
    static constexpr std::uint8_t kUndefined = 0;
    // Types from this tag up hold a reference (guess).
    static constexpr std::uint8_t kFirstReferenceType = 5;

    ~GASValue();

    void DropRefs();
    void SetAsObject(GASObject* source);

    void SetUndefined()
    {
        DropRefs();
        type = kUndefined;
    }

    // 00
    std::uint8_t type;
    // 01
    std::uint8_t unk01[0x7];
};

// Stores an object into a value, or clears the value when the object is of another kind.
class ObjectToValued62970
{
public:
    void Functiond62970();  // compared: 0xd62970

    // 00
    void* unk00;
    // 08
    GASValue* result;
    // 10
    GASObjectInterface* object;
};

// Placeholder for the queued owner; see the label above.
class GFxSprite
{
};
