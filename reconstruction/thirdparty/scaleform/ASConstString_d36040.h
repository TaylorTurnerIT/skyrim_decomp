// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; no Scaleform source was used.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: none known. The origin check reports TestBit as similar to momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (CC0-1.0); that file was not opened while drafting and nothing was adapted from it.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (resembles TestBit, found by the author's similarity scan after drafting; the body was not opened while drafting; nothing was adapted from it; CC0-1.0)
// GASStringNode::ReleaseNode: CRASHLOGGER_PDB(59818@2026.10.24)
// ASConstString, ASConstString::Functiond36040, TestBit, ASConstString::Functiond0a410, ASConstString::Functiond0a470, ASConstString::Functiond0ac40, ASConstString::node, GASStringNode, GASStringNode::unk00, GASStringNode::refCount, GASStringNode::flagsAndHash, GASStringNode::AddRef, GASStringNode::Release: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

// Reports whether a bit of a flag word is set, taking the word by value.
inline bool TestBit(std::uint32_t flags, std::uint32_t bit)
{
    return ((flags >> bit) & 1) != 0;
}


struct GASStringNode
{
    // Frees the node (out of line).
    void ReleaseNode();

    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0) {
            ReleaseNode();
        }
    }

    std::uint8_t unk00[0x10];
    // 10
    std::uint32_t refCount;
    // 14
    std::uint32_t flagsAndHash;
};
static_assert(offsetof(GASStringNode, flagsAndHash) == 0x14, "flags word at 0x14");

// A script string handle: one pointer to a shared reference counted node.
class ASConstString
{
public:
    // Returns the length (out of line).
    std::uint32_t Functiond0a470();
    // Returns the character at an index (out of line).
    std::int32_t Functiond0a410(std::uint32_t index);
    // Produces a counted reference to the part of the string after its first character (out of line).
    void Functiond0ac40(GASStringNode** tailOut);

    // Reports success for a string that carries the flag in its node or starts with an underscore whose remainder carries the other flag; hands out the remainder when asked.
    bool Functiond36040(ASConstString* result);

    GASStringNode* node;
};
