// Source exposure: mixed (community headers, symbol tables, sibling source, and the pinned image listing).
// Code origin: adapted. The NiRefObject destructor and DeleteThis bodies are adapted from CommonLibSSE-NG, and TestBit from the cited sibling source; the layouts and member names with a community label below follow it; every other body in this header was written from the functions' observed behaviour, and the other names carry the label lines below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: NiRefObject::{~NiRefObject, DeleteThis} (src/RE/N/NiRefObject.cpp); TestBit (momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422); LookupExtensionType (declared here, body in Archive_eb4ba0.cpp)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (similar body: TestBit)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bssystem/archive.cpp:1136 (similar body: LookupExtensionType)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:1295 (similar body: LookupExtensionType)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/gamebryo2.2/corelibs/nimain/nirefobject.cpp:7 (resemblance: NiRefObject::DeleteThis; the body here is adapted from CommonLibSSE-NG)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/gamebryo2.2/corelibs/nicollision/niunionbv.cpp:33 (resemblance: NiRefObject::DeleteThis; the body here is adapted from CommonLibSSE-NG)
// Sibling pins: permitted by AGENTS.md ('Keep private inputs private'): momusdigital/fnv_decomp@2b07cb3e and momusdigital/f3_decomp@f5bac1b5, both CC0-1.0.
// Written from observed behaviour: BSHash::{Value, Compare}, Archive::IsFileEntryValid, BSTArray::{empty, begin, end}
// Archive, Archive::~Archive, BSArchive, BSArchiveHeader, BSFile, NiFile, NiBinaryStream, NiRefObject, NiPointer, BSTArray, BSTArrayBase, BSTArrayHeapAllocator, directories, archiveType, isGood, NiRefObject::~NiRefObject, NiRefObject::DeleteThis: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// tag, version, headerSize, flags, directoryNamesLength, fileNamesLength, BSArchiveHeader::files: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiBinaryStream::good, NiBinaryStream::seek, NiBinaryStream::tell, NiBinaryStream::get_info, NiBinaryStream::set_endian_swap, ReadFn, WriteFn, _absoluteCurrentPos, _readFn, _writeFn: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiFile::good, NiFile::seek, NiFile::get_info, NiFile::set_endian_swap, NiFile::size, bufferAllocSize, bufferReadSize, pos, buffer, file, mode: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSFile::seek, BSFile::set_endian_swap, BSFile::size, Unk_08, Unk_09, Unk_0A, Unk_0B, Unk_0C, Unk_0D, Unk_0E, Unk_0F, Unk_10, Unk_11, Unk_12: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// useAuxBuffer, auxBuffer, auxTrueFilePos, auxBufferMinIndex, auxBufferMaxIndex, fileName, result, ioSize, trueFilePos, fileSize, virtualAlloc, unk179, unk17A: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// data, capacity, empty, begin, end, BSTArrayBase::size, unk1C0, unk1C8, unk210, unk218, unk220, unk228: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSHash, BSDirectoryEntry, BSFileEntry, ArchiveManager, FileFinder: SYMBOLS(tesv-2013-map)
// LookupExtensionType: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// LookupExtensionType, TestBit: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// Archive::FindFile(BSHash&, BSHash&, std::uint64_t&, std::uint64_t&, const char*): CRASHLOGGER_PDB(59818@2026.10.24)
// first, last, secondToLast, length, crc, packed, nameHash, dirHash, Value, Compare, WildCardCompare: GUESS(low)
// BSDirectoryEntry::count, BSDirectoryEntry::files, BSFileEntry::size, BSFileEntry::offset, ext, type: GUESS(low)
// FileFinder::Functioneb3a20, Archive::FindFile(std::uint64_t, const BSHash&, std::uint64_t*, const char*, bool): GUESS(low)
// debugInfo, lockCount, recursionCount, owningThread, lockSemaphore, spinCount: GUESS(low)
// ArchiveExtension, GetArchiveTypeFromPath, WildCardMatch: GUESS(low)
// IsFileEntryValid, BSCriticalSectionStorage, lastDirIndex, lastFileIndex, lock, statusFlags, directoryCount: GUESS(low)
// ArchiveManager::GetArchive, ArchiveManager::RemoveArchive, ArchiveManager::RemoveArchive(Archive*), ArchiveManager::FindArchiveWithFile, ArchiveManager::HasArchiveFile: GUESS(low)
// ArchiveManager::UnkEB73B0, Archive::FindDirectory, Archive::UnkEB7F30, Archive::UnkEB8A00, Archive::UnkEB8AA0, Archive::UnkEB8B10, Archive::UnkEB8BD0, Archive::UnkEB91E0, Archive::UnkEB92D0, Archive::UnkEB93B0, Archive::GetFileName: GUESS(low)
// gArchiveExtensions, gFileFinder, gArchiveArray, gUnkArchiveFlag6B0, gRetainDirectories, gRetainDirectoryNames, gRetainFileNames, unk17C: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

#include "gamebryo/nimain/NiPointer.h"

class Archive;

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a_lhs, const char* a_rhs);
extern "C" __declspec(dllimport) int __cdecl _splitpath_s(const char* a_path, char* a_drive, std::size_t a_driveCount, char* a_dir, std::size_t a_dirCount, char* a_fname, std::size_t a_fnameCount, char* a_ext, std::size_t a_extCount);

struct BSCriticalSectionStorage
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    std::uintptr_t spinCount;
};

inline NiRefObject::~NiRefObject()
{
    // atomic decrement of the live reference-counted object total
    _InterlockedDecrement(&ms_totalObjects);
}

inline void NiRefObject::DeleteThis()
{
    delete this;
}

class NiBinaryStream
{
public:
    using ReadFn = std::uint32_t(NiBinaryStream*, void*, std::uint32_t, std::uint32_t*, std::uint32_t);
    using WriteFn = std::uint32_t(NiBinaryStream*, const void*, std::uint32_t, std::uint32_t*, std::uint32_t);

    virtual ~NiBinaryStream();                                    // 00
    virtual bool good() const = 0;                                // 01
    virtual void seek(std::int32_t a_numBytes) = 0;               // 02
    virtual std::uint32_t tell() const;                           // 03
    virtual void get_info(void* a_buf);                           // 04
    virtual void set_endian_swap(bool a_doSwap) = 0;              // 05

    std::uint32_t _absoluteCurrentPos;  // 08
    ReadFn* _readFn;                    // 10
    WriteFn* _writeFn;                  // 18
};
static_assert(sizeof(NiBinaryStream) == 0x20, "NiBinaryStream size");

class NiFile : public NiBinaryStream
{
public:
    ~NiFile() override;
    bool good() const override;
    void seek(std::int32_t a_numBytes) override;
    void get_info(void* a_buf) override;
    void set_endian_swap(bool a_doSwap) override;

    virtual void seek(std::int32_t a_offset, std::int32_t a_from);  // 06
    virtual std::uint32_t size() const;                              // 07

    std::uint32_t bufferAllocSize;  // 20
    std::uint32_t bufferReadSize;   // 24
    std::uint32_t pos;              // 28
    char* buffer;                   // 30
    void* file;                     // 38
    std::uint32_t mode;             // 40
    bool isGood;                    // 44
};
static_assert(sizeof(NiFile) == 0x48, "NiFile size");

class BSFile : public NiFile
{
public:
    ~BSFile() override;
    void seek(std::int32_t a_numBytes) override;
    void set_endian_swap(bool a_doSwap) override;
    void seek(std::int32_t a_offset, std::int32_t a_from) override;
    std::uint32_t size() const override;

    virtual bool Unk_08(std::int32_t a_unk1, std::int32_t a_unk2);  // 08
    virtual void Unk_09();  // 09
    virtual void Unk_0A();  // 0A
    virtual void Unk_0B();  // 0B
    virtual void Unk_0C();  // 0C
    virtual std::int32_t Unk_0D(char* a_buf, std::uint32_t a_maxLen, std::uint32_t a_delim);  // 0D
    virtual void Unk_0E();  // 0E
    virtual void Unk_0F();  // 0F
    virtual void Unk_10();  // 10
    virtual void Unk_11();  // 11
    virtual void Unk_12();  // 12

    bool useAuxBuffer;               // 048
    char* auxBuffer;                 // 050
    std::int32_t auxTrueFilePos;     // 058
    std::uint32_t auxBufferMinIndex; // 05C
    std::uint32_t auxBufferMaxIndex; // 060
    char fileName[260];              // 064
    std::uint32_t result;            // 168
    std::uint32_t ioSize;            // 16C
    std::uint32_t trueFilePos;       // 170
    std::uint32_t fileSize;          // 174
    bool virtualAlloc;               // 178
    std::uint8_t unk179;             // 179
    std::uint16_t unk17A;            // 17A
    std::uint32_t unk17C;            // 17C
};
static_assert(sizeof(BSFile) == 0x180, "BSFile size");

struct BSHash
{
    BSHash() = default;
    BSHash(const char* a_path, std::int32_t a_process);

    std::uint64_t Value() const
    {
        return packed;
    }

    std::int32_t Compare(const BSHash& a_rhs) const
    {
        if (Value() < a_rhs.Value()) {
            return -1;
        }
        if (Value() > a_rhs.Value()) {
            return 1;
        }
        return 0;
    }

    std::int32_t WildCardCompare(const BSHash* a_rhs) const;

    union
    {
        struct
        {
            std::uint8_t last;          // 00
            std::uint8_t secondToLast;  // 01
            std::uint8_t length;        // 02
            std::uint8_t first;         // 03
            std::uint32_t crc;          // 04
        };
        std::uint64_t packed;  // 00
    };
};
static_assert(sizeof(BSHash) == 0x8, "BSHash size");

struct BSFileEntry
{
    BSHash nameHash;        // 00
    std::uint32_t size;     // 08
    std::uint32_t offset;   // 0C
};
static_assert(sizeof(BSFileEntry) == 0x10, "BSFileEntry size");

struct BSDirectoryEntry
{
    BSHash dirHash;         // 00
    std::uint32_t count;    // 08
    BSFileEntry* files;     // 10
};
static_assert(sizeof(BSDirectoryEntry) == 0x18, "BSDirectoryEntry size");

class BSArchiveHeader
{
public:
    std::uint32_t tag;                   // 00
    std::uint32_t version;               // 04
    std::uint32_t headerSize;            // 08
    std::uint32_t flags;                 // 0C
    std::uint32_t directoryCount;        // 10
    std::uint32_t files;                 // 14
    std::uint32_t directoryNamesLength;  // 18
    std::uint32_t fileNamesLength;       // 1C
    std::uint16_t archiveType;           // 20
};
static_assert(sizeof(BSArchiveHeader) == 0x24, "BSArchiveHeader size");

class BSArchive : public BSArchiveHeader
{
public:
    BSDirectoryEntry* directories;       // 28
};
static_assert(sizeof(BSArchive) == 0x30, "BSArchive size");

// Whether bit a_bit of a flag word is set.
inline bool TestBit(std::uint32_t a_flags, std::uint32_t a_bit)
{
    return ((a_flags >> a_bit) & 1) != 0;
}

class Archive : public BSArchive, public BSFile, public NiRefObject
{
public:
    ~Archive() override;

    bool FindFile(BSHash& a_dirHash, BSHash& a_fileHash, std::uint64_t& a_dirIndex, std::uint64_t& a_fileIndex, const char* a_fileName);
    bool FindDirectory(const BSHash& a_dirHash, std::uint64_t* a_outDirIndex, const char* a_path);
    bool FindFile(std::uint64_t a_dirIndex, const BSHash& a_fileHash, std::uint64_t* a_outFileIndex, const char* a_path, bool a_flag);
    bool UnkEB91E0(BSFileEntry* a_file, const char* a_fileName);

    // Whether a file entry is in use and agrees with the archive's compression flag.
    bool IsFileEntryValid(BSFileEntry* a_file, bool a_ignore) const
    {
        if (!a_ignore) {
            bool compressed = TestBit(a_file->offset, 31);
            if (compressed != TestBit(statusFlags, 3)) {
                return false;
            }
        }
        if ((a_file->offset & 0x7FFFFFFFu) == 0) {
            return false;
        }
        return true;
    }
    BSFileEntry* UnkEB8A00(const BSHash& a_dirHash, const BSHash& a_fileHash, const char* a_path);
    bool UnkEB8AA0(std::uint64_t a_dirIndex, const BSHash& a_fileHash, const char* a_fileName);
    bool UnkEB8B10(const BSHash& a_dirHash, const BSHash& a_fileHash, const char* a_fileName);
    const char* GetFileName(std::uint64_t a_dirIndex, std::uint64_t a_fileIndex);
    const char* UnkEB8BD0(std::uint64_t a_dirIndex);
    const char* UnkEB7F30(const BSHash& a_dirHash, const BSHash& a_fileHash, const char* a_path);
    void UnkEB92D0();
    void UnkEB93B0(bool a_retain);

    std::uint64_t unk1C0;                // 1C0
    std::uint64_t unk1C8;                // 1C8
    std::uint64_t lastDirIndex;          // 1D0
    std::uint64_t lastFileIndex;         // 1D8
    BSCriticalSectionStorage lock;       // 1E0
    std::uint8_t statusFlags;            // 208
    char* unk210;                        // 210
    std::uint64_t* unk218;               // 218
    char* unk220;                        // 220
    std::uint64_t** unk228;              // 228
};
static_assert(sizeof(Archive) == 0x230, "Archive size");
static_assert(offsetof(Archive, flags) == 0x19C, "Archive::flags offset");
static_assert(offsetof(Archive, _refCount) == 0x188, "Archive::_refCount offset");
static_assert(offsetof(Archive, statusFlags) == 0x208, "Archive::statusFlags offset");

class BSTArrayHeapAllocator
{
public:
    void* data;              // 00
    std::uint32_t capacity;  // 08
};

class BSTArrayBase
{
public:
    std::uint32_t size;  // 00
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T* begin() { return static_cast<T*>(data); }
    T* end() { return static_cast<T*>(data) + size; }
};
static_assert(sizeof(BSTArray<NiPointer<Archive>>) == 0x18, "BSTArray size");

class FileFinder
{
public:
    std::int32_t Functioneb3a20(const char* a_fileName, char* a_outPath, std::uint32_t a_archiveType, std::uint32_t a_flags);
};

struct ArchiveExtension
{
    char ext[4];         // 00
    std::uint32_t type;  // 04
};
static_assert(sizeof(ArchiveExtension) == 0x8, "ArchiveExtension size");

class ArchiveManager
{
public:
    static Archive* GetArchive(const char* a_archiveName);
    static bool RemoveArchive(Archive* a_archive);
    static bool RemoveArchive(const char* a_archiveName);
    static Archive* FindArchiveWithFile(const char* a_path, std::uint32_t a_archiveType);
    static bool HasArchiveFile(const char* a_path, std::uint32_t a_archiveType);
    static bool WildCardMatch(const char* a_searchName, const BSHash* a_hash);
    static void UnkEB73B0();
};

std::uint32_t GetArchiveTypeFromPath(const char* a_path);
std::uint32_t LookupExtensionType(const char* a_ext);

extern ArchiveExtension gArchiveExtensions[29];

extern FileFinder* gFileFinder;
extern BSTArray<NiPointer<Archive>>* gArchiveArray;
extern bool gUnkArchiveFlag6B0;
extern std::int32_t gRetainDirectories;
extern std::int32_t gRetainDirectoryNames;
extern std::int32_t gRetainFileNames;
