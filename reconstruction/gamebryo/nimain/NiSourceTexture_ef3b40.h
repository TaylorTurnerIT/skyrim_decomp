// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiSourceTexture, NiTexture, FormatPrefs, BSFixedString, formatPrefs, pixelLayout, alphaFormat, mipMapped, name, data, flags: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// CreateSourceTexture, MemoryManager::Allocate, MemoryManager::EnsureInit, BSFixedString::Copy: CRASHLOGGER_PDB(59818@2026.10.24)
// MemoryManager, g_memoryManager, g_memoryManagerGuard, g_defaultFormatPrefs, kExternalFlag, unknown08, unknown1C, unknown28, unknown51: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

class MemoryManager
{
public:
    void  EnsureInit(std::int32_t* a_guard);
    void* Allocate(std::uint32_t a_size, std::int32_t a_alignment, bool a_alignmentRequired);
};

extern MemoryManager g_memoryManager;
extern std::int32_t  g_memoryManagerGuard;

struct FormatPrefs
{
    std::uint32_t pixelLayout;  // 00
    std::uint32_t alphaFormat;  // 04
    std::uint32_t mipMapped;    // 08
};
static_assert(sizeof(FormatPrefs) == 0x0C, "FormatPrefs size");

extern FormatPrefs g_defaultFormatPrefs;

class BSFixedString
{
public:
    BSFixedString& Copy(const BSFixedString& a_rhs);

    const char* data;  // 00
};

class NiSourceTexture
{
public:
    static constexpr std::uint8_t kExternalFlag = 0x08;

    static void* operator new(std::size_t a_size)
    {
        if (g_memoryManagerGuard != 2) {
            g_memoryManager.EnsureInit(&g_memoryManagerGuard);
        }
        return g_memoryManager.Allocate(static_cast<std::uint32_t>(a_size), 0, false);
    }

    NiSourceTexture();
    virtual ~NiSourceTexture();

    std::uint8_t  unknown08[0x08];  // 08
    FormatPrefs   formatPrefs;      // 10
    std::uint32_t unknown1C;        // 1C
    BSFixedString name;             // 20
    std::uint8_t  unknown28[0x28];  // 28
    std::uint8_t  flags;            // 50
    std::uint8_t  unknown51[0x07];  // 51
};
static_assert(offsetof(NiSourceTexture, formatPrefs) == 0x10, "formatPrefs offset");
static_assert(offsetof(NiSourceTexture, name) == 0x20, "name offset");
static_assert(offsetof(NiSourceTexture, flags) == 0x50, "flags offset");
static_assert(sizeof(NiSourceTexture) == 0x58, "NiSourceTexture size");

NiSourceTexture* CreateSourceTexture(const BSFixedString& a_name);  // compared: 0xef3b40
