# Project rules for Copilot

This repo is a deliberately tiny Windows 11 theme switcher. Leanness is the product.

Hard constraints (never break, even to "improve" things):
1. No C runtime (`-nostdlib`), no C++, no .NET/Electron/scripting runtime in the shipped exe.
2. No timers, polling, background threads or network access. The tray process must block in `GetMessageW`.
3. Only these imports are allowed: kernel32, user32, advapi32, shell32. Adding any other DLL requires explicit maintainer approval.
4. Large structs must be `static` (no `memset` available). No stdlib functions.
5. Writes only to HKCU. No admin rights, no UAC manifest escalation.
6. Size budget: exe <= 32 KB. Idle working set after start-up <= 2 MB. CI must fail if exceeded.
7. Behavior contract: `/t`, `/l`, `/d` one-shot flags; tray left-click toggles; right-click menu has Switch theme + Exit.

Process rules: Conventional Commits, SemVer, version lives in the `VERSION` file, never force-push `main`, open PRs for non-trivial changes, explain results in plain language for a non-expert maintainer.
