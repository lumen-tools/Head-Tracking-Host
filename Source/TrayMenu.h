// Head Tracking Host
// Copyright (C) 2026 lumen-tools and contributors
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// Windows: the tray icon's right-click menu as a native Windows menu (Windows look and size,
// light or dark like the system's own menus).

#pragma once

#include <string>
#include <vector>

namespace traymenu
{
// Shows the menu at the mouse position and waits for a choice. Returns the chosen item
// (1 = first item), or 0 if the menu was closed without a choice. The first item is shown in
// bold as the default action (what a click on the icon does), like Windows' own tray menus.
int show (void* nativeWindow, const std::vector<std::wstring>& items);
}
