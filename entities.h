#pragma once
#include <cmath>
#include "imgui.h"
#include "offsets.h"
#include "memory.h"

struct Vec3 {
    float x=0,y=0,z=0;
    Vec3 operator-(const Vec3& o) const { return {x-o.x,y-o.y,z-o.z}; }
    Vec3 operator+(const Vec3& o) const { return {x+o.x,y+o.y,z+o.z}; }
    float Len() const { return sqrtf(x*x+y*y+z*z); }
};
struct Matrix4x4 { float m[4][4]; };

// World-to-screen via GTA view matrix
inline bool WorldToScreen(const Vec3& world, ImVec2& out, float W, float H, uintptr_t vpAddr)
{
    if (!vpAddr) return false;
    Matrix4x4 mat = g_mem.Read<Matrix4x4>(vpAddr);
    float _x = world.x*mat.m[0][0]+world.y*mat.m[1][0]+world.z*mat.m[2][0]+mat.m[3][0];
    float _y = world.x*mat.m[0][1]+world.y*mat.m[1][1]+world.z*mat.m[2][1]+mat.m[3][1];
    float _w = world.x*mat.m[0][3]+world.y*mat.m[1][3]+world.z*mat.m[2][3]+mat.m[3][3];
    if (_w < 0.001f) return false;
    float inv = 1.f/_w;
    out.x = (W*0.5f)+(W*0.5f)*_x*inv;
    out.y = (H*0.5f)-(H*0.5f)*_y*inv;
    return true;
}

struct Player {
    uintptr_t addr     = 0;
    uintptr_t boneBase = 0;
    Vec3  pos{};
    float health    = 0.f;
    float maxHealth = 0.f;
    float armor     = 0.f;

    bool IsValid() const { return addr != 0; }
    bool IsAlive() const { return health > 0.f; }
    float HpPct()  const { return (maxHealth > 0.f) ? (health/maxHealth) : 0.f; }

    void Read() {
        if (!addr) return;
        pos       = g_mem.Read<Vec3>(addr + offset::m_vecPosition);
        health    = g_mem.Read<float>(addr + offset::m_flHealth);
        maxHealth = g_mem.Read<float>(addr + offset::m_flHealthMax);
        armor     = g_mem.Read<float>(addr + offset::m_flArmor);
        boneBase  = g_mem.Read<uintptr_t>(addr + offset::m_pBoneList);
    }

    Vec3 GetBone(EBone bone) const {
        if (!boneBase) return pos;
        for (int i = 0; i < 300; i++) {
            uintptr_t e = boneBase + i*0x20;
            if (g_mem.Read<int>(e) == (int)bone)
                return g_mem.Read<Vec3>(e + 0x10);
        }
        return pos;
    }
};

namespace world {
    inline int GetPlayers(Player* out, int max, uintptr_t baseAddr) {
        uintptr_t ri = g_mem.Read<uintptr_t>(baseAddr + offset::ReplayInterface);
        if (!ri) return 0;
        uintptr_t pi = g_mem.Read<uintptr_t>(ri + 0x18);
        if (!pi) return 0;
        uintptr_t arr = g_mem.Read<uintptr_t>(pi + 0x100);
        int cnt = g_mem.Read<int>(pi + 0x108);
        cnt = min(cnt, max);
        int found = 0;
        for (int i = 0; i < cnt; i++) {
            uintptr_t p = g_mem.Read<uintptr_t>(arr + i*0x10);
            if (!p) continue;
            float hp = g_mem.Read<float>(p + offset::m_flHealth);
            if (hp <= 0.f) continue;
            out[found].addr = p;
            out[found].Read();
            found++;
        }
        return found;
    }

    inline uintptr_t GetViewPort(uintptr_t baseAddr) {
        return g_mem.Read<uintptr_t>(baseAddr + offset::ViewPort);
    }
}
