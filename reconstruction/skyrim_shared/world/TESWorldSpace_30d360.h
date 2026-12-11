// Source exposure: mixed (binary-analysis of the pinned image, community-headers, CrashLogger PDB names, symbol files).
// Code origin: original reconstruction from binary analysis; a second view of the class in TESWorldSpace.h for two functions.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESWorldSpace, TESObjectCELL, TESFile, TESForm, BaseFormComponent, BGSLargeRefData, BGSEncounterZone, BGSLocation, formID, formFlags, cellFlags, worldSpace, largeRefData, encounterZone, location: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// AddCompileIndex, GetFile, LookupByID: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESWorldSpace::GetLocation: SYMBOLS(tesv-2013-map); identification at this address is inferred
// Function30d360, Function291880, Function616430, Function30ebe0, IsRecordFileLoaded, Unk3223E18, g_unk3223E18, gDefaultEncounterZone: GUESS(low) STANDIN
// encounterZoneID: GUESS(low) STANDIN; the union of this id with the encounterZone pointer at 0x220 is an unproven layout guess
#pragma once

#include "FlagWord.h"
#include "skyrim/controls/TESDataHandler.h"
#include <cstddef>
#include <cstdint>

class BGSLocation;
class TESWorldSpace;
class TESObjectCELL;

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESFile {
public:
    bool IsRecordFileLoaded();
};

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
};

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESForm : public BaseFormComponent {
public:
    static void     AddCompileIndex(std::uint32_t& a_id, TESFile* a_file);
    TESFile*        GetFile(std::int32_t a_idx = -1) const;
    static TESForm* LookupByID(std::uint32_t a_formID);

    void*         sourceFiles;      // 08
    std::uint32_t formFlags;        // 10
    std::uint32_t formID;           // 14
    std::uint16_t inGameFormFlags;  // 18
    std::uint8_t  formType;         // 1A
    std::uint8_t  unk1B[5];         // 1B
};
static_assert(sizeof(TESForm) == 0x20, "TESForm size");

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESObjectCELL : public TESForm {
public:
    std::uint8_t   unk020[0x20];  // 020
    std::uint16_t  cellFlags;     // 040
    std::uint8_t   unk042[0xE6];  // 042
    TESWorldSpace* worldSpace;    // 128
};
static_assert(offsetof(TESObjectCELL, cellFlags) == 0x40, "cell flags offset");
static_assert(offsetof(TESObjectCELL, worldSpace) == 0x128, "cell world offset");

class Unk3223E18 {
public:
    void Function616430(TESObjectCELL* a_cell, std::uint32_t a_arg);
};

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
struct BGSLargeRefData {
    void Function291880();
};

// The location sits at 0x28.
// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BGSEncounterZone : public TESForm {
public:
    std::uint8_t unk20[0x8];  // 20
    BGSLocation* location;    // 28
};

extern Unk3223E18* g_unk3223E18;
extern BGSEncounterZone* gDefaultEncounterZone;

// Partial stand-in, open R1 work: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESWorldSpace : public TESForm {
public:
    void Function30d360(TESObjectCELL* a_cell);
    void Function30ebe0(TESObjectCELL* a_cell);
    BGSLocation* GetLocation();

    std::uint8_t      unk20[0x200];  // 020
    union {
        BGSEncounterZone* encounterZone;    // 220
        std::uint32_t     encounterZoneID;  // 220
    };
    BGSLocation*      location;       // 228
    std::uint8_t      unk230[0x20];   // 230
    BGSLargeRefData   largeRefData;   // 250
};
static_assert(offsetof(TESWorldSpace, encounterZone) == 0x220, "world encounter zone offset");
static_assert(offsetof(TESWorldSpace, location) == 0x228, "world location offset");
static_assert(offsetof(TESWorldSpace, largeRefData) == 0x250, "world large reference offset");
