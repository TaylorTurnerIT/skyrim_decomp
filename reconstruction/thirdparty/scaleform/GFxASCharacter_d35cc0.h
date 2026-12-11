// Source exposure: mixed (CrashLogger PDB names and layouts; community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and the CrashLogger layouts; no Scaleform source was used.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// GFxASCharacter, GFxCharacter, GASObject, GASObjectInterface: EXE_RTTI
// GFxASCharacter::GASObjectInterface_Func18, GRefCountBaseGC, GRefCountBaseGC::refCount: CRASHLOGGER_PDB(59818@2026.10.24)
// GFxCharacter::GetScriptObject, GFxCharacter::Slot01 to Slot3F, GFxCharacter::GetBoundScriptObject, GFxCharacter::GetScriptObject, GASObjectInterface::Slot01 to Slot11, GRefCountBaseGC::Slot00, GRefCountBaseGC::AddRef, GRefCountBaseGC::Release, GRefCountBaseGC::ReleaseInternal, GRefCountBaseGC::unk14, GFxCharacter::unk08, GFxCharacter::unk24: GUESS(low)
// GFxCharacter::resourceID, ::createdFrame, ::parentClip, ::colorTransform, ::matrix, GFxCharacter::unk70, ::unk78, ::unk80, ::unk88, ::unk8C, ::unk90, ::unk94, ::unk96, GFxSprite, GASObjectInterface::unk08, GASObjectInterface::__proto__: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); resourceID is a plain id word, colorTransform and matrix plain float arrays of the same byte sizes as the NG types; the interface members follow the merged reconstruction/thirdparty/scaleform/GASObject.h
// GRefCountBaseGC::unk08, GRefCountBaseGC::unk18, GASObject::unk38, ::unk40, ::unk48, ::unk50, ::unk58, ::unk60: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstddef>
#include <cstdint>

// The collected reference count base: the count keeps flag bits above its low 26 bits.
class GRefCountBaseGC
{
public:
    virtual void Slot00();

    void AddRef() { refCount = (refCount + 1) & 0x8FFFFFFF; }
    void Release()
    {
        if (refCount & 0x3FFFFFF) {
            --refCount;
            ReleaseInternal();
        }
    }

    // Out of line; runs once a reference has been dropped.
    void ReleaseInternal();

    void* unk08;
    // 10
    std::uint32_t refCount;
    std::uint32_t unk14;
    std::uint64_t unk18;
};
static_assert(sizeof(GRefCountBaseGC) == 0x20, "collected count base size");

class GASObject;

class GASObjectInterface
{
public:
    virtual ~GASObjectInterface();
    virtual void Slot01();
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
    // 12
    virtual bool GASObjectInterface_Func18(void* first, void* second, bool flag);

    // 08
    std::uint64_t unk08;
    // 10
    GASObject* __proto__;
};

// Six 8-byte fields follow the two bases; CommonLibSSE-NG and the CrashLogger layout give them only placeholder names.
class GASObject : public GRefCountBaseGC, public GASObjectInterface
{
public:
    // 38
    std::uint64_t unk38;
    std::uint64_t unk40;
    std::uint64_t unk48;
    std::uint64_t unk50;
    std::uint64_t unk58;
    std::uint64_t unk60;
};
static_assert(sizeof(GASObject) == 0x68, "script object size");

class GFxSprite;

class GFxCharacter
{
public:
    virtual ~GFxCharacter();
    virtual void Slot01();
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
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    // 40
    virtual GASObject* GetBoundScriptObject();
    // 41
    virtual GASObject* GetScriptObject();

    // 08
    // the reference count, the weak proxy and the log base's table pointer
    std::uint8_t unk08[0x18];
    // 20
    std::uint32_t resourceID;
    std::uint32_t unk24;
    // 28
    std::int64_t createdFrame;
    // 30
    GFxSprite* parentClip;
    // 38
    float colorTransform[0x2][0x4];
    // 58
    float matrix[0x2][0x3];
    // 70
    std::uint64_t unk70;
    std::uint64_t unk78;
    std::uint64_t unk80;
    // 88
    std::uint32_t unk88;
    std::uint32_t unk8C;
    std::uint32_t unk90;
    std::uint16_t unk94;
    std::uint16_t unk96;
};
static_assert(sizeof(GFxCharacter) == 0x98, "character base size");

class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
public:
    // Passes the call on to the character's bound script object, holding a reference while it runs.
    bool GASObjectInterface_Func18(void* first, void* second, bool flag) override;
};
