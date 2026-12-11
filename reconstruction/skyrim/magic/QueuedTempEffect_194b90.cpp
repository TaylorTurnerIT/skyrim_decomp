// Source exposure: mixed (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// Adapted bodies: none
// 0x194b90 QueuedTempEffect::ctor
// CI hash: 0x194b90 ??0QueuedTempEffect@@QEAA@PEAVBSTempEffect@@E@Z
#include "QueuedTempEffect_194b90.h"

QueuedTempEffect::QueuedTempEffect(BSTempEffect* a_effect, std::uint8_t a_priority) :
    IOTask(a_priority),
    target(a_effect)
{
}
