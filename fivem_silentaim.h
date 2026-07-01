#pragma once
#include <cmath>
#include <cstdlib>
#include "fivem_entities.h"
#include "imgui.h"

// =====================================================================
//  Silent Aim Settings
// =====================================================================
struct SilentAimSettings
{
    bool   enabled       = false;
    float  fov           = 10.f;   // FOV radius in degrees
    float  missChance    = 0.f;    // % chance to miss (0-100)
    int    aimBone       = 0;      // 0=Head 1=Neck 2=Chest 3=Pelvis

    // key: 0=RMB, 1=LMB, 2=AltGr, etc. (maps to VK codes)
    int    aimKey        = VK_RBUTTON;

    bool   drawFov       = true;
    ImVec4 fovColor      = ImVec4(1.f, 1.f, 1.f, 0.4f);
};

// =====================================================================
//  Aim Bone helpers
// =====================================================================
static EBone AimBoneFromIndex(int idx)
{
    switch (idx)
    {
    case 0: return EBone::Head;
    case 1: return EBone::Neck;
    case 2: return EBone::Chest;
    case 3: return EBone::Pelvis;
    default: return EBone::Head;
    }
}

// =====================================================================
//  Silent Aim – computes best target and patches bullet direction
//
//  "Silent Aim" in GTA/FiveM works by hooking the bullet-fire function
//  and replacing the shoot-direction vector. Externally we do this by
//  writing a new target position into the bullet-packet struct that is
//  passed to the engine before it fires.
//
//  The patching is done in SilentAim::Patch() called from a background
//  thread hooked to the bullet-function via WriteProcessMemory shellcode
//  OR, as a simpler external, we redirect via a trampoline:
//
//  For this external implementation we provide:
//   - FindBestTarget()  – pick closest-to-crosshair player
//   - ShouldFire()      – respects FOV + miss-chance
//   - PatchBulletTarget()– writes corrected position to bullet struct
// =====================================================================
namespace silentaim
{
    // Forward-declared; implemented inline below
    static uintptr_t bulletfuncaddr = 0; // set to g_mem.baseAddr + offset::bulletfunc

    // -------------------------------------------------------------------
    //  Find the best aim target among the player list
    // -------------------------------------------------------------------
    inline int FindBestTarget(
        const Player*        players,
        int                  count,
        const SilentAimSettings& cfg,
        float                scrW,
        float                scrH,
        const ViewPort&      vp)
    {
        float bestScore = FLT_MAX;
        int   best      = -1;

        float cx = scrW * 0.5f;
        float cy = scrH * 0.5f;

        for (int i = 0; i < count; i++)
        {
            const Player& p = players[i];
            if (!p.IsValid() || !p.IsAlive()) continue;

            EBone bone = AimBoneFromIndex(cfg.aimBone);
            Vec3  bonePos = p.GetBonePosition(bone);

            ImVec2 screen;
            if (!vp.WorldToScreen(bonePos, screen, scrW, scrH)) continue;

            // Angle-based FOV check
            float dx = screen.x - cx;
            float dy = screen.y - cy;
            float distPx = sqrtf(dx * dx + dy * dy);

            // Convert FOV degrees to pixel radius (rough approx)
            float fovPx = (cfg.fov / 180.f) * scrW;

            if (distPx > fovPx) continue;

            if (distPx < bestScore)
            {
                bestScore = distPx;
                best      = i;
            }
        }
        return best;
    }

    // -------------------------------------------------------------------
    //  Should this shot land? (miss-chance roll)
    // -------------------------------------------------------------------
    inline bool ShouldHit(float missChancePct)
    {
        if (missChancePct <= 0.f)   return true;
        if (missChancePct >= 100.f) return false;
        return (rand() % 100) >= (int)missChancePct;
    }

    // -------------------------------------------------------------------
    //  Patch bullet target position in the GTA bullet struct
    //  GTA stores a "bullet request" buffer that gets filled before the
    //  actual shot is processed. We overwrite the target Vec3 in that
    //  buffer with our desired bone position.
    //
    //  bulletPacketAddr = read from bulletfuncaddr trampoline or from
    //                     a known static address.
    // -------------------------------------------------------------------
    inline void PatchBulletTarget(uintptr_t bulletPacketAddr, const Vec3& target)
    {
        if (!bulletPacketAddr) return;
        // Write target XYZ (12 bytes) at offset +0x10 inside the packet
        WriteProcessMemory(
            g_mem.hProcess,
            reinterpret_cast<LPVOID>(bulletPacketAddr + 0x10),
            &target,
            sizeof(Vec3),
            nullptr
        );
    }

    // -------------------------------------------------------------------
    //  Per-frame update: if key held + target found → patch bullet
    // -------------------------------------------------------------------
    inline void Update(
        const Player*            players,
        int                      count,
        const SilentAimSettings& cfg,
        float                    scrW,
        float                    scrH,
        const ViewPort&          vp)
    {
        if (!cfg.enabled) return;
        if (!(GetAsyncKeyState(cfg.aimKey) & 0x8000)) return;

        int best = FindBestTarget(players, count, cfg, scrW, scrH, vp);
        if (best < 0) return;

        if (!ShouldHit(cfg.missChance)) return;

        EBone bone = AimBoneFromIndex(cfg.aimBone);
        Vec3  target = players[best].GetBonePosition(bone);

        // Read the bullet-packet pointer from the known address
        uintptr_t bulletPacketPtr = g_mem.Read<uintptr_t>(bulletfuncaddr);
        PatchBulletTarget(bulletPacketPtr, target);
    }

    // -------------------------------------------------------------------
    //  Draw FOV circle on screen
    // -------------------------------------------------------------------
    inline void DrawFOV(
        ImDrawList*              dl,
        const SilentAimSettings& cfg,
        float                    scrW,
        float                    scrH)
    {
        if (!cfg.enabled || !cfg.drawFov) return;

        float cx  = scrW * 0.5f;
        float cy  = scrH * 0.5f;
        float fovPx = (cfg.fov / 180.f) * scrW;

        ImU32 col = ImGui::ColorConvertFloat4ToU32(cfg.fovColor);
        dl->AddCircle(ImVec2(cx, cy), fovPx, col, 64, 1.5f);
    }
}
