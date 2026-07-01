#pragma once
// ============================================================
//  overlay.h  –  Transparent DX11 overlay (ESP + FOV circle)
//  Attaches to the FiveM window via SetWindowPos / WS_EX_LAYERED
// ============================================================
#include <Windows.h>
#include <d3d11.h>
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include "cheat/cheat_state.h"
#include "cheat/esp.h"
#include "cheat/silentaim.h"
#include "cheat/entities.h"
#include "cheat/memory.h"

namespace overlay {

    inline HWND                    g_hwnd    = nullptr;
    inline HWND                    g_target  = nullptr; // FiveM window
    inline ID3D11Device*           g_dev     = nullptr;
    inline ID3D11DeviceContext*    g_ctx     = nullptr;
    inline IDXGISwapChain*         g_swap    = nullptr;
    inline ID3D11RenderTargetView* g_rtv     = nullptr;

    // Players cache
    static Player   s_players[64];
    static int      s_playerCount = 0;
    static DWORD    s_lastUpdate  = 0;

    // ── Win32 helpers ─────────────────────────────────────────
    inline bool FindTarget() {
        // Look for FiveM game window (class "grcWindow" or "FIVEM_GAME")
        g_target = FindWindowA("grcWindow", nullptr);
        if (!g_target) g_target = FindWindowA(nullptr, "FiveM");
        return g_target != nullptr;
    }

    inline void SyncToGame() {
        if (!g_target || !g_hwnd) return;
        RECT r{};
        GetWindowRect(g_target, &r);
        SetWindowPos(g_hwnd, HWND_TOPMOST,
            r.left, r.top,
            r.right - r.left, r.bottom - r.top,
            SWP_NOACTIVATE);
    }

    // ── D3D11 create/cleanup ──────────────────────────────────
    inline bool CreateDevice(HWND hwnd) {
        DXGI_SWAP_CHAIN_DESC sd{};
        sd.BufferCount        = 2;
        sd.BufferDesc.Format  = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.BufferUsage        = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.OutputWindow       = hwnd;
        sd.SampleDesc.Count   = 1;
        sd.Windowed           = TRUE;
        sd.SwapEffect         = DXGI_SWAP_EFFECT_DISCARD;

        D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;
        HRESULT hr = D3D11CreateDeviceAndSwapChain(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
            0, &fl, 1, D3D11_SDK_VERSION,
            &sd, &g_swap, &g_dev, nullptr, &g_ctx);
        if (FAILED(hr)) return false;

        ID3D11Texture2D* back = nullptr;
        g_swap->GetBuffer(0, IID_PPV_ARGS(&back));
        g_dev->CreateRenderTargetView(back, nullptr, &g_rtv);
        back->Release();
        return true;
    }

    inline void CleanupDevice() {
        if (g_rtv)  { g_rtv->Release();  g_rtv  = nullptr; }
        if (g_swap) { g_swap->Release(); g_swap = nullptr; }
        if (g_ctx)  { g_ctx->Release();  g_ctx  = nullptr; }
        if (g_dev)  { g_dev->Release();  g_dev  = nullptr; }
    }

} // namespace overlay
