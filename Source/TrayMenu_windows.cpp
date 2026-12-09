// Virtual Surround Host
// Copyright (C) 2026 lumen-tools and contributors
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// Windows: native tray menu and bringing the window to the front (see TrayMenu.h).

#include "TrayMenu.h"

#ifndef NOMINMAX
 #define NOMINMAX
#endif
#include <windows.h>

namespace traymenu
{
namespace
{
// Native menus are light by default. Explorer's own menus follow the Windows dark mode through
// uxtheme's (unnamed) SetPreferredAppMode and FlushMenuThemes - used here the same way, and
// skipped where Windows does not have them.
void followSystemMenuTheme()
{
    static bool done = false;
    if (done)
        return;
    done = true;

    const auto uxtheme = LoadLibraryExW (L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (uxtheme == nullptr)
        return;

    using SetPreferredAppMode = int (WINAPI*) (int);
    using FlushMenuThemes = void (WINAPI*)();
    if (auto setMode = reinterpret_cast<SetPreferredAppMode> (reinterpret_cast<void*> (GetProcAddress (uxtheme, MAKEINTRESOURCEA (135)))))
        setMode (1); // AllowDark: dark menus when Windows uses dark mode for apps, light otherwise
    if (auto flush = reinterpret_cast<FlushMenuThemes> (reinterpret_cast<void*> (GetProcAddress (uxtheme, MAKEINTRESOURCEA (136)))))
        flush();
}
} // namespace

int show (void* nativeWindow, const std::vector<std::wstring>& items)
{
    const auto window = static_cast<HWND> (nativeWindow);
    if (window == nullptr || items.empty())
        return 0;

    followSystemMenuTheme();

    const auto menu = CreatePopupMenu();
    if (menu == nullptr)
        return 0;
    for (size_t i = 0; i < items.size(); ++i)
        AppendMenuW (menu, MF_STRING, (UINT_PTR) (i + 1), items[i].c_str());
    SetMenuDefaultItem (menu, 1, FALSE);

    POINT cursor {};
    GetCursorPos (&cursor);

    // The window must be in the foreground, otherwise the menu does not close when clicking
    // elsewhere; the WM_NULL afterwards is the documented fix for a second click (KB135788).
    SetForegroundWindow (window);
    const UINT align = GetSystemMetrics (SM_MENUDROPALIGNMENT) != 0 ? TPM_RIGHTALIGN : TPM_LEFTALIGN;
    const auto chosen = (int) TrackPopupMenuEx (menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | align,
                                                cursor.x, cursor.y, window, nullptr);
    PostMessageW (window, WM_NULL, 0, 0);
    DestroyMenu (menu);
    return chosen;
}

void bringToFront (void* nativeWindow)
{
    const auto window = static_cast<HWND> (nativeWindow);
    if (window == nullptr)
        return;
    if (IsIconic (window))
        ShowWindow (window, SW_RESTORE);
    else
        ShowWindow (window, SW_SHOW);

    // Windows lets a program take the foreground only in some situations. Sharing the input state
    // with the current foreground window's thread for a moment allows it.
    const auto foreground = GetForegroundWindow();
    const auto foregroundThread = foreground != nullptr ? GetWindowThreadProcessId (foreground, nullptr) : 0;
    const auto ownThread = GetCurrentThreadId();
    const bool attach = foregroundThread != 0 && foregroundThread != ownThread
                        && AttachThreadInput (ownThread, foregroundThread, TRUE);
    BringWindowToTop (window);
    SetForegroundWindow (window);
    SetActiveWindow (window);
    if (attach)
        AttachThreadInput (ownThread, foregroundThread, FALSE);
}
namespace
{
unsigned int mouseActions = 0; // message thread only
HHOOK mouseHook = nullptr;

// Sees the mouse messages of every window of this (message) thread before they are handled,
// also those of the plugin's own windows.
LRESULT CALLBACK onMouse (int code, WPARAM message, LPARAM info)
{
    if (code == HC_ACTION)
        switch (message)
        {
            case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN: case WM_XBUTTONDOWN:
            case WM_MOUSEWHEEL: case WM_MOUSEHWHEEL:
                ++mouseActions;
                break;
            default:
                break;
        }
    return CallNextHookEx (mouseHook, code, message, info);
}
} // namespace

unsigned int mouseActionCount()
{
    if (mouseHook == nullptr)
        mouseHook = SetWindowsHookExW (WH_MOUSE, onMouse, nullptr, GetCurrentThreadId());
    return mouseActions;
}
} // namespace traymenu
