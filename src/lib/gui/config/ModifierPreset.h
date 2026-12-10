/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "common/KeyboardModifier.h"

#include <array>

/**
 * @brief Ready-made modifier key mappings for a computer.
 *
 * A mapping is applied on the computer that is being controlled, so a preset
 * describes the platform of the computer sending the keys and the one
 * receiving them.
 */
enum class ModifierPreset : int8_t
{
  Custom,        ///< The mapping does not match any preset
  Default,       ///< Every modifier is sent unchanged
  MacToWinLinux, ///< A Mac controls this Windows or Linux computer
  WinLinuxToMac  ///< A Windows or Linux computer controls this Mac
};

/// Number of modifiers a computer can remap: Shift, Ctrl, Alt, Meta, Super and AltGr.
inline constexpr std::size_t kRemappableModifierCount = 6;

/**
 * @brief The modifier each source modifier is sent as.
 * Indexed by the source modifier's KeyboardModifier value (Shift to AltGr).
 */
using ModifierMapping = std::array<KeyboardModifier, kRemappableModifierCount>;

/// The mapping of @p preset; Custom gives the default mapping.
ModifierMapping modifierPresetMapping(ModifierPreset preset);

/// The preset whose mapping is @p mapping, or Custom when none matches.
ModifierPreset detectModifierPreset(const ModifierMapping &mapping);
