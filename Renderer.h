#pragma once
#include <d2d1.h>
#include <windows.h>
#pragma comment(lib, "d2d1.lib")

class Renderer {
public:
    bool Init(HWND hwnd, UINT width, UINT height);
    void Render(float deltaTime);
    void Resize(UINT width, UINT height);
    void Shutdown();

private:
    ID2D1Factory*           pFactory_   = nullptr;
    ID2D1HwndRenderTarget*  pRT_        = nullptr;
    ID2D1SolidColorBrush*   pBrush_     = nullptr;

    float circleX_  = 0.0f;
    float circleY_  = 300.0f;
    float velX_     = 200.0f;
    float velY_     = 150.0f;
    float width_    = 0.0f;
    float height_   = 0.0f;
};