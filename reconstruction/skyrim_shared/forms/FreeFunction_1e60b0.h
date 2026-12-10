// Source exposure: mixed (community headers; sibling symbol-file names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SetInitialized: SYMBOLS(tesv-2013-map) STANDIN; a free function in place of the TESForm member
// TESForm, TESForm::formFlags, kInitialized: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// a_form, a_set: GUESS(low)
#pragma once

#include <cstdint>

#include "TESForm.h"

// Record flag of an initialised form.
constexpr std::uint32_t kInitialized = 1 << 3;

// header-gap TESForm: the shared header lacks this member, so a free function stands in and
// a_form is its object.
void SetInitialized(TESForm* a_form, bool a_set);
