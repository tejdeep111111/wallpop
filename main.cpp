#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dwmapi.h>
#include "Renderer.h"
#pragma comment(lib, "dwmapi.lib")

static Renderer   g_renderer;
static HWND       g_hwnd      = nullptr;
static bool       g_running   = true;
static ULONGLONG  g_lastTick  = 0;

static constexpr int   TARGET_FPS  = 30;
static constexpr DWORD FRAME_MS    = 1000 / TARGET_FPS;

static HWND g_workerW = nullptr;

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    HWND shellView = FindWindowEx(hwnd, nullptr, L"SHELLDLL_DefView", nullptr);
    if (shellView) {
        g_workerW = FindWindowEx(nullptr, hwnd, L"WorkerW", nullptr);
        return FALSE;
    }
    return TRUE;
}

HWND GetWorkerW() {
    HWND progman = FindWindow(L"Progman", nullptr);
    SendMessageTimeout(progman, 0x052C, 0, 0, SMTO_NORMAL, 1000, nullptr);
    EnumWindows(EnumWindowsProc, 0);
    return g_workerW;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_SIZE:
        g_renderer.Resize(LOWORD(lp), HIWORD(lp));
        return 0;
    case WM_DESTROY:
        g_running = false;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    WNDCLASSEX wc    = {};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = L"WallpopWnd";
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    if (!RegisterClassEx(&wc)) return -1;

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    HWND workerW = GetWorkerW();
    if (!workerW) {
        MessageBox(nullptr, L"Could not find WorkerW window.", L"Error", MB_ICONERROR);
        return -1;
    }

    g_hwnd = CreateWindowEx(
        0,
        L"WallpopWnd", L"Wallpop",
        WS_CHILD | WS_VISIBLE,
        0, 0, screenW, screenH,
        workerW, nullptr, hInstance, nullptr
    );
    if (!g_hwnd) return -1;

    if (!g_renderer.Init(g_hwnd, (UINT)screenW, (UINT)screenH)) {
        MessageBox(nullptr, L"Direct2D init failed.", L"Error", MB_ICONERROR);
        return -1;
    }

    ShowWindow(g_hwnd, SW_SHOW);
    UpdateWindow(g_hwnd);
    g_lastTick = GetTickCount64();

    MSG msg = {};
    while (g_running) {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) { g_running = false; break; }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        if (!g_running) break;

        ULONGLONG now     = GetTickCount64();
        ULONGLONG elapsed = now - g_lastTick;

        if (elapsed >= FRAME_MS) {
            float deltaTime = (float)elapsed / 1000.0f;
            g_lastTick = now;
            g_renderer.Render(deltaTime);
        } else {
            Sleep((DWORD)(FRAME_MS - elapsed));
        }
    }

    g_renderer.Shutdown();
    DestroyWindow(g_hwnd);
    UnregisterClass(L"WallpopWnd", hInstance);
    return 0;
}