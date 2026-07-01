#pragma once
// =====================================================================
//  skid.wtf external - FiveM Cheat Offsets (build b3258)
// =====================================================================
#include <cstdint>
#include <Windows.h>

namespace offset
{
    constexpr auto World            = 0x25B14B0;
    constexpr auto ViewPort         = 0x201DBA0;
    constexpr auto ReplayInterface  = 0x1FBD4F0;
    constexpr auto Camera           = 0x201E7D0;
    constexpr auto pointer_to_handle= 0x1639CE8;
    constexpr auto triggerbot       = 0x202C8D0;
    constexpr auto g_bonemask       = 0x79EED4;
    constexpr auto requestRagdoll   = 0x11AECD0;
    constexpr auto handleBullet     = 0x101A5F4;
    constexpr auto bulletfunc       = 0x1044404;

    // Ped pointers
    constexpr auto m_pBoneList      = 0x410;
    constexpr auto m_pInfo          = 0x10A8;
    constexpr auto m_pWeaponManager = 0x10B8;

    // Ped fields
    constexpr auto m_bMatrix        = 0x60;
    constexpr auto m_vecPosition    = 0x90;
    constexpr auto m_bGodMode       = 0x189;
    constexpr auto m_flHealth       = 0x280;
    constexpr auto m_flHealthMax    = 0x284;
    constexpr auto m_vecVelocity    = 0x300;
    constexpr auto m_bPedTask       = 0x144B;
    constexpr auto m_flArmor        = 0x150C;
    constexpr auto Angles3thPerson  = 0x3D0;
    constexpr auto navigation       = 0x30;
    constexpr auto realpos          = 0x50;
    constexpr auto freeze           = 0x2E;
    constexpr auto PedPos           = 0x90;

    // Weapon (WeaponManager + 0x20)
    constexpr auto m_flSpread       = 0x74;
    constexpr auto m_flRecoil       = 0x2F4;
}

// Bone hash IDs
enum class EBone : int {
    Head         = 0x796E,
    Neck         = 0x9995,
    Chest        = 0x5AF3,
    Pelvis       = 0x2E28,
    LeftHand     = 0xDEAD,
    RightHand    = 0xDEAF,
    LeftUpperArm = 0xA99E,
    RightUpperArm= 0x9D4D,
    LeftLowerArm = 0x6F06,
    RightLowerArm= 0xF2B6,
    LeftUpperLeg = 0xE39F,
    RightUpperLeg= 0xCA72,
    LeftLowerLeg = 0xB3FE,
    RightLowerLeg= 0x9262,
    LeftFoot     = 0xCC4D,
    RightFoot    = 0x3779,
};

struct BonePair { EBone a, b; };
static constexpr BonePair g_skeleton_pairs[] = {
    {EBone::Pelvis, EBone::Chest},
    {EBone::Chest,  EBone::Neck},
    {EBone::Neck,   EBone::Head},
    {EBone::Chest,  EBone::LeftUpperArm},
    {EBone::LeftUpperArm, EBone::LeftLowerArm},
    {EBone::LeftLowerArm, EBone::LeftHand},
    {EBone::Chest,  EBone::RightUpperArm},
    {EBone::RightUpperArm, EBone::RightLowerArm},
    {EBone::RightLowerArm, EBone::RightHand},
    {EBone::Pelvis, EBone::LeftUpperLeg},
    {EBone::LeftUpperLeg, EBone::LeftLowerLeg},
    {EBone::LeftLowerLeg, EBone::LeftFoot},
    {EBone::Pelvis, EBone::RightUpperLeg},
    {EBone::RightUpperLeg, EBone::RightLowerLeg},
    {EBone::RightLowerLeg, EBone::RightFoot},
};
static constexpr int g_skeleton_pair_count = (int)(sizeof(g_skeleton_pairs) / sizeof(g_skeleton_pairs[0]));
