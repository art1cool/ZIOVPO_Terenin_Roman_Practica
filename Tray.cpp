#include "Tray.h"
#include <shellapi.h>

static NOTIFYICONDATA nid = {};
static HMENU g_hTrayMenu = nullptr;
static HWND  g_hTrayWnd = nullptr;
static UINT  WM_TASKBARCREATED = 0;

LRESULT CALLBACK TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

static HMENU CreateTrayMenu()
{
    HMENU hMenu = CreatePopupMenu();
    AppendMenu(hMenu, MF_STRING, IDM_TRAY_OPEN, L"Открыть");
    AppendMenu(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(hMenu, MF_STRING, IDM_TRAY_EXIT, L"Выход");
    return hMenu;
}

BOOL InitTray(HINSTANCE hInst, HWND hMainWnd)
{
    // Регистрируем системное сообщение TaskbarCreated
    WM_TASKBARCREATED = RegisterWindowMessage(L"TaskbarCreated");

    // Регистрация класса скрытого окна
    WNDCLASSEX wc = { sizeof(WNDCLASSEX) };
    wc.lpfnWndProc = TrayWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"TrayHiddenWindowClass";

    if (!RegisterClassEx(&wc))
        return FALSE;

    g_hTrayWnd = CreateWindowEx(0, L"TrayHiddenWindowClass", L"",
        WS_POPUP, 0, 0, 0, 0,
        nullptr, nullptr, hInst, nullptr);
    if (!g_hTrayWnd)
        return FALSE;

    SetWindowLongPtr(g_hTrayWnd, GWLP_USERDATA, (LONG_PTR)hMainWnd);

    g_hTrayMenu = CreateTrayMenu();
    if (!g_hTrayMenu)
        return FALSE;

    return AddTrayIcon(g_hTrayWnd);
}

BOOL AddTrayIcon(HWND hwnd)
{
    nid.cbSize = sizeof(NOTIFYICONDATA);
    nid.hWnd = hwnd;
    nid.uID = 1;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.uCallbackMessage = WM_APP + 1;
    nid.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wcscpy_s(nid.szTip, L"Antivirus Client");

    return Shell_NotifyIcon(NIM_ADD, &nid);
}

BOOL RemoveTrayIcon()
{
    return Shell_NotifyIcon(NIM_DELETE, &nid);
}

void ShowTrayContextMenu(HWND hwnd)
{
    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(g_hTrayMenu, TPM_RIGHTBUTTON | TPM_LEFTALIGN, pt.x, pt.y, 0, hwnd, nullptr);
    PostMessage(hwnd, WM_NULL, 0, 0);
}

LRESULT CALLBACK TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HWND hMainWnd = (HWND)GetWindowLongPtr(hwnd, GWLP_USERDATA);

    if (msg == WM_TASKBARCREATED) {
        AddTrayIcon(hwnd);
        return 0;
    }

    if (msg == (WM_APP + 1)) {
        if (lParam == WM_LBUTTONDOWN) {
            if (hMainWnd) {
                ShowWindow(hMainWnd, SW_SHOW);
                SetForegroundWindow(hMainWnd);
            }
        }
        else if (lParam == WM_RBUTTONDOWN) {
            ShowTrayContextMenu(hwnd);
        }
        return 0;
    }

    if (msg == WM_COMMAND) {
        int wmId = LOWORD(wParam);
        switch (wmId) {
        case IDM_TRAY_OPEN:
            if (hMainWnd) {
                ShowWindow(hMainWnd, SW_SHOW);
                SetForegroundWindow(hMainWnd);
            }
            break;
        case IDM_TRAY_EXIT:
            RemoveTrayIcon();
            if (hMainWnd)
                DestroyWindow(hMainWnd);
            PostQuitMessage(0);
            break;
        }
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}