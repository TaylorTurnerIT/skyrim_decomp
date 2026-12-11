// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Renderer: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Function101e360, JitterDriver, JitterConfig, g_jitterConfig, enabled, driver, width, height, jitterX, jitterY, prevJitterX, prevJitterY, jitterIndex, jitterTableX, jitterTableY, unknown00, unknown2C, unknown54: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

struct JitterDriver
{
    std::uint8_t unknown00[0x18];  // 00
    std::uint8_t enabled;          // 18
};
static_assert(offsetof(JitterDriver, enabled) == 0x18, "JitterDriver::enabled offset");

struct JitterConfig
{
    std::uint8_t  unknown00[0x1F0];  // 000
    JitterDriver* driver;            // 1F0
};
static_assert(offsetof(JitterConfig, driver) == 0x1F0, "JitterConfig::driver offset");

extern JitterConfig* g_jitterConfig;

class Renderer
{
public:
    void Function101e360();  // compared: 0x101e360

    std::uint8_t  unknown00[0x24];  // 00
    std::uint32_t width;            // 24
    std::uint32_t height;           // 28
    std::uint8_t  unknown2C[0x18];  // 2C
    float         jitterX;          // 44
    float         jitterY;          // 48
    float         prevJitterX;      // 4C
    float         prevJitterY;      // 50
    std::uint8_t  unknown54[0x7C];  // 54
    std::uint32_t jitterIndex;      // D0
    float         jitterTableX[8];  // D4
    float         jitterTableY[8];  // F4
};
static_assert(offsetof(Renderer, width) == 0x24, "Renderer::width offset");
static_assert(offsetof(Renderer, jitterX) == 0x44, "Renderer::jitterX offset");
static_assert(offsetof(Renderer, prevJitterX) == 0x4C, "Renderer::prevJitterX offset");
static_assert(offsetof(Renderer, jitterIndex) == 0xD0, "Renderer::jitterIndex offset");
static_assert(offsetof(Renderer, jitterTableX) == 0xD4, "Renderer::jitterTableX offset");
static_assert(offsetof(Renderer, jitterTableY) == 0xF4, "Renderer::jitterTableY offset");
