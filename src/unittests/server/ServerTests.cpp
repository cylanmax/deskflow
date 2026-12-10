/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2025 Chris Rizzitello <sithlord48@gmail.com>
 * SPDX-FileCopyrightText: (C) 2014 - 2016 Synergy App Ltd
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ServerTests.h"

#include "server/InputFilter.h"
#include "server/Server.h"

#include <memory>

void ServerTests::SwitchToComputerInfo_alloc_computer()
{
  auto actual = new Server::SwitchToComputerInfo("test");
  QCOMPARE(actual->m_computer, "test");
  delete actual;
}

void ServerTests::KeyboardBroadcastInfo_alloc_stateAndComputers()
{
  auto info = new Server::KeyboardBroadcastInfo(Server::KeyboardBroadcastInfo::State::kOn, "test");
  QCOMPARE(info->m_state, Server::KeyboardBroadcastInfo::State::kOn);
  QCOMPARE(info->m_computers, "test");
  delete info;
}

void ServerTests::PauseSharingInfo_alloc_state()
{
  Server::PauseSharingInfo defaultInfo;
  QCOMPARE(defaultInfo.m_state, Server::PauseSharingInfo::kToggle);

  Server::PauseSharingInfo info(Server::PauseSharingInfo::kOn);
  QCOMPARE(info.m_state, Server::PauseSharingInfo::kOn);
}

void ServerTests::PauseSharingAction_format()
{
  using Action = InputFilter::PauseSharingAction;
  QCOMPARE(Action(nullptr).format(), "pauseSharing(toggle)");
  QCOMPARE(Action(nullptr, Action::kOn).format(), "pauseSharing(on)");
  QCOMPARE(Action(nullptr, Action::kOff).format(), "pauseSharing(off)");

  std::unique_ptr<InputFilter::Action> clone(Action(nullptr, Action::kOn).clone());
  QCOMPARE(clone->format(), "pauseSharing(on)");
}

QTEST_MAIN(ServerTests)
