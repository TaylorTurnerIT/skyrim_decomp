// Source exposure: mixed (community declarations; layout read from the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiStream: EXE_RTTI
// NiStream::Save3, NiStream::inputFilePath, NiStream::filePath, NiStream::Save1, NiStream::Load1, NiStream::Load2, NiStream::Load3, NiStream::Save2: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiStream::StoreFilePath, NiBinaryStream, NiBinaryStream::IsValid, Functionead760, Functioneaf3c0: GUESS(low)
// strcpy_s, strncpy_s: the C runtime's secure string copy functions, as declared in the standard headers
#pragma once

#include <cstddef>
#include <cstdint>
#include <string.h>

// Stand-in for the file stream object; the destructor and the validity query are its first two slots.
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
};

// Normalises a path in place.
void Functionead760(char* a_path);

// Opens a file stream for a path; the second argument selects the open mode and the third the buffer size.
NiBinaryStream* Functioneaf3c0(const char* a_path, std::uint32_t a_mode, std::uint32_t a_bufferSize);

class NiStream
{
public:
    virtual ~NiStream();                                   // 00
    virtual bool Load1(NiBinaryStream* a_stream);          // 01
    virtual bool Load2(char* a_buffer, std::uint64_t a_len);  // 02
    virtual bool Load3(const char* a_path);                // 03
    virtual bool Save1(NiBinaryStream* a_stream);          // 04
    virtual bool Save2(char*& a_path, std::uint64_t& a_len);  // 05
    // Writes the stream to the file at a path; false when the file cannot be opened.
    virtual bool Save3(const char* a_path);                // 06

    // Copies a path into the file path field, or clears the field when the path is empty.
    void StoreFilePath(const char* a_source)
    {
        if (a_source && *a_source) {
            strncpy_s(filePath, sizeof(filePath), a_source, sizeof(filePath) - 1);
            Functionead760(filePath);
        } else {
            filePath[0] = 0;
        }
    }

    // 008
    std::uint8_t unk008[0x100];
    // 108
    char inputFilePath[0x104];
    // 20C
    std::uint8_t unk20C[0x30C];
    // 518
    char filePath[0x104];
};
static_assert(offsetof(NiStream, inputFilePath) == 0x108, "input path position");
static_assert(offsetof(NiStream, filePath) == 0x518, "stored path position");
