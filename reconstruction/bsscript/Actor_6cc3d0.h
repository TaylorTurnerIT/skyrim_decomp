// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Actor, TESObjectREFR, TESForm, ActorValueOwner: EXE_RTTI
// Actor::HandleHealthDamage, Actor::Kill_impl2: CRASHLOGGER_PDB(59818@2026.10.24); only the names, the parameters follow the listing
// TESObjectREFR::IsDead, ActorValueOwner::GetActorValue: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Actor::Function6cef50, kHealth6cc3d0, TESForm::unk18, TESForm::unk1B, TESObjectREFR::unk30, TESObjectREFR::unk90, BSHandleRefObject, BSHandleRefObject::refCount08, BSHandleRefObject::unk0C, ExtraDataList::head, ExtraDataList::presenceMask, ExtraDataList, ExtraDataList::unk10, ExtraDataList::writerThread, ExtraDataList::lockCount, Actor::unk98, Actor::actorValueOwner, SlotNN: GUESS(low)
// TESForm::sourceFiles, TESForm::formFlags, TESForm::formID, TESForm::formType: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectREFR::data, TESObjectREFR::parentCell, TESObjectREFR::loadedData, TESObjectREFR::extraList, OBJ_REFR::objectReference, OBJ_REFR::angle, OBJ_REFR::location, NiPoint3, NiPoint3::x, NiPoint3::y, NiPoint3::z: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstdint>

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(std::int32_t a_value);  // 01
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B(); virtual void Slot0C();
    virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual void Slot19(); virtual void Slot1A(); virtual void Slot1B(); virtual void Slot1C(); virtual void Slot1D(); virtual void Slot1E();
    virtual void Slot1F(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot2A();
    virtual void Slot2B(); virtual void Slot2C(); virtual void Slot2D(); virtual void Slot2E(); virtual void Slot2F(); virtual void Slot30();
    virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot3A(); virtual void Slot3B(); virtual void Slot3C();
    virtual void Slot3D(); virtual void Slot3E(); virtual void Slot3F(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42();
    virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48();
    virtual void Slot49(); virtual void Slot4A(); virtual void Slot4B(); virtual void Slot4C(); virtual void Slot4D(); virtual void Slot4E();
    virtual void Slot4F(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54();
    virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot5A();
    virtual void Slot5B(); virtual void Slot5C(); virtual void Slot5D(); virtual void Slot5E(); virtual void Slot5F(); virtual void Slot60();
    virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64(); virtual void Slot65(); virtual void Slot66();
    virtual void Slot67(); virtual void Slot68(); virtual void Slot69(); virtual void Slot6A(); virtual void Slot6B(); virtual void Slot6C();
    virtual void Slot6D(); virtual void Slot6E(); virtual void Slot6F(); virtual void Slot70(); virtual void Slot71(); virtual void Slot72();
    virtual void Slot73(); virtual void Slot74(); virtual void Slot75(); virtual void Slot76(); virtual void Slot77(); virtual void Slot78();
    virtual void Slot79(); virtual void Slot7A(); virtual void Slot7B(); virtual void Slot7C(); virtual void Slot7D(); virtual void Slot7E();
    virtual void Slot7F(); virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83(); virtual void Slot84();
    virtual void Slot85(); virtual void Slot86(); virtual void Slot87(); virtual void Slot88(); virtual void Slot89(); virtual void Slot8A();
    virtual void Slot8B(); virtual void Slot8C(); virtual void Slot8D(); virtual void Slot8E(); virtual void Slot8F(); virtual void Slot90();
    virtual void Slot91(); virtual void Slot92(); virtual void Slot93(); virtual void Slot94(); virtual void Slot95(); virtual void Slot96();
    virtual void Slot97(); virtual void Slot98();

    // 08
    void* sourceFiles;
    // 10
    std::uint32_t formFlags;
    // 14
    std::uint32_t formID;
    // 18
    std::uint16_t unk18;
    // 1A
    std::uint8_t formType;
    // 1B
    std::uint8_t unk1B[0x5];
};
static_assert(sizeof(TESForm) == 0x20, "TESForm has a vtable and 0x18 bytes of data");

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // 08
    std::int32_t refCount08;
    // 0C
    std::uint32_t unk0C;
};

struct NiPoint3
{
    // 00
    float x;
    // 04
    float y;
    // 08
    float z;
};

struct OBJ_REFR
{
    // 00
    void* objectReference;
    // 08
    NiPoint3 angle;
    // 14
    NiPoint3 location;
    // 20
};
static_assert(sizeof(OBJ_REFR) == 0x20, "reference data size");

struct ExtraDataList
{
    // 00
    void* head;
    // 08
    void* presenceMask;
    // 10
    void* unk10;
    // 18
    std::uint32_t writerThread;
    // 1C
    std::uint32_t lockCount;
};
static_assert(0x20 == sizeof(ExtraDataList), "the list and its lock fill 0x20 bytes");

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual bool IsDead(bool a_notEssential);  // 0x99

    // 30
    std::uint8_t unk30[0x10];
    // 40
    OBJ_REFR data;
    // 60
    void* parentCell;
    // 68
    void* loadedData;
    // 70
    ExtraDataList extraList;
    // 90
    std::uint8_t unk90[0x8];
};
static_assert(sizeof(TESObjectREFR) == 0x98, "TESObjectREFR size");

class Actor : public TESObjectREFR
{
public:
    static constexpr std::int32_t kHealth6cc3d0 = 0x18;

    // Applies damage to the actor's health and kills it when the health is spent.
    void HandleHealthDamage(Actor* a_attacker, float a_damage);

    bool Function6cef50(Actor* a_attacker, float a_health);
    void Kill_impl2(Actor* a_attacker, float a_damage, bool a_sendEvent, bool a_flag);

    // 98
    std::uint8_t unk98[0x20];
    // B8
    ActorValueOwner actorValueOwner;
};
