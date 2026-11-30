// TerminalThemeHelpers.h - recreated header for the prebuilt
// TerminalThemeHelpers.dll (Microsoft.Internal.Windows.Terminal.ThemeHelpers).
// Signatures recovered from the DLL's export table and prologue disassembly.
#pragma once

#include <Windows.h>

EXTERN_C
{
    // Returns non-zero if the system is currently in dark mode.
    BOOL __stdcall TerminalIsSystemInDarkMode();

    // Applies (or clears) the dark theme to the window frame / borders.
    // Returns an HRESULT.
    HRESULT __stdcall TerminalTrySetDarkTheme(HWND hwnd, BOOL dark);

    // Enables/disables vintage opacity by removing the XAML emergency backstop.
    // Returns an HRESULT.
    HRESULT __stdcall TerminalTrySetTransparentBackground(BOOL enabled);
}
