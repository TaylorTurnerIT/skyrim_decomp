// Source exposure: mixed (community headers, symbol tables, sibling source, and the pinned image listing).
// Code origin: adapted. LookupExtensionType is adapted from the cited sibling source; the other bodies were written from the functions' observed behaviour, with names from the label lines in the header.
// Sibling pins: permitted by AGENTS.md, 'Keep private inputs private'.
// Adapted bodies: LookupExtensionType (momusdigital/fnv_decomp@2b07cb3e src/bssystem/archive.cpp:1136; momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:1295)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bssystem/archive.cpp:1136 (similar body: LookupExtensionType)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:1295 (similar body: LookupExtensionType)
// LookupExtensionType: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// LookupExtensionType: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0xeb4d80 ArchiveManager::GetArchive
// CI hash: 0xeb4d80 ?GetArchive@ArchiveManager@@SAPEAVArchive@@PEBD@Z
// 0xeb50b0 ArchiveManager::RemoveArchive
// CI hash: 0xeb50b0 ?RemoveArchive@ArchiveManager@@SA_NPEBD@Z
// 0xeb5810 ArchiveManager::HasArchiveFile
// CI hash: 0xeb5810 ?HasArchiveFile@ArchiveManager@@SA_NPEBDI@Z
// 0xeb71f0 ArchiveManager::WildCardMatch
// CI hash: 0xeb71f0 ?WildCardMatch@ArchiveManager@@SA_NPEBDPEBUBSHash@@@Z
// 0xeb7230 GetArchiveTypeFromPath
// CI hash: 0xeb7230 ?GetArchiveTypeFromPath@@YAIPEBD@Z
// 0xeb72f0 LookupExtensionType
// CI hash: 0xeb72f0 ?LookupExtensionType@@YAIPEBD@Z
// 0xeb73b0 ArchiveManager::UnkEB73B0
// CI hash: 0xeb73b0 ?UnkEB73B0@ArchiveManager@@SAXXZ
// 0xeb7f30 Archive::UnkEB7F30
// CI hash: 0xeb7f30 ?UnkEB7F30@Archive@@QEAAPEBDAEBUBSHash@@0PEBD@Z
// 0xeb8300 Archive::FindFile
// CI hash: 0xeb8300 ?FindFile@Archive@@QEAA_NAEAUBSHash@@0AEA_K1PEBD@Z
// 0xeb8380 Archive::FindDirectory
// CI hash: 0xeb8380 ?FindDirectory@Archive@@QEAA_NAEBUBSHash@@PEA_KPEBD@Z
// 0xeb8500 Archive::FindFile
// CI hash: 0xeb8500 ?FindFile@Archive@@QEAA_N_KAEBUBSHash@@PEA_KPEBD_N@Z
// 0xeb8a00 Archive::UnkEB8A00
// CI hash: 0xeb8a00 ?UnkEB8A00@Archive@@QEAAPEAUBSFileEntry@@AEBUBSHash@@0PEBD@Z
// 0xeb8aa0 Archive::UnkEB8AA0
// CI hash: 0xeb8aa0 ?UnkEB8AA0@Archive@@QEAA_N_KAEBUBSHash@@PEBD@Z
// 0xeb8b10 Archive::UnkEB8B10
// CI hash: 0xeb8b10 ?UnkEB8B10@Archive@@QEAA_NAEBUBSHash@@0PEBD@Z
#include "Archive_eb4ba0.h"

// Returns the first listed archive whose file name equals a_archiveName, ignoring case, or null.
Archive* ArchiveManager::GetArchive(const char* a_archiveName)
{
    Archive* found = nullptr;
    if (gArchiveArray && !gArchiveArray->empty()) {
        auto end = gArchiveArray->end();
        for (auto it = gArchiveArray->begin(); it != end && !found; ++it) {
            if (*it && _stricmp((*it)->fileName, a_archiveName) == 0) {
                found = it->get();
            }
        }
    }
    return found;
}

// Resolves a name to a path through the file finder, then removes the listed archive with that path.
bool ArchiveManager::RemoveArchive(const char* a_archiveName)
{
    if (!gArchiveArray) {
        return false;
    }

    char foundPath[260];
    strcpy_s(foundPath, 260, a_archiveName);
    if (!gFileFinder || !gFileFinder->Functioneb3a20(a_archiveName, foundPath, 1, 0xFFFFFFFFu)) {
        return false;
    }

    return RemoveArchive(GetArchive(foundPath));
}

// Whether FindArchiveWithFile finds an archive for the path and type.
bool ArchiveManager::HasArchiveFile(const char* a_path, std::uint32_t a_archiveType)
{
    return FindArchiveWithFile(a_path, a_archiveType) != nullptr;
}

// Whether the hash of a search name matches a hash under the wildcard comparison.
bool ArchiveManager::WildCardMatch(const char* a_searchName, const BSHash* a_hash)
{
    BSHash searchHash(a_searchName, 0);
    return a_hash->WildCardCompare(&searchHash) == 0;
}

// Binary search of the extension table, after an optional leading dot. Returns the type, or 0x100 when not listed.
std::uint32_t LookupExtensionType(const char* a_ext)
{
    std::uint32_t low = 0;
    std::uint32_t high = 29;
    std::uint32_t mid = 0;
    std::uint32_t step = 1;
    std::int32_t cmp = 0;
    if (*a_ext == '.') {
        ++a_ext;
    } else if (a_ext[1] == '.') {
        a_ext += 2;
    }
    while (step != 0) {
        step = (high - low) >> 1;
        mid = low + step;
        cmp = _stricmp(a_ext, gArchiveExtensions[mid].ext);
        if (cmp > 0) {
            low = mid;
        } else if (cmp < 0) {
            high = mid;
        } else {
            break;
        }
    }
    if (cmp == 0) {
        return gArchiveExtensions[mid].type;
    }
    return 0x100;
}

// For each listed archive, calls UnkEB92D0 and UnkEB93B0 as the retain settings and the archive's flags direct.
void ArchiveManager::UnkEB73B0()
{
    if (gArchiveArray && !gArchiveArray->empty()) {
        auto end = gArchiveArray->end();
        for (auto it = gArchiveArray->begin(); it != end; ++it) {
            bool keepDirectories = gRetainDirectories == 1 ? TestBit((*it)->flags, 3) : gRetainDirectories != 0;
            if (!keepDirectories) {
                (*it)->UnkEB92D0();
            }
            bool keepNames = gRetainDirectoryNames == 1 ? TestBit((*it)->flags, 4) : gRetainDirectoryNames != 0;
            if (!keepNames) {
                bool keepFiles = gRetainFileNames == 1 ? TestBit((*it)->flags, 5) : gRetainFileNames != 0;
                (*it)->UnkEB93B0(keepFiles);
            }
        }
    }
}

// Finds a directory and then a file in it.
bool Archive::FindFile(BSHash& a_dirHash, BSHash& a_fileHash, std::uint64_t& a_dirIndex, std::uint64_t& a_fileIndex, const char* a_fileName)
{
    return FindDirectory(a_dirHash, &a_dirIndex, a_fileName) &&
           FindFile(a_dirIndex, a_fileHash, &a_fileIndex, a_fileName, false);
}

// Finds a directory by hash, checking the last hit first.
bool Archive::FindDirectory(const BSHash& a_dirHash, std::uint64_t* a_outDirIndex, const char* a_path)
{
    if (TestBit(statusFlags, 0)) {
        return false;
    }
    bool found = false;
    std::uint64_t cachedDir = lastDirIndex;
    if (cachedDir < directoryCount &&
        a_dirHash.Compare(directories[cachedDir].dirHash) == 0) {
        *a_outDirIndex = cachedDir;
        found = true;
    }
    if (!found) {
        lastFileIndex = static_cast<std::uint64_t>(-1);
        if (directoryCount != 0) {
            std::uint32_t low = 0;
            std::uint32_t high = directoryCount;
            std::uint32_t step = 1;
            while (step != 0) {
                step = (high - low) >> 1;
                std::uint32_t mid = low + step;
                std::int32_t cmp = a_dirHash.Compare(directories[mid].dirHash);
                if (cmp < 0) {
                    high = mid;
                } else if (cmp > 0) {
                    low = mid;
                } else {
                    found = true;
                    *a_outDirIndex = mid;
                    lastDirIndex = mid;
                    if (a_path && gUnkArchiveFlag6B0 && TestBit(flags, 0)) {
                        char dir[260];
                        _splitpath_s(a_path, nullptr, 0, dir, sizeof(dir), nullptr, 0, nullptr, 0);
                        const char* dirName = UnkEB8BD0(mid);
                        if (_stricmp(dirName, dir) != 0) {
                            found = false;
                        }
                    }
                    break;
                }
            }
        }
    }
    return found;
}

// Finds a file by hash in one directory, checking the last hit first.
bool Archive::FindFile(std::uint64_t a_dirIndex, const BSHash& a_fileHash, std::uint64_t* a_outFileIndex, const char* a_path, bool a_flag)
{
    if (TestBit(statusFlags, 0)) {
        return false;
    }
    BSDirectoryEntry& dir = directories[a_dirIndex];
    std::uint64_t cachedFile = lastFileIndex;
    bool found = false;
    if (cachedFile < dir.count) {
        BSFileEntry* entry = &dir.files[cachedFile];
        if (IsFileEntryValid(entry, a_flag) && a_fileHash.Compare(entry->nameHash) == 0) {
            if (!UnkEB91E0(entry, a_path)) {
                found = true;
                *a_outFileIndex = cachedFile;
            } else {
                return false;
            }
        }
    }
    if (!found && dir.count != 0) {
        std::uint32_t low = 0;
        std::uint32_t high = dir.count;
        std::uint32_t step = 1;
        while (step != 0) {
            step = (high - low) >> 1;
            std::uint32_t mid = low + step;
            BSFileEntry* entry = &dir.files[mid];
            std::int32_t cmp = a_fileHash.Compare(entry->nameHash);
            if (cmp < 0) {
                high = mid;
            } else if (cmp > 0) {
                low = mid;
            } else {
                if (IsFileEntryValid(entry, a_flag) && !UnkEB91E0(entry, a_path)) {
                    *a_outFileIndex = mid;
                    found = true;
                    lastFileIndex = mid;
                    if (a_path && gUnkArchiveFlag6B0 && TestBit(flags, 1)) {
                        char filename[260];
                        _splitpath_s(a_path, nullptr, 0, nullptr, 0, filename, sizeof(filename), nullptr, 0);
                        const char* fileName = GetFileName(a_dirIndex, mid);
                        if (_stricmp(fileName, filename) != 0) {
                            found = false;
                        }
                    }
                }
                break;
            }
        }
    }
    return found;
}

// Finds the entry of a file by directory and file hash.
BSFileEntry* Archive::UnkEB8A00(const BSHash& a_dirHash, const BSHash& a_fileHash, const char* a_path)
{
    std::uint64_t dirIndex = 0;
    std::uint64_t fileIndex = 0;
    if (FindDirectory(a_dirHash, &dirIndex, a_path) && FindFile(dirIndex, a_fileHash, &fileIndex, a_path, true)) {
        return &directories[dirIndex].files[fileIndex];
    }
    return nullptr;
}

// Clears the data offset of a file found by directory index and file hash, keeping its compression bit.
// a_fileName is part of the declared signature (the CI hash line above) and is unused here.
bool Archive::UnkEB8AA0(std::uint64_t a_dirIndex, const BSHash& a_fileHash, const char* a_fileName)
{
    std::uint64_t fileIndex = 0;
    if (FindFile(a_dirIndex, a_fileHash, &fileIndex, nullptr, false)) {
        BSFileEntry* entry = &directories[a_dirIndex].files[fileIndex];
        entry->offset &= 0x80000000u;
        return true;
    }
    return false;
}

// Clears the data offset of a file found by directory and file hash, keeping its compression bit.
// a_fileName is part of the declared signature (the CI hash line above) and is unused here.
bool Archive::UnkEB8B10(const BSHash& a_dirHash, const BSHash& a_fileHash, const char* a_fileName)
{
    std::uint64_t fileIndex = 0;
    std::uint64_t dirIndex;
    if (FindDirectory(a_dirHash, &dirIndex, nullptr) && FindFile(dirIndex, a_fileHash, &fileIndex, nullptr, false)) {
        BSFileEntry* entry = &directories[dirIndex].files[fileIndex];
        entry->offset &= 0x80000000u;
        return true;
    }
    return false;
}

// Looks up the archive type of a path by its extension.
std::uint32_t GetArchiveTypeFromPath(const char* a_path)
{
    std::size_t len = std::strlen(a_path);
    return LookupExtensionType(a_path + len - 3);
}

// Archive::UnkEB7F30: GUESS(low); returns the name that disagrees with a path, or null when the path agrees with the archive.
const char* Archive::UnkEB7F30(const BSHash& a_dirHash, const BSHash& a_fileHash, const char* a_path)
{
    std::uint64_t fileIndex = 0;
    if (gUnkArchiveFlag6B0 && TestBit(flags, 0) && TestBit(flags, 1)) {
        char dir[260];
        char fname[260];
        _splitpath_s(a_path, nullptr, 0, dir, sizeof(dir), fname, sizeof(fname), nullptr, 0);
        std::uint64_t dirIndex;
        if (FindDirectory(a_dirHash, &dirIndex, nullptr) &&
            FindFile(dirIndex, a_fileHash, &fileIndex, nullptr, false)) {
            const char* dirName = UnkEB8BD0(dirIndex);
            const char* fileName = GetFileName(dirIndex, fileIndex);
            if (_stricmp(dirName, dir) != 0) {
                return dirName;
            }
            if (_stricmp(fileName, fname) != 0) {
                return fileName;
            }
        }
    }
    return nullptr;
}
