#pragma once
#include <cstdlib>
#include "entities.h"
#include "imgui.h"

struct SilentAimCfg {
    bool   enabled    = false;
    float  fov        = 10.f;
    float  missChance = 0.f;
    int    bone       = 0;       // 0=Head 1=Neck 2=Chest 3=Pelvis
    int    keyVK      = VK_RBUTTON;
    bool   drawFov    = true;
    ImVec4 fovCol     = {1,1,1,0.35f};
};

static EBone BoneFromIdx(int i) {
    switch(i){case 1: return EBone::Neck; case 2: return EBone::Chest; case 3: return EBone::Pelvis;}
    return EBone::Head;
}

namespace sa {
    inline uintptr_t bulletAddr = 0;

    inline int FindTarget(const Player* p, int cnt, const SilentAimCfg& c, float W, float H, uintptr_t vp) {
        float best = FLT_MAX; int bi = -1;
        float cx = W*0.5f, cy = H*0.5f;
        float fovPx = (c.fov/180.f)*W;
        for (int i = 0; i < cnt; i++) {
            if (!p[i].IsValid() || !p[i].IsAlive()) continue;
            Vec3 bp = p[i].GetBone(BoneFromIdx(c.bone));
            ImVec2 sc;
            if (!WorldToScreen(bp, sc, W, H, vp)) continue;
            float d = sqrtf((sc.x-cx)*(sc.x-cx)+(sc.y-cy)*(sc.y-cy));
            if (d > fovPx) continue;
            if (d < best) { best=d; bi=i; }
        }
        return bi;
    }

    inline bool ShouldHit(float mc) {
        if (mc<=0.f) return true;
        if (mc>=100.f) return false;
        return (rand()%100) >= (int)mc;
    }

    inline void Update(const Player* p, int cnt, const SilentAimCfg& c, float W, float H, uintptr_t vp) {
        if (!c.enabled) return;
        if (!(GetAsyncKeyState(c.keyVK)&0x8000)) return;
        int bi = FindTarget(p, cnt, c, W, H, vp);
        if (bi < 0) return;
        if (!ShouldHit(c.missChance)) return;
        Vec3 t = p[bi].GetBone(BoneFromIdx(c.bone));
        if (!bulletAddr) bulletAddr = g_mem.Read<uintptr_t>(g_mem.base + offset::bulletfunc);
        if (bulletAddr) g_mem.Write<Vec3>(bulletAddr + 0x10, t);
    }

    inline void DrawFOV(ImDrawList* dl, const SilentAimCfg& c, float W, float H) {
        if (!c.enabled || !c.drawFov) return;
        float r = (c.fov/180.f)*W;
        ImU32 col = ImGui::ColorConvertFloat4ToU32(c.fovCol);
        dl->AddCircle({W*0.5f, H*0.5f}, r, col, 80, 1.5f);
    }
}
