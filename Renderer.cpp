#include "Renderer.h"
#include <d2d1helper.h>

bool Renderer::Init(HWND hwnd, UINT width, UINT height) {
    width_   = (float)width;
    height_  = (float)height;
    circleX_ = width_ / 2.0f;
    circleY_ = height_ / 2.0f;

    HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &pFactory_);
    if (FAILED(hr)) return false;

    hr = pFactory_->CreateHwndRenderTarget(
        D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(hwnd, D2D1::SizeU(width, height)),
        &pRT_
    );
    if (FAILED(hr)) return false;

    hr = pRT_->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::CornflowerBlue), &pBrush_);
    return SUCCEEDED(hr);
}

void Renderer::Render(float deltaTime) {
    if (!pRT_) return;

    circleX_ += velX_ * deltaTime;
    circleY_ += velY_ * deltaTime;

    const float radius = 40.0f;
    if (circleX_ - radius < 0)        { circleX_ = radius;           velX_ =  fabsf(velX_); }
    if (circleX_ + radius > width_)   { circleX_ = width_ - radius;  velX_ = -fabsf(velX_); }
    if (circleY_ - radius < 0)        { circleY_ = radius;           velY_ =  fabsf(velY_); }
    if (circleY_ + radius > height_)  { circleY_ = height_- radius;  velY_ = -fabsf(velY_); }

    pRT_->BeginDraw();
    pRT_->Clear(D2D1::ColorF(0.05f, 0.05f, 0.1f));

    pBrush_->SetColor(D2D1::ColorF(D2D1::ColorF::CornflowerBlue));
    pRT_->FillEllipse(
        D2D1::Ellipse(D2D1::Point2F(circleX_, circleY_), radius, radius),
        pBrush_
    );

    pBrush_->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.04f));
    for (float x = 0; x < width_; x += 80.0f)
        pRT_->DrawLine(D2D1::Point2F(x, 0), D2D1::Point2F(x, height_), pBrush_, 1.0f);
    for (float y = 0; y < height_; y += 80.0f)
        pRT_->DrawLine(D2D1::Point2F(0, y), D2D1::Point2F(width_, y), pBrush_, 1.0f);

    HRESULT hr = pRT_->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        Shutdown();
    }
}

void Renderer::Resize(UINT width, UINT height) {
    width_  = (float)width;
    height_ = (float)height;
    if (pRT_) pRT_->Resize(D2D1::SizeU(width, height));
}

void Renderer::Shutdown() {
    if (pBrush_)   { pBrush_->Release();   pBrush_   = nullptr; }
    if (pRT_)      { pRT_->Release();      pRT_      = nullptr; }
    if (pFactory_) { pFactory_->Release(); pFactory_ = nullptr; }
}