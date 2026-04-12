#include <windows.h>
#include "Tray.h"

HINSTANCE g_hInst = nullptr;
HWND      g_hMainWnd = nullptr;
bool      g_bShowMainWindow = false;

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL CheckSingleInstance();

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR lpCmdLine, int nCmdShow) {
    if (!CheckSingleInstance()) {
        MessageBoxW(nullptr, L"Приложение уже запущено!", L"Ошибка", MB_ICONERROR);
        return 0;
    }

    g_hInst = hInstance;

    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"AntivirusClientMainWnd";

    if (!RegisterClassExW(&wc)) return 0;
    if (!InitInstance(hInstance, nCmdShow)) return 0;
    if (!InitTray(g_hInst, g_hMainWnd)) {
        MessageBoxW(nullptr, L"Не удалось создать иконку в трее", L"Ошибка", MB_ICONERROR);
        return 0;
    }


    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}

BOOL InitInstance(HINSTANCE hInstance, int) {
    g_hMainWnd = CreateWindowExW(0, L"AntivirusClientMainWnd", L"Antivirus Client",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 600, 400,
        nullptr, nullptr, hInstance, nullptr);
    if (!g_hMainWnd) return FALSE;
    return TRUE;
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        HMENU hMenuBar = CreateMenu();
        HMENU hFileMenu = CreatePopupMenu();
        AppendMenuW(hFileMenu, MF_STRING, IDM_TRAY_EXIT, L"Выход");
        AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hFileMenu, L"Файл");
        SetMenu(hwnd, hMenuBar);
        break;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDM_TRAY_EXIT) {
            RemoveTrayIcon();
            DestroyWindow(hwnd);
            PostQuitMessage(0);
        }
        break;
    case WM_DESTROY:
        RemoveTrayIcon();
        PostQuitMessage(0);
        return 0;
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED) {
            ShowWindow(hwnd, SW_HIDE);
        }
        return 0;
    case WM_CLOSE:
        ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

BOOL CheckSingleInstance() {
    HANDLE hMutex = CreateMutexW(nullptr, TRUE, L"Global\\AntivirusClientMutex");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(hMutex);
        return FALSE;
    }
    // Мьютекс будет автоматически закрыт при завершении процесса
    return TRUE;
}