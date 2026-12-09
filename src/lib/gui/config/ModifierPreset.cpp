/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ModifierPreset.h"

using enum KeyboardModifier;

namespace {

// Mapping order: Shift, Ctrl, Alt, Meta, Super, AltGr.
// A Mac reports Command as Super, Option as Alt and Control as Ctrl.

constexpr ModifierMapping kDefaultMapping{Shift, Ctrl, Alt, Meta, Super, AltGr};

// Command -> Ctrl, Option -> Win/Super, Control -> Alt
constexpr ModifierMapping kMacToWinLinuxMapping{Shift, Alt, Super, Meta, Ctrl, AltGr};

// The inverse of kMacToWinLinuxMapping: Ctrl -> Command, Win/Super -> Option, Alt -> Control
constexpr ModifierMapping kWinLinuxToMacMapping{Shift, Super, Ctrl, Meta, Alt, AltGr};

} // namespace

ModifierMapping modifierPresetMapping(ModifierPreset preset)
{
  using enum ModifierPreset;
  switch (preset) {
  case MacToWinLinux:
    return kMacToWinLinuxMapping;
  case WinLinuxToMac:
    return kWinLinuxToMacMapping;
  case Custom:
  case Default:
  default:
    return kDefaultMapping;
  }
}

ModifierPreset detectModifierPreset(const ModifierMapping &mapping)
{
  using enum ModifierPreset;
  for (const auto preset : {Default, MacToWinLinux, WinLinuxToMac}) {
    if (modifierPresetMapping(preset) == mapping)
      return preset;
  }
  return Custom;
}
