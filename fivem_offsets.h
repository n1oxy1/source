#pragma once
#include <cstdint>
#include <Windows.h>

// =====================================================================
//  FiveM External - Offsets (build b3258)
//  Memory layout and function typedefs
// =====================================================================

namespace offset
{
    // Base pointers
    constexpr auto World            = 0x25B14B0;
    constexpr auto ViewPort         = 0x201DBA0;
    constexpr auto ReplayInterface  = 0x1FBD4F0;
    constexpr auto Camera           = 0x201E7D0;
    constexpr auto pointer_to_handle= 0x1639CE8;
    constexpr auto triggerbot       = 0x202C8D0;
    constexpr auto g_bonemask       = 0x79EED4;

    // Function addresses
    constexpr auto requestRagdoll   = 0x11AECD0;
    constexpr auto handleBullet     = 0x101A5F4;
    constexpr auto bulletfunc       = 0x1044404;

    // ---- Ped pointers ------------------------------------------------
    constexpr auto m_pBoneList      = 0x410;
    constexpr auto m_pInfo          = 0x10A8;   // PlayerInfo
    constexpr auto m_pWeaponManager = 0x10B8;   // WeaponManager

    // ---- Ped view / state --------------------------------------------
    constexpr auto m_bMatrix        = 0x60;     // BonesMatrix
    constexpr auto m_vecPosition    = 0x90;     // Position (Vec3)
    constexpr auto m_bGodMode       = 0x189;    // GodMode bool
    constexpr auto m_flHealth       = 0x280;    // Current Health (float)
    constexpr auto m_flHealthMax    = 0x284;    // Max Health (float)
    constexpr auto m_vecVelocity    = 0x300;    // Velocity (Vec3)
    constexpr auto m_bPedTask       = 0x144B;
    constexpr auto m_flArmor        = 0x150C;   // Armor (float)

    constexpr auto Angles3thPerson  = 0x3D0;    // Camera Angles
    constexpr auto navigation       = 0x30;
    constexpr auto realpos          = 0x50;
    constexpr auto freeze           = 0x2E;     // Freeze Player
    constexpr auto PedPos           = 0x90;     // Current Pos

    // ---- Weapon (WeaponManager + 0x20) --------------------------------
    constexpr auto m_flSpread       = 0x74;
    constexpr auto m_flRecoil       = 0x2F4;
}

// =====================================================================
//  Bone IDs (GTA/FiveM standard)
// =====================================================================
enum class EBone : int
{
    Head        = 0x796E,   // SKEL_Head
    Neck        = 0x9995,   // SKEL_Neck_1
    Chest       = 0x5AF3,   // SKEL_Spine2 (upper chest)
    Pelvis      = 0x2E28,   // SKEL_Pelvis
    LeftFoot    = 0xCC4D,
    RightFoot   = 0x3779,
    LeftHand    = 0xDEAD,
    RightHand   = 0xDEAF,
    LeftUpperArm= 0xA99E,
    RightUpperArm=0x9D4D,
    LeftLowerArm= 0x6F06,
    RightLowerArm=0xF2B6,
    LeftUpperLeg= 0xE39F,
    RightUpperLeg=0xCA72,
    LeftLowerLeg= 0xB3FE,
    RightLowerLeg=0x9262,
};

// =====================================================================
//  Skeleton connections for drawing (bone-pair indices)
// =====================================================================
struct BonePair { EBone a, b; };

static constexpr BonePair g_skeleton_pairs[] =
{
    // Spine
    { EBone::Pelvis,        EBone::Chest        },
    { EBone::Chest,         EBone::Neck         },
    { EBone::Neck,          EBone::Head         },
    // Left arm
    { EBone::Chest,         EBone::LeftUpperArm },
    { EBone::LeftUpperArm,  EBone::LeftLowerArm },
    { EBone::LeftLowerArm,  EBone::LeftHand     },
    // Right arm
    { EBone::Chest,         EBone::RightUpperArm},
    { EBone::RightUpperArm, EBone::RightLowerArm},
    { EBone::RightLowerArm, EBone::RightHand    },
    // Left leg
    { EBone::Pelvis,        EBone::LeftUpperLeg },
    { EBone::LeftUpperLeg,  EBone::LeftLowerLeg },
    { EBone::LeftLowerLeg,  EBone::LeftFoot     },
    // Right leg
    { EBone::Pelvis,        EBone::RightUpperLeg},
    { EBone::RightUpperLeg, EBone::RightLowerLeg},
    { EBone::RightLowerLeg, EBone::RightFoot    },
};
static constexpr int g_skeleton_pair_count = sizeof(g_skeleton_pairs) / sizeof(g_skeleton_pairs[0]);
