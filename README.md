# leanest-win11-theme-switcher

[![CI](https://github.com/flarun/leanest-win11-theme-switcher/actions/workflows/ci.yml/badge.svg)](https://github.com/flarun/leanest-win11-theme-switcher/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/flarun/leanest-win11-theme-switcher)](https://github.com/flarun/leanest-win11-theme-switcher/releases)
[![License](https://img.shields.io/github/license/flarun/leanest-win11-theme-switcher)](LICENSE)
![Size](https://img.shields.io/badge/exe-under%2032%20KB-brightgreen)

A tiny Windows 11 light/dark theme switcher for the system tray.

## Why it is lean

| | leanest theme switcher | Typical tray app |
|---|---:|---:|
| Runtime | None | Electron, .NET, or similar |
| Native dependencies | Kernel/User/Advapi/Shell DLLs only | Many packages and DLLs |
| Threads/timers | None | Often present |
| Idle process | Blocked in `GetMessageW` | Polling or event loop |

The executable is plain Win32 C with no C runtime. It does not have an installer,
and it writes only to `HKCU`.

## Screenshot

<!-- Screenshot placeholder: add an image of the tray icon and menu before the first release. -->
*Screenshot coming soon.*

The tray icon uses the sun for light mode and moon for dark mode.

## Usage

| Action | Result |
|---|---|
| Left-click tray icon | Switch light/dark |
| Right-click tray icon | Menu: Switch theme / Exit |
| `themetray.exe /t` | Toggle once and exit (no tray icon) |
| `themetray.exe /l` / `/d` | Force light / dark once and exit |

The one-shot flags are handy for hotkeys (shortcut "Shortcut key") or Task Scheduler (sunrise/sunset).

## Install

### Winget

Winget support is prepared under [`winget/`](winget/) and will appear after the manifest
is submitted to the winget community repository:

```powershell
winget install --id Flarun.LeanestWin11ThemeSwitcher
```

### Scoop

A manifest is prepared in [`bucket/`](bucket/). It can be installed from the owner's
Scoop bucket after that bucket is published.

### Manual

Download `themetray-vX.Y.Z-x64.zip` from the latest
[GitHub Release](https://github.com/flarun/leanest-win11-theme-switcher/releases),
extract it, and run `themetray.exe`.

### Showing the icon in the tray
Windows 11 hides new icons in the overflow flyout. Go to **Settings > Personalization > Taskbar > Other system tray icons** and switch *themetray* on (or drag it out of the overflow).

### Start with Windows
Press `Win+R`, run `shell:startup`, and drop a shortcut to `themetray.exe` there.

### Uninstall

Delete the executable and its shortcut from the Startup folder. No installer or system
service was added. Exit the tray app before deleting it.

## What it does

Writes `AppsUseLightTheme` and `SystemUsesLightTheme` (0 = dark, 1 = light) under
`HKCU\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize`, then broadcasts
`WM_SETTINGCHANGE` with `"ImmersiveColorSet"` so Explorer and running apps update immediately.
It does not change wallpaper or accent color.

## Build

- Linux/macOS/WSL/MSYS2: `make` (needs `x86_64-w64-mingw32-gcc`)
- Windows with MinGW-w64 on PATH: `build.cmd`

Output: `themetray.exe`.

The version displayed in the executable comes from the `VERSION` file.

## Verify a download

GitHub Releases include `SHA256SUMS.txt` and build attestation. Compare the downloaded
file with the checksum and use GitHub's attestation verification page. For example:

```powershell
Get-FileHash .\themetray.exe -Algorithm SHA256
```

### SmartScreen or antivirus warning

New unsigned native executables can receive a SmartScreen or antivirus warning. Verify
the checksum and GitHub attestation before running. If Windows Defender reports a
false positive, submit it at Microsoft's **security intelligence false-positive reporting**
portal. Include the SHA256, app name, version, and the Defender detection name.

## FAQ

**The tray icon is hidden.** Open **Settings > Personalization > Taskbar > Other system tray icons**
and turn on *themetray*, or drag it out of the overflow.

**How do I autostart it?** Put a shortcut in the Startup folder as described above.

**How do I uninstall it?** Exit it, remove the executable and Startup shortcut, and delete
its shortcuts. The app has no installer or system service.

**Does it require administrator access?** No. It writes only under `HKEY_CURRENT_USER`.

**Can it change my wallpaper or accent color?** No. It changes only the two Windows theme values.

## Rules for contributors (and bots)

Keep it lean: no CRT, no new DLL imports without a very good reason, no timers, no
background threads, no network. Large structs must be `static` (the build has no `memset`).

## License

MIT
