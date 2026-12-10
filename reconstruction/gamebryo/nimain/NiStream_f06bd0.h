// Source exposure: mixed (community headers, symbol tables, and pinned-image analysis).
// Code origin: declarations and layout from community headers and pinned-image analysis; one shared view of the stream classes that the skin units use.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiStream, NiBinaryStream, BSStreamHeader, NiObjectGroup: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiStream::iStr, ::oStr, ::header, ::SaveLinkID, ::GetLinkIDFromObject, NiBinaryStream::_absoluteCurrentPos, ::_readFn, ::_writeFn, ::binary_read, BSStreamHeader::version: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiStream::GetObjectFromLinkID, ::GetNumberOfLinkIDs: CRASHLOGGER_PDB(59818@2026.10.24)
// NiStream::LoadLinkID, ::GetGroupFromID, ::LoadFixedString, ::unk00C, NiBinaryStream::_unk0C, Read, Write, ReadValue, WriteValue, ReadBytes, WriteBytes: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiObject;
class NiObjectGroup;
class BSFixedString;

class NiBinaryStream
{
public:
    using ReadFn = std::uint32_t(NiBinaryStream* a_this, void* a_buffer, std::uint32_t a_bytes,
        std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);
    using WriteFn = std::uint32_t(NiBinaryStream* a_this, const void* a_buffer, std::uint32_t a_bytes,
        std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);

    virtual ~NiBinaryStream();  // 00

    std::uint32_t Read(void* a_buffer, std::uint32_t a_bytes, std::uint32_t a_componentSize = 1)
    {
        std::uint32_t componentSize = a_componentSize;
        const std::uint32_t read = _readFn(this, a_buffer, a_bytes, &componentSize, 1);
        _absoluteCurrentPos += read;
        return read;
    }

    std::uint32_t Write(const void* a_buffer, std::uint32_t a_bytes, std::uint32_t a_componentSize = 1)
    {
        std::uint32_t componentSize = a_componentSize;
        const std::uint32_t written = _writeFn(this, a_buffer, a_bytes, &componentSize, 1);
        _absoluteCurrentPos += written;
        return written;
    }

    template <class T>
    void ReadValue(T& a_value)
    {
        std::uint32_t componentSize = sizeof(T);
        _absoluteCurrentPos += _readFn(this, &a_value, sizeof(T), &componentSize, 1);
    }

    template <class T>
    void WriteValue(const T& a_value)
    {
        std::uint32_t componentSize = sizeof(T);
        _absoluteCurrentPos += _writeFn(this, &a_value, sizeof(T), &componentSize, 1);
    }

    template <class T>
    void binary_read(T& a_value)
    {
        std::uint32_t componentSize = sizeof(T);
        const std::uint32_t readBytes = _readFn(this, &a_value, sizeof(T), &componentSize, 1);
        _absoluteCurrentPos += readBytes;
    }

    void ReadBytes(void* a_buffer, std::uint32_t a_bytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents)
    {
        _absoluteCurrentPos += _readFn(this, a_buffer, a_bytes, a_componentSizes, a_numComponents);
    }

    void WriteBytes(const void* a_buffer, std::uint32_t a_bytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents)
    {
        _absoluteCurrentPos += _writeFn(this, a_buffer, a_bytes, a_componentSizes, a_numComponents);
    }

    std::uint32_t _absoluteCurrentPos;  // 08
    std::uint32_t _unk0C;               // 0C
    ReadFn*       _readFn;              // 10
    WriteFn*      _writeFn;             // 18
};
static_assert(sizeof(NiBinaryStream) == 0x20, "NiBinaryStream size");

struct BSStreamHeader
{
    std::uint32_t version;  // 00
};

class NiStream
{
public:
    virtual ~NiStream();                                                        // 00
    virtual bool Load(const char* a_path);                                      // 01
    virtual bool Load(char* a_buffer, int a_bufferSize);                        // 02
    virtual bool Load(NiBinaryStream* a_stream);                                // 03
    virtual bool Save(const char* a_path);                                      // 04
    virtual bool Save(char*& a_buffer, int& a_bufferSize);                      // 05
    virtual bool Save(NiBinaryStream* a_stream);                                // 06
    virtual void Unk_07();                                                      // 07
    virtual bool RegisterFixedString(const void* a_fixedString);                // 08
    virtual bool RegisterSaveObject(NiObject* a_object);                        // 09
    virtual void ChangeObject(NiObject* a_object);                              // 0A
    virtual std::uint32_t GetLinkIDFromObject(const NiObject* a_object) const;  // 0B
    virtual void SaveLinkID(const NiObject* a_object);                          // 0C

    NiObjectGroup* GetGroupFromID(std::uint32_t a_id) const noexcept;
    void LoadLinkID();
    void LoadFixedString(BSFixedString& a_string);
    NiObject* GetObjectFromLinkID();
    std::uint32_t GetNumberOfLinkIDs();

    BSStreamHeader  header;         // 008
    std::uint8_t    unk00C[0x28C];  // 00C
    NiBinaryStream* iStr;           // 298
    NiBinaryStream* oStr;           // 2A0
};
static_assert(offsetof(NiStream, header) == 0x08, "NiStream header offset");
static_assert(offsetof(NiStream, iStr) == 0x298, "NiStream iStr offset");
static_assert(offsetof(NiStream, oStr) == 0x2A0, "NiStream oStr offset");
