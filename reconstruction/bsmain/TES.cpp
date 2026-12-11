// Source exposure: mixed (community headers; CrashLogger PDB names; symbol files; sibling source; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// BSGeometry::shaderProperty: COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0); declared there as a NiPointer at offset 128, a raw pointer here
// Code origin: adapted in part; original reconstruction, except the bodies named in the Adapted bodies line.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// Sibling pins: AGENTS.md ('Keep private inputs private') lists momusdigital/fnv_decomp@2b07cb3e (CC0-1.0) and momusdigital/f3_decomp@f5bac1b5 (CC0-1.0) as permitted sibling pins.
// Adapted bodies: TES::GetLandMaterialType, TES::ResumeMasterFileLoads and TES::CancelMasterFileLoads (fo4-private@1b765c70, author-permission).
// Sibling source: momusdigital/fnv_decomp@2b07cb3e include/TESWorldSpace.h:63 (TESWorldSpace::GetWorldTerrainManager: name and declaration only)
// Sibling source: fo4-private@1b765c70 src/Shared/FileIO/TES.cpp:158 (TES::GetLandMaterialType)
// Sibling source: fo4-private@1b765c70 src/Shared/FileIO/TES.cpp:702 (TES::ResumeMasterFileLoads)
// Sibling source: fo4-private@1b765c70 src/Shared/FileIO/TES.cpp:695 (TES::CancelMasterFileLoads)
// TES::GetLandMaterialType, TES::ResumeMasterFileLoads, TES::CancelMasterFileLoads: SIBLING(fo4-private@1b765c70, author-permission)
// TES deleting destructor owner and allocation size: CRASHLOGGER_PDB(59818@2026.10.24)
// TES::ScalarDeletingDestructor, DestroyTES, FreeTES: GUESS(low) STANDIN
// Function1a2200, Function1a2200Arg: GUESS(low)
// 0x1a59d0 TES::GetLandMaterialType
// 0x1a46a0 TES::ResumeMasterFileLoads
// 0x1a4670 TES::CancelMasterFileLoads
// 0x1a2200 TES::Function1a2200
// 0x1b4660 TES::ScalarDeletingDestructor
// CI hash: 0x1b4660 ?ScalarDeletingDestructor@TES@@QEAAPEAV1@I@Z
// 0x1a2610 TES::GetWorldSpace
// GrassManager::RemoveCellGrass, TES::GetLoadedCell, TESDataHandler::CreateCellAt, TESObjectLAND::GetGeometry, BGSTerrainManager::hasLOD: CRASHLOGGER_PDB(59818@2026.10.24)
// TESWorldSpace::GetWorldTerrainManager: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// BSGeometry, BSShaderProperty, BSShaderProperty::SetFlags, BSShaderProperty::EShaderPropertyFlag8, TESObjectLAND::loadedData, BGSTerrainManager, ShadowSceneNode: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectLAND::HasVertices, TESWorldSpace::CellAtCoordinates: SYMBOLS(tesv-2013-map); identification at these addresses is inferred
// TESObjectLAND::Function2b2c60: GUESS(low)
// ShadowSceneNode::Function150f340, BGSTerrainManager::Function516750, iTempExteriorBufferSize, g_grassGridRadius, g_shadowSceneNode, g_havokUpdateLock, g_unk219e5f5, kBlendMask, kLandLodBlendFlag, g_grassManager: GUESS(low)
// 0x1a1830 TES::LockHavokUpdateMT
// CI hash: 0x1a1830 ?LockHavokUpdateMT@TES@@QEAAX_N@Z
// 0x1a1f10 TES::Function1a1f10
// CI hash: 0x1a1f10 ?Function1a1f10@TES@@QEAAXPEAVTESWorldSpace@@@Z
// 0x1a46c0 TES::AddGrassForGrid
// CI hash: 0x1a46c0 ?AddGrassForGrid@TES@@QEAAXXZ
// 0x1a47e0 TES::RemoveGrassForGrid
// CI hash: 0x1a47e0 ?RemoveGrassForGrid@TES@@QEAAXXZ
// 0x1a6070 TES::Function1a6070
// CI hash: 0x1a6070 ?Function1a6070@TES@@QEAAXXZ
// 0x1a7fb0 TES::Function1a7fb0
// CI hash: 0x1a7fb0 ?Function1a7fb0@TES@@QEAAXXZ
// 0x1a8150 TES::Function1a8150
// CI hash: 0x1a8150 ?Function1a8150@TES@@QEAAXXZ
// 0x1aa1a0 TES::InitDistantTextureBlending
// CI hash: 0x1aa1a0 ?InitDistantTextureBlending@TES@@QEAAXXZ
// 0x1aa240 TES::ActivateAllSubmergedReferencesIslands
// CI hash: 0x1aa240 ?ActivateAllSubmergedReferencesIslands@TES@@QEAAXXZ
// 0x1ab970 TES::UpdateLandLODBlendFlags
// CI hash: 0x1ab970 ?UpdateLandLODBlendFlags@TES@@QEAAXXZ
// TESWorldSpace, TESDataHandler: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESDataHandler::UnloadCell: CRASHLOGGER_PDB(59818@2026.10.24)
// Function30fa00, Function5267c0, dataHandler, a_flag1, a_flag2: GUESS(low)
// Function1b3290, Functioncdd6d0: GUESS(low)
// TESWorldSpace::GetSkyCell: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// g_uGridsToLoad, IsAttached: GUESS(low)
// iTempInteriorBufferSize: SYMBOLS(fo4-pdb)
// 0x1a18f0 TES::Function1a18f0
// CI hash: 0x1a18f0 ?Function1a18f0@TES@@QEAAX_N0@Z
// 0x1a1da0 TES::PurgeBufferedCells
// CI hash: 0x1a1da0 ?PurgeBufferedCells@TES@@QEAAXXZ
// 0x1a8080 TES::UpdateFadeNodesForAttachedCells
// CI hash: 0x1a8080 ?UpdateFadeNodesForAttachedCells@TES@@QEAAXXZ
// 0x1ab660 TES::PurgeInteriorBuffer
// CI hash: 0x1ab660 ?PurgeInteriorBuffer@TES@@QEAAI_N@Z
#include "TES.h"
#include "../bscore/MemoryLevelManager.h"
#include "../bscore/MemoryManager.h"
#include "../skyrim_shared/world/GridCellArray_226c40.h"
#include "../bscore/BSSpinLock.h"

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESWorldSpace
{
public:
    void Function30fa00();
    TESObjectCELL* GetSkyCell();
    TESObjectCELL* CellAtCoordinates(std::int32_t a_x, std::int32_t a_y);
    class BGSTerrainManager* GetWorldTerrainManager();
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* a_cell);
    TESObjectCELL* CreateCellAt(std::int32_t a_x, std::int32_t a_y, TESWorldSpace* a_worldSpace, bool a_create);
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BSShaderProperty
{
public:
    enum class EShaderPropertyFlag8
    {
    };

    void SetFlags(EShaderPropertyFlag8 a_flag, bool a_set);
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BSGeometry
{
public:
    std::uint8_t      unknown00[0x128];
    BSShaderProperty* shaderProperty;  // 128
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESObjectLAND
{
public:
    bool HasVertices() const { return loadedData != nullptr; }
    void Function2b2c60();
    BSGeometry* GetGeometry(std::uint32_t a_quad) const;

    std::uint8_t unknown00[0x40];
    void*        loadedData;  // 40
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BGSTerrainManager
{
public:
    void Function516750(TESObjectCELL* a_cell);

    std::uint8_t unknown00[0x36];
    bool         hasLOD;  // 36
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class GrassManager
{
public:
    void RemoveCellGrass(TESObjectCELL* a_cell);
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class ShadowSceneNode
{
public:
    void Function150f340(bool a_arg1, bool a_arg2);
};

void Function5267c0(void* a_arg);

// Both callees are known only by position.
void Function1b3290(TES** a_tes);
void Functioncdd6d0(MemoryManager& a_manager, void* a_ptr) noexcept;

extern TESDataHandler* dataHandler;
extern std::uint32_t   iTempInteriorBufferSize;
extern std::uint32_t   g_uGridsToLoad;
extern std::uint32_t   iTempExteriorBufferSize;
extern std::int32_t    g_grassGridRadius;
extern GrassManager*   g_grassManager;
extern ShadowSceneNode* g_shadowSceneNode;
extern BSSpinLock      g_havokUpdateLock;
extern bool            g_unk219e5f5;

// Return the worldspace containing the current exterior grid.
TESWorldSpace* TES::GetWorldSpace() const
{
    return worldSpace;
}

namespace {
constexpr unsigned kReleaseStorage = 1u;
constexpr std::size_t kTESAllocationSize = 704;
}
unsigned int TES::GetLandMaterialType(const NiPoint3& coord)
{
    TESLandTexture* texture = GetLandTexture(coord);
    return texture ? texture->GetHavokMaterialType() : 0;
}

void TES::ResumeMasterFileLoads() { BGSDynamicPersistenceManager::instance->Resume(); }
void TES::CancelMasterFileLoads() { loader->CancelAllCellLoads(); BGSDynamicPersistenceManager::instance->Pause(); }

bool TES::Function1a2200(const Function1a2200Arg* a_arg, bool a_flag) const
{
    if (!a_arg) {
        return false;
    }
    switch (a_arg->kind) {
    case 3:
    case 4:
    case 5:
        return !a_flag;
    case 6:
    case 7:
        return true;
    default:
        return false;
    }
}

// Run the complete destructor, then release the allocation when requested.
TES* TES::ScalarDeletingDestructor(unsigned a_flags)
{
    DestroyTES(this);
    if (a_flags & kReleaseStorage) {
        FreeTES(this, kTESAllocationSize);
    }
    return this;
}

// Detaches the loaded grid, unloads an interior cell that is not buffered and trims the buffer.
void TES::Function1a18f0(bool a_flag1, bool a_flag2)
{
    if (!a_flag1) {
        Function5267c0(nullptr);
    }
    if (!a_flag1 || interiorCell) {
        if (worldSpace) {
            worldSpace->Function30fa00();
        }
    }

    if ((!a_flag1 || interiorCell) && dataHandler) {
        gridCells->DetachAll();
    }

    Function1ab800(a_flag1, false);

    if (interiorCell && !a_flag1) {
        bool buffered = false;
        for (std::uint32_t i = 0; i < iTempInteriorBufferSize; ++i) {
            if (interiorBuffer[i] == interiorCell) {
                buffered = true;
                break;
            }
        }
        if (!buffered) {
            dataHandler->UnloadCell(interiorCell);
        }
    }

    PurgeInteriorBuffer(a_flag1);
    unk134 = 1;

    if (!a_flag1 && !a_flag2) {
        interiorCell = nullptr;
    }
}

// Runs the buffered-cell purge with the memory systems prepared, then hands freed memory back.
void TES::PurgeBufferedCells()
{
    {
        TES* self = this;
        MemoryLevelManager& manager = MemoryLevelManager::Instance();
        MemoryLevelManager::MEM_FREE_DATA data;
        manager.BeginMemoryFree(data, false, true);
        Function1b3290(&self);
        manager.Function6649c0();
        manager.EndMemoryFree(data);
    }
    Functioncdd6d0(MemoryManager::Instance(), nullptr);
}

static inline bool IsAttached(const TESObjectCELL* a_cell)
{
    return a_cell->cellState == TESObjectCELL::CellState::kAttached;
}

// Refreshes every attached cell: the interior, the grid and the sky cell.
void TES::UpdateFadeNodesForAttachedCells()
{
    if (!dataHandler) {
        return;
    }

    if (interiorCell && IsAttached(interiorCell)) {
        interiorCell->Function2bfb10();
    }

    for (std::uint32_t x = 0; x < g_uGridsToLoad; ++x) {
        for (std::uint32_t y = 0; y < g_uGridsToLoad; ++y) {
            TESObjectCELL* cell = *gridCells->GetCellSlot(x, y);
            if (cell && IsAttached(cell)) {
                cell->Function2bfb10();
            }
        }
    }

    if (worldSpace) {
        TESObjectCELL* skyCell = worldSpace->GetSkyCell();
        if (skyCell && IsAttached(skyCell)) {
            skyCell->Function2bfb10();
        }
    }
}

// Unloads the buffered interior cells that nothing holds and returns how many went.
// noinline: own body at 0x1ab660; the image calls it from 0x1a18f0
__declspec(noinline) std::uint32_t TES::PurgeInteriorBuffer(bool a_checkAttached)
{
    std::uint32_t purged = 0;
    for (std::uint32_t i = 0; i < iTempInteriorBufferSize; ++i) {
        TESObjectCELL* cell = interiorBuffer[i];
        if (cell) {
            if ((!a_checkAttached || !interiorCell || cell != interiorCell) && !cell->IsReferenceListLocked()) {
                dataHandler->UnloadCell(interiorBuffer[i]);
                interiorBuffer[i] = nullptr;
                ++purged;
            }
        }
    }
    return purged;
}

// Takes or releases the havok update lock.
void TES::LockHavokUpdateMT(bool a_lock)
{
    if (a_lock) {
        g_havokUpdateLock.Lock(0);
    } else {
        g_havokUpdateLock.Unlock();
    }
}

// Unloads every buffered exterior cell of one worldspace and closes the gaps in the buffer.
void TES::Function1a1f10(TESWorldSpace* a_worldSpace)
{
    for (std::uint32_t i = 0; i < iTempExteriorBufferSize; ++i) {
        TESObjectCELL* cell = exteriorBuffer[i];
        if (!cell) {
            continue;
        }

        TESWorldSpace* cellWorld = (cell->cellFlags & 1) ? nullptr : cell->worldSpace;
        if (cellWorld != a_worldSpace) {
            continue;
        }

        for (std::uint32_t j = 0; j < iTempExteriorBufferSize; ++j) {
            if (cell == exteriorBuffer[j]) {
                gridCells->Function227aa0(cell);
                dataHandler->UnloadCell(cell);
                exteriorBuffer[j] = nullptr;
                for (std::uint32_t k = j; k < iTempExteriorBufferSize - 1; ++k) {
                    exteriorBuffer[k] = exteriorBuffer[k + 1];
                }
                exteriorBuffer[iTempExteriorBufferSize - 1] = nullptr;
                break;
            }
        }
        --i;
    }
}

// Inline helper of AddGrassForGrid and RemoveGrassForGrid: returns the loaded cell at the grid
// coordinates, or asks the data handler for it. It is compared only as inlined into those two;
// this unit does not claim an out-of-line copy.
inline TESObjectCELL* TES::GetLoadedCell(std::int32_t a_x, std::int32_t a_y)
{
    std::uint32_t grids = g_uGridsToLoad;
    std::int32_t half = static_cast<std::int32_t>(grids >> 1);
    TESObjectCELL* cell = nullptr;
    std::int32_t gridX = half - currentGridX + a_x;
    std::int32_t gridY = half - currentGridY + a_y;

    if (gridX < static_cast<std::int32_t>(grids) && gridY < static_cast<std::int32_t>(grids) && gridX >= 0 && gridY >= 0) {
        cell = *gridCells->GetCellSlot(static_cast<std::uint32_t>(gridX), static_cast<std::uint32_t>(gridY));
    }

    if (!cell && worldSpace) {
        cell = dataHandler->CreateCellAt(
            static_cast<std::int16_t>(a_x),
            static_cast<std::int16_t>(a_y),
            worldSpace,
            false);
    }

    return cell;
}

void TES::AddGrassForGrid()
{
    const std::int32_t radius = g_grassGridRadius;
    for (std::int32_t y = currentGridY - radius; y <= currentGridY + radius; ++y) {
        for (std::int32_t x = currentGridX - radius; x <= currentGridX + radius; ++x) {
            TESObjectCELL* cell = GetLoadedCell(x, y);
            if (cell) {
                cell->QueueAddCellGrassTask();
            }
        }
    }
}

void TES::RemoveGrassForGrid()
{
    const std::int32_t radius = g_grassGridRadius;
    for (std::int32_t y = currentGridY - radius; y <= currentGridY + radius; ++y) {
        for (std::int32_t x = currentGridX - radius; x <= currentGridX + radius; ++x) {
            TESObjectCELL* cell = GetLoadedCell(x, y);
            if (cell) {
                g_grassManager->RemoveCellGrass(cell);
            }
        }
    }
}

void TES::Function1a6070()
{
    for (std::uint32_t x = 0; x < g_uGridsToLoad; ++x) {
        for (std::uint32_t y = 0; y < g_uGridsToLoad; ++y) {
            TESObjectCELL* cell = *gridCells->GetCellSlot(x, y);
            if (cell && IsAttached(cell)) {
                cell->Function2c18e0(true);
            }
        }
    }

    if (worldSpace) {
        TESObjectCELL* skyCell = worldSpace->GetSkyCell();
        if (skyCell && IsAttached(skyCell)) {
            skyCell->Function2c18e0(true);
        }
    }

    g_shadowSceneNode->Function150f340(true, true);
}

void TES::Function1a7fb0()
{
    if (!dataHandler) {
        return;
    }

    if (interiorCell && IsAttached(interiorCell)) {
        interiorCell->Function2bf910(0);
    }

    for (std::uint32_t x = 0; x < g_uGridsToLoad; ++x) {
        for (std::uint32_t y = 0; y < g_uGridsToLoad; ++y) {
            TESObjectCELL* cell = *gridCells->GetCellSlot(x, y);
            if (cell && IsAttached(cell)) {
                cell->Function2bf910(0);
            }
        }
    }

    if (worldSpace) {
        TESObjectCELL* skyCell = worldSpace->GetSkyCell();
        if (skyCell && IsAttached(skyCell)) {
            skyCell->Function2bf910(0);
        }
    }
}

void TES::Function1a8150()
{
    if (!dataHandler || !worldSpace) {
        return;
    }

    BGSTerrainManager* terrainManager = worldSpace->GetWorldTerrainManager();
    if (!terrainManager) {
        return;
    }

    for (std::uint32_t x = 0; x < g_uGridsToLoad; ++x) {
        for (std::uint32_t y = 0; y < g_uGridsToLoad; ++y) {
            TESObjectCELL* cell = *gridCells->GetCellSlot(x, y);
            if (cell && IsAttached(cell)) {
                terrainManager->Function516750(cell);
            }
        }
    }
}

void TES::InitDistantTextureBlending()
{
    for (std::uint32_t x = 0; x < g_uGridsToLoad; ++x) {
        for (std::uint32_t y = 0; y < g_uGridsToLoad; ++y) {
            TESObjectCELL* cell = *gridCells->GetCellSlot(x, y);
            if (cell) {
                TESObjectLAND* land = cell->Function2bcbf0();
                if (land && land->HasVertices()) {
                    cell->Function2bcbf0()->Function2b2c60();
                }
            }
        }
    }
}

void TES::ActivateAllSubmergedReferencesIslands()
{
    if (interiorCell) {
        interiorCell->Function2cb270();
        return;
    }

    for (std::uint32_t x = 0; x < g_uGridsToLoad; ++x) {
        for (std::uint32_t y = 0; y < g_uGridsToLoad; ++y) {
            TESObjectCELL* cell = *gridCells->GetCellSlot(x, y);
            if (cell) {
                cell->Function2cb270();
            }
        }
    }
}

namespace {
constexpr bool kBlendMask[5][5] = {
    { false, false, false, false, false },
    { false, false, true, false, false },
    { false, true, true, true, false },
    { false, false, true, false, false },
    { false, false, false, false, false }
};
constexpr std::uint32_t kLandLodBlendFlag = 0x2E;
}

// Sets one flag on the land geometry of each cell of the five by five grid.
void TES::UpdateLandLODBlendFlags()
{
    if (!worldSpace || !worldSpace->GetWorldTerrainManager()->hasLOD || g_uGridsToLoad != 5) {
        return;
    }

    for (std::uint32_t x = 0; x < gridCells->length; ++x) {
        for (std::uint32_t y = 0; y < gridCells->length; ++y) {
            bool disableBlend = false;
            if (g_unk219e5f5) {
                if (x == 2 && y == 2) {
                    disableBlend = true;
                }
            } else {
                disableBlend = kBlendMask[x][y];
            }

            TESObjectCELL** cellSlot = gridCells->GetCellSlot(x, y);
            if (cellSlot && *cellSlot) {
                for (std::int32_t i = 0; i < 4; ++i) {
                    BSGeometry* geom = (*cellSlot)->Function2bcbf0()->GetGeometry(i);
                    if (geom) {
                        geom->shaderProperty->SetFlags(
                            static_cast<BSShaderProperty::EShaderPropertyFlag8>(kLandLodBlendFlag),
                            disableBlend == false);
                    }
                }
            }
        }
    }
}
