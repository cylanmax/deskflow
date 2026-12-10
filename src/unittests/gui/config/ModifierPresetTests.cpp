/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ModifierPresetTests.h"

#include "gui/config/ModifierPreset.h"

using enum KeyboardModifier;

namespace {
KeyboardModifier mapped(const ModifierMapping &mapping, KeyboardModifier from)
{
  return mapping.at(static_cast<std::size_t>(from));
}
} // namespace

void ModifierPresetTests::defaultMapping()
{
  const auto mapping = modifierPresetMapping(ModifierPreset::Default);
  for (const auto modifier : {Shift, Ctrl, Alt, Meta, Super, AltGr})
    QCOMPARE(mapped(mapping, modifier), modifier);

  QCOMPARE(modifierPresetMapping(ModifierPreset::Custom), mapping);
}

void ModifierPresetTests::macToWinLinuxMapping()
{
  const auto mapping = modifierPresetMapping(ModifierPreset::MacToWinLinux);
  QCOMPARE(mapped(mapping, Super), Ctrl); // Command -> Ctrl
  QCOMPARE(mapped(mapping, Alt), Super);  // Option  -> Win
  QCOMPARE(mapped(mapping, Ctrl), Alt);   // Control -> Alt
  QCOMPARE(mapped(mapping, Shift), Shift);
  QCOMPARE(mapped(mapping, Meta), Meta);
  QCOMPARE(mapped(mapping, AltGr), AltGr);
}

void ModifierPresetTests::winLinuxToMacMapping()
{
  const auto mapping = modifierPresetMapping(ModifierPreset::WinLinuxToMac);
  QCOMPARE(mapped(mapping, Ctrl), Super); // Ctrl -> Command
  QCOMPARE(mapped(mapping, Super), Alt);  // Win  -> Option
  QCOMPARE(mapped(mapping, Alt), Ctrl);   // Alt  -> Control
  QCOMPARE(mapped(mapping, Shift), Shift);
  QCOMPARE(mapped(mapping, Meta), Meta);
  QCOMPARE(mapped(mapping, AltGr), AltGr);
}

void ModifierPresetTests::presetsAreInverse()
{
  const auto toWin = modifierPresetMapping(ModifierPreset::MacToWinLinux);
  const auto toMac = modifierPresetMapping(ModifierPreset::WinLinuxToMac);
  for (const auto modifier : {Shift, Ctrl, Alt, Meta, Super, AltGr}) {
    QCOMPARE(mapped(toMac, mapped(toWin, modifier)), modifier);
    QCOMPARE(mapped(toWin, mapped(toMac, modifier)), modifier);
  }
}

void ModifierPresetTests::detectPresets()
{
  using enum ModifierPreset;
  for (const auto preset : {Default, MacToWinLinux, WinLinuxToMac})
    QCOMPARE(detectModifierPreset(modifierPresetMapping(preset)), preset);
}

void ModifierPresetTests::detectCustom()
{
  auto mapping = modifierPresetMapping(ModifierPreset::MacToWinLinux);
  mapping.at(static_cast<std::size_t>(Shift)) = None;
  QCOMPARE(detectModifierPreset(mapping), ModifierPreset::Custom);

  mapping = modifierPresetMapping(ModifierPreset::Default);
  mapping.at(static_cast<std::size_t>(Ctrl)) = Super;
  QCOMPARE(detectModifierPreset(mapping), ModifierPreset::Custom);
}

QTEST_MAIN(ModifierPresetTests)
