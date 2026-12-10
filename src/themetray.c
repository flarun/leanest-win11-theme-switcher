/*
 * themetray - the leanest Windows 11 light/dark theme switcher.
 *
 * No C runtime, no timers, no polling. The process sleeps inside GetMessageW
 * (0% CPU) and its working set is trimmed after start-up.
 *
 *   themetray.exe        resident tray icon (left click = toggle, right click = menu)
 *   themetray.exe /t     toggle once and exit
 *   themetray.exe /l     switch to light once and exit
 *   themetray.exe /d     switch to dark once and exit
 *
 * NOTE: no memset/memcpy/CRT calls allowed. Keep big structs static.
 */
#include <windows.h>
#include <shellapi.h>

#define WM_TRAY      (WM_USER + 1)
#define IDM_TOGGLE   1
#define IDM_EXIT     2
#define ICON_SUN     1
#define ICON_MOON    2

static const WCHAR KEY[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

static HINSTANCE hInst;
static UINT wmTaskbar;
static NOTIFYICONDATAW nid;          /* static => zeroed, no memset needed */
static WNDCLASSW wc;

static DWORD is_light(void) {
    HKEY k; DWORD v = 1, n = 4;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, KEY, 0, KEY_QUERY_VALUE, &k) == 0) {
        DWORD type = 0;
        if (RegQueryValueExW(k, L"AppsUseLightTheme", 0, &type,
                             (BYTE *)&v, &n) != 0 || type != REG_DWORD || n != 4)
            v = 1;
        RegCloseKey(k);
    }
    return v;
}

static void set_theme(DWORD light) {
    HKEY k; DWORD_PTR r; DWORD disp;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, KEY, 0, 0, 0,
                        KEY_SET_VALUE, 0, &k, &disp) != 0) return;
    if (RegSetValueExW(k, L"AppsUseLightTheme", 0, REG_DWORD,
                       (BYTE *)&light, 4) == 0 &&
        RegSetValueExW(k, L"SystemUsesLightTheme", 0, REG_DWORD,
                       (BYTE *)&light, 4) == 0) {
        SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                            (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 100, &r);
    }
    RegCloseKey(k);
}

static void tray(DWORD op) {
    DWORD light = is_light();
    int s = GetSystemMetrics(SM_CXSMICON);
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.hIcon = (HICON)LoadImageW(hInst, MAKEINTRESOURCEW(light ? ICON_SUN : ICON_MOON),
                                  IMAGE_ICON, s, s, LR_SHARED);
    lstrcpyW(nid.szTip, light ? L"Light theme - click to switch"
                              : L"Dark theme - click to switch");
    Shell_NotifyIconW(op, &nid);
}

static void menu(HWND h) {
    POINT p; HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, IDM_TOGGLE, L"Switch theme");
    AppendMenuW(m, MF_STRING, IDM_EXIT,   L"Exit");
    GetCursorPos(&p);
    SetForegroundWindow(h);                      /* required so the menu closes properly */
    int c = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN,
                           p.x, p.y, 0, h, 0);
    PostMessageW(h, WM_NULL, 0, 0);
    DestroyMenu(m);
    if (c == IDM_TOGGLE) set_theme(!is_light());
    else if (c == IDM_EXIT) DestroyWindow(h);
}

static LRESULT CALLBACK wndproc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == wmTaskbar) { tray(NIM_ADD); return 0; }          /* Explorer restarted */
    switch (m) {
    case WM_TRAY:
        if (l == WM_LBUTTONUP) set_theme(!is_light());
        else if (l == WM_RBUTTONUP) menu(h);
        return 0;
    case WM_SETTINGCHANGE:                                    /* theme changed anywhere */
        if (l && lstrcmpW((LPCWSTR)l, L"ImmersiveColorSet") == 0) tray(NIM_MODIFY);
        return 0;
    case WM_DESTROY:
        Shell_NotifyIconW(NIM_DELETE, &nid);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

void start(void) {
    /* Parse arguments as separate tokens; never interpret executable paths. */
    LPCWSTR p = GetCommandLineW();
    while (*p == L' ' || *p == L'\t') p++;
    if (*p == L'"') {
        p++;
        while (*p && *p != L'"') p++;
        if (*p) p++;
    } else {
        while (*p && *p != L' ' && *p != L'\t') p++;
    }
    while (*p) {
        while (*p == L' ' || *p == L'\t') p++;
        if (!*p) break;
        LPCWSTR start = p;
        LPCWSTR end;
        if (*p == L'"') {
            start = ++p;
            end = p;
            while (*end && *end != L'"') end++;
            p = *end ? end + 1 : end;
        } else {
            end = p;
            while (*end && *end != L' ' && *end != L'\t') end++;
            p = end;
        }
        if (end - start == 2 && start[0] == L'/') {
            WCHAR c = start[1] | 0x20;
            if (c == L't') { set_theme(!is_light()); ExitProcess(0); }
            if (c == L'l') { set_theme(1);           ExitProcess(0); }
            if (c == L'd') { set_theme(0);           ExitProcess(0); }
        }
    }

    CreateMutexW(0, TRUE, L"leanest-win11-theme-switcher");
    if (GetLastError() == ERROR_ALREADY_EXISTS) ExitProcess(0);

    hInst = GetModuleHandleW(0);
    wmTaskbar = RegisterWindowMessageW(L"TaskbarCreated");
    wc.lpfnWndProc = wndproc; wc.hInstance = hInst; wc.lpszClassName = L"LWTS";
    RegisterClassW(&wc);
    /* hidden top-level window (never shown): receives broadcasts, unlike HWND_MESSAGE */
    HWND h = CreateWindowExW(0, L"LWTS", 0, 0, 0, 0, 0, 0, 0, 0, hInst, 0);

    nid.cbSize = sizeof nid; nid.hWnd = h; nid.uID = 1; nid.uCallbackMessage = WM_TRAY;
    tray(NIM_ADD);
    SetProcessWorkingSetSize(GetCurrentProcess(), (SIZE_T)-1, (SIZE_T)-1);  /* trim RAM */

    MSG msg;
    while (GetMessageW(&msg, 0, 0, 0) > 0) DispatchMessageW(&msg);
    ExitProcess(0);
}
