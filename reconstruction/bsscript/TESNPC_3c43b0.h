// Source exposure: mixed (executable RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// TESNPC: EXE_RTTI
// TESNPC::Function3c43b0: GUESS(low)
// BoundForm3c43b0, BoundForm3c43b0::unk00, BoundForm3c43b0::formType, Target3c43b0, Target3c43b0::actor, TESNPC::unk000, TESNPC::unk038, TESNPC::unk158: GUESS(low)
// Function21ad20, Function21a350, Function21b020, Function27eae0, kForm1a, kForm1f, kForm29, kForm2a, holder, boundObj, flagsLow: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

// Form header as far as this function reads it.
struct BoundForm3c43b0
{
    // 00
    std::uint8_t unk00[0x1A];
    // 1A
    std::uint8_t formType;
};

struct Target3c43b0
{
    // 00
    void* actor;
};

void Function21ad20(void* actor, BoundForm3c43b0* boundObj);
void Function21a350(void* actor, BoundForm3c43b0* boundObj, bool flag);
void Function21b020(void* actor, BoundForm3c43b0* boundObj, bool flag);
void Function27eae0(BoundForm3c43b0* boundObj, void* source, Target3c43b0* holder, std::uint32_t flagsLow);

class TESNPC
{
public:
    static constexpr std::uint8_t kForm1a = 0x1A;
    static constexpr std::uint8_t kForm1f = 0x1F;
    static constexpr std::uint8_t kForm29 = 0x29;
    static constexpr std::uint8_t kForm2a = 0x2A;

    // Hands boundObj to the helper picked by its form type; returns false for any other type.
    bool Function3c43b0(void* unused, Target3c43b0* holder, BoundForm3c43b0* boundObj);

    // 000
    std::uint8_t unk000[0x38];
    // 038
    std::uint32_t unk038;
    // 03C
    std::uint8_t unk03C[0x11C];
    // 158
    void* unk158;
};
static_assert(offsetof(TESNPC, unk038) == 0x38, "the flag word sits at 0x38");
static_assert(offsetof(TESNPC, unk158) == 0x158, "the source pointer sits at 0x158");
