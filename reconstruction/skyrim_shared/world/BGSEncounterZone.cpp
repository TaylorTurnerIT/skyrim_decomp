// Source exposure: mixed. Written from local instruction listings of the
// pinned image, with names from CharmedBaryon/CommonLibSSE-NG b93280e (MIT) and the shape of SaveGame read from momusdigital/fnv_decomp@91e1b6e8 src/bgsencounterzone.cpp:302 (names and order of the two guarded writes only; no layout taken).
// Sibling source: momusdigital/fnv_decomp@91e1b6e8 src/bgsencounterzone.cpp:302
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (resemblance note only, not a source: TestBit resembles this body, which was not opened; nothing was adapted from it; CC0-1.0)
// Other references: SetFormFlag at 0x1e60b0 (the same function as SetInitialized in FreeFunction_1e60b0.cpp), the level scale float at 0x207b5f8, the global sized operator delete at 0x15a743c.
// Bodies adapted from community sources are listed above; tools/check_origin.py reports none other above its threshold at CommonLibSSE-NG b93280e, powerof3/CommonLibSSE 654e55f and fnv_decomp 91e1b6e8.
// 0x28f5e0 BGSEncounterZone::InitializeData
// 0x28fcb0 BGSEncounterZone::Revert
// 0x28fe70 BGSEncounterZone::~BGSEncounterZone
// 0x28fc40 BGSEncounterZone::LoadGame
// 0x28fbc0 BGSEncounterZone::SaveGame
// 0x28f9e0 BGSEncounterZone::GetLevel
// 0x28f850 BGSEncounterZone::InitItemImpl
#include "BGSEncounterZone.h"

#include <cstring>

// TestBit: GUESS(low); a flag-word bit test by bit index, taking the word by value.
inline bool TestBit(std::uint32_t a_flags, std::uint32_t a_bit)
{
    return ((a_flags >> a_bit) & 1) != 0;
}

// GetChangeFlags: GUESS(low); the save buffer's change-flag dword sits at 0x1b, unaligned, past the byte TESForm.h models.
static std::uint32_t GetChangeFlags(BGSSaveFormBuffer* a_buf)
{
    return *reinterpret_cast<std::uint32_t*>(&a_buf->unk1B);
}

// Not compared: defined so that this unit emits the vftable and with it the deleting destructor.
BGSEncounterZone::BGSEncounterZone()
{
}

BGSEncounterZone::~BGSEncounterZone()
{
}

void BGSEncounterZone::InitializeData()
{
    std::memset(&data, 0, sizeof(data));
    std::memset(&gameData, 0, sizeof(gameData));
}

void BGSEncounterZone::Revert(BGSLoadFormBuffer* a_buf)
{
    TESForm::Revert(a_buf);
    if (a_buf->oldChangeFlags & ChangeFlags::kGameData) {
        gameData.detachTime = 0;
        gameData.attachTime = 0;
        gameData.resetTime = 0;
        gameData.zoneLevel = 0;
        gameData.pad0D = 0;
    }
}

void BGSEncounterZone::LoadGame(BGSLoadFormBuffer* a_buf)
{
    TESForm::LoadGame(a_buf);
    if (TestBit(a_buf->changeFlags, 1)) {
        std::uint8_t zoneFlags = 0;
        a_buf->LoadDataEndian(&zoneFlags, 1, 1);
    }
    if (a_buf->changeFlags & ChangeFlags::kGameData) {
        a_buf->LoadDataEndian(&gameData, 16, 1);
    }
}

void BGSEncounterZone::SaveGame(BGSSaveFormBuffer* a_buf)
{
    TESForm::SaveGame(a_buf);
    if (TestBit(GetChangeFlags(a_buf), 1)) {
        std::uint8_t zoneFlags = data.flags & 1;
        a_buf->SaveDataEndian(&zoneFlags, 1, 1, 0);
    }
    if (GetChangeFlags(a_buf) & ChangeFlags::kGameData) {
        a_buf->SaveDataEndian(&gameData, 16, 1, 0);
    }
}

// BGSEncounterZone::GetLevel (0x28f9e0): near-miss at near-miss/0x28f9e0.cpp

void BGSEncounterZone::InitItemImpl()
{
    if (!TestBit(formFlags, 3)) {
        std::uint32_t id = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(data.zoneOwner));
        if (id != 0) {
            AddCompileIndex(id, GetFile(-1));
            data.zoneOwner = LookupByID(id);
        }
        id = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(data.location));
        if (id != 0) {
            AddCompileIndex(id, GetFile(-1));
            data.location = dynamic_cast<BGSLocation*>(LookupByID(id));
        }
        SetFormFlag(true);
    }
}
