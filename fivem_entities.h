#pragma once
#include <cmath>
#include <string>
#include "imgui.h"
#include "fivem_offsets.h"
#include "memory.h"

// =====================================================================
//  Math helpers
// =====================================================================
struct Vec3
{
    float x = 0.f, y = 0.f, z = 0.f;

    Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    Vec3 operator+(const Vec3& o) const { return { x + o.x, y + o.y, z + o.z }; }
    Vec3 operator*(float s)       const { return { x * s,   y * s,   z * s   }; }

    float Length()  const { return sqrtf(x * x + y * y + z * z); }
    float Length2D()const { return sqrtf(x * x + y * y); }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Matrix4x4 { float m[4][4]; };

// =====================================================================
//  ViewPort / Camera world→screen
// =====================================================================
struct ViewPort
{
    // Address stored at offset::ViewPort in the GTA module
    uintptr_t addr = 0;

    // The actual view-proj matrix lives at ViewPort base
    // We compute world→screen manually via the projection matrix
    bool WorldToScreen(const Vec3& world, ImVec2& screen, float scrW, float scrH) const
    {
        // GTA stores a standard 4x4 right-handed proj matrix at the viewport ptr
        // Layout: [row][col]
        Matrix4x4 mat = g_mem.Read<Matrix4x4>(addr);

        float _x = world.x * mat.m[0][0] + world.y * mat.m[1][0] + world.z * mat.m[2][0] + mat.m[3][0];
        float _y = world.x * mat.m[0][1] + world.y * mat.m[1][1] + world.z * mat.m[2][1] + mat.m[3][1];
        float _w = world.x * mat.m[0][3] + world.y * mat.m[1][3] + world.z * mat.m[2][3] + mat.m[3][3];

        if (_w < 0.001f) return false;

        float inv = 1.f / _w;
        screen.x = (scrW * 0.5f) + (scrW * 0.5f) * _x * inv;
        screen.y = (scrH * 0.5f) - (scrH * 0.5f) * _y * inv;
        return true;
    }
};

// =====================================================================
//  Player / Ped entity
// =====================================================================
struct Player
{
    uintptr_t addr = 0;       // CPed address
    uintptr_t boneListAddr = 0;

    // ---- basic info ----
    Vec3   position{};
    float  health    = 0.f;
    float  maxHealth = 0.f;
    float  armor     = 0.f;

    // ---- screen space (filled by renderer) ----
    ImVec2 screenHead{};
    ImVec2 screenFeet{};
    float  distance2d = 0.f;
    bool   visible    = false;

    // ---- bone screen positions ----
    ImVec2 boneScreen[20]{};  // indexed by bone slot 0..19

    bool IsValid()    const { return addr != 0; }
    bool IsAlive()    const { return health > 0.f; }
    float HealthPct() const { return (maxHealth > 0.f) ? (health / maxHealth) : 0.f; }

    void Read()
    {
        if (!addr) return;
        position  = g_mem.Read<Vec3>(addr + offset::m_vecPosition);
        health    = g_mem.Read<float>(addr + offset::m_flHealth);
        maxHealth = g_mem.Read<float>(addr + offset::m_flHealthMax);
        armor     = g_mem.Read<float>(addr + offset::m_flArmor);
        boneListAddr = g_mem.Read<uintptr_t>(addr + offset::m_pBoneList);
    }

    Vec3 GetBonePosition(EBone bone) const
    {
        if (!boneListAddr) return position;
        // Walk bone list – GTA bone matrix: [boneID -> 4x4 matrix]
        // The bone position is at offset 4*4 bytes per bone, column-major
        // We use a simpler approach: search bone by hash
        // Bone structure in GTA: [hash(4), padding(4), matrix(64)]
        const int MAX_BONES = 300;
        for (int i = 0; i < MAX_BONES; i++)
        {
            uintptr_t entry = boneListAddr + i * 0x20; // each slot = 32 bytes (simplified)
            int hash = g_mem.Read<int>(entry);
            if (hash == (int)bone)
            {
                // position is at +0x10 in the compact bone entry
                return g_mem.Read<Vec3>(entry + 0x10);
            }
        }
        return position;
    }
};

// =====================================================================
//  World – iterates the ped pool
// =====================================================================
namespace fivem
{
    inline uintptr_t GetWorldAddr()
    {
        uintptr_t ptr = g_mem.Read<uintptr_t>(g_mem.baseAddr + offset::World);
        return ptr;
    }

    // Read up to `maxCount` peds from the replay-interface ped array
    // Returns number of valid peds found
    inline int GetPlayers(Player* out, int maxCount)
    {
        uintptr_t replayIface = g_mem.Read<uintptr_t>(g_mem.baseAddr + offset::ReplayInterface);
        if (!replayIface) return 0;

        // PedInterface ptr is at replayIface + 0x18
        uintptr_t pedInterface = g_mem.Read<uintptr_t>(replayIface + 0x18);
        if (!pedInterface) return 0;

        // Ped array base + count
        uintptr_t pedArr   = g_mem.Read<uintptr_t>(pedInterface + 0x100);
        int       pedCount = g_mem.Read<int>       (pedInterface + 0x108);

        pedCount = min(pedCount, maxCount);
        int found = 0;

        for (int i = 0; i < pedCount; i++)
        {
            uintptr_t pedPtr = g_mem.Read<uintptr_t>(pedArr + i * 0x10);
            if (!pedPtr) continue;

            float hp = g_mem.Read<float>(pedPtr + offset::m_flHealth);
            if (hp <= 0.f) continue;

            out[found].addr = pedPtr;
            out[found].Read();
            found++;
        }
        return found;
    }

    inline ViewPort GetViewPort()
    {
        ViewPort vp;
        vp.addr = g_mem.Read<uintptr_t>(g_mem.baseAddr + offset::ViewPort);
        return vp;
    }
}
