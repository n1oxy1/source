#pragma once
#include "imgui.h"
#include "imgui_internal.h"
#include "fivem_entities.h"
#include "fivem_silentaim.h"
#include <string>
#include <cmath>

// =====================================================================
//  ESP Settings
// =====================================================================
struct EspSettings
{
    // Enable / disable whole ESP
    bool enabled        = true;

    // Per-feature toggles
    bool showBox        = true;
    bool showSkeleton   = true;
    bool showName       = true;
    bool showHealthBar  = true;
    bool showTracer     = false;
    bool showArmor      = false;
    bool showDistance   = false;

    // Box style: 0=full 2D box, 1=corner box
    int  boxStyle       = 0;

    // Colors
    ImVec4 boxColor      = { 1.f, 1.f, 1.f, 0.9f };
    ImVec4 boxColorDead  = { 0.5f, 0.5f, 0.5f, 0.6f };
    ImVec4 skeletonColor = { 0.0f, 0.8f, 1.0f, 0.85f };
    ImVec4 nameColor     = { 1.f, 1.f, 1.f, 1.f };
    ImVec4 tracerColor   = { 1.f, 0.8f, 0.f, 0.8f };

    float  skeletonThick = 1.5f;
    float  boxThick      = 1.5f;
};

// =====================================================================
//  ESP Renderer
// =====================================================================
namespace esprenderer
{
    // Helper: lerp color from red→green based on pct [0..1]
    static inline ImU32 HealthColor(float pct)
    {
        float r = ImLerp(1.f, 0.f, pct);
        float g = ImLerp(0.f, 1.f, pct);
        return IM_COL32(int(r * 255), int(g * 255), 0, 220);
    }

    // ----------------------------------------------------------------
    //  Draw a 2D bounding box around a player
    // ----------------------------------------------------------------
    static void DrawBox(
        ImDrawList*       dl,
        const ImVec2&     head,
        const ImVec2&     feet,
        const EspSettings& cfg)
    {
        float playerH = feet.y - head.y;
        if (playerH <= 0.f) return;

        float playerW = playerH * 0.45f; // rough aspect
        ImVec2 tl(head.x - playerW * 0.5f, head.y);
        ImVec2 br(head.x + playerW * 0.5f, feet.y);

        ImU32 col    = ImGui::ColorConvertFloat4ToU32(cfg.boxColor);
        ImU32 shadow = IM_COL32(0, 0, 0, 120);

        if (cfg.boxStyle == 0)
        {
            // Full box + shadow outline
            dl->AddRect(tl - ImVec2(1, 1), br + ImVec2(1, 1), shadow, 0.f, 0, cfg.boxThick + 1.f);
            dl->AddRect(tl, br, col, 0.f, 0, cfg.boxThick);
        }
        else
        {
            // Corner box
            float cw = (br.x - tl.x) * 0.25f;
            float ch = (br.y - tl.y) * 0.25f;

            // Corners: TL, TR, BL, BR
            // Top-left
            dl->AddLine(tl, tl + ImVec2(cw, 0), col, cfg.boxThick);
            dl->AddLine(tl, tl + ImVec2(0, ch), col, cfg.boxThick);
            // Top-right
            dl->AddLine(ImVec2(br.x, tl.y), ImVec2(br.x - cw, tl.y), col, cfg.boxThick);
            dl->AddLine(ImVec2(br.x, tl.y), ImVec2(br.x, tl.y + ch), col, cfg.boxThick);
            // Bottom-left
            dl->AddLine(ImVec2(tl.x, br.y), ImVec2(tl.x + cw, br.y), col, cfg.boxThick);
            dl->AddLine(ImVec2(tl.x, br.y), ImVec2(tl.x, br.y - ch), col, cfg.boxThick);
            // Bottom-right
            dl->AddLine(br, br - ImVec2(cw, 0), col, cfg.boxThick);
            dl->AddLine(br, br - ImVec2(0, ch), col, cfg.boxThick);
        }
    }

    // ----------------------------------------------------------------
    //  Draw health bar (left side of box)
    // ----------------------------------------------------------------
    static void DrawHealthBar(
        ImDrawList*       dl,
        const ImVec2&     head,
        const ImVec2&     feet,
        float             healthPct,
        float             armorPct,
        const EspSettings& cfg)
    {
        float playerH = feet.y - head.y;
        float playerW = playerH * 0.45f;
        float x = head.x - playerW * 0.5f - 6.f;

        float barH = playerH;
        float filled = barH * healthPct;

        // Background
        dl->AddRectFilled(
            ImVec2(x - 3.f, head.y),
            ImVec2(x, feet.y),
            IM_COL32(0, 0, 0, 140)
        );

        // Health fill
        dl->AddRectFilled(
            ImVec2(x - 3.f, feet.y - filled),
            ImVec2(x, feet.y),
            HealthColor(healthPct)
        );

        // Armor bar (thin overlay on top)
        if (cfg.showArmor && armorPct > 0.f)
        {
            float af = barH * armorPct;
            dl->AddRectFilled(
                ImVec2(x - 5.f, feet.y - af),
                ImVec2(x - 4.f, feet.y),
                IM_COL32(100, 180, 255, 200)
            );
        }
    }

    // ----------------------------------------------------------------
    //  Draw player name above head
    // ----------------------------------------------------------------
    static void DrawName(
        ImDrawList*        dl,
        const ImVec2&      head,
        const char*        name,
        const EspSettings& cfg)
    {
        if (!name || !*name) return;

        ImU32 col = ImGui::ColorConvertFloat4ToU32(cfg.nameColor);
        ImVec2 sz = ImGui::CalcTextSize(name);
        ImVec2 pos(head.x - sz.x * 0.5f, head.y - sz.y - 2.f);

        // Shadow
        dl->AddText(pos + ImVec2(1, 1), IM_COL32(0, 0, 0, 200), name);
        dl->AddText(pos, col, name);
    }

    // ----------------------------------------------------------------
    //  Draw tracer (line from screen-bottom to player feet)
    // ----------------------------------------------------------------
    static void DrawTracer(
        ImDrawList*        dl,
        const ImVec2&      feet,
        float              scrW,
        float              scrH,
        const EspSettings& cfg)
    {
        ImVec2 origin(scrW * 0.5f, scrH);
        ImU32  col = ImGui::ColorConvertFloat4ToU32(cfg.tracerColor);

        // Faint shadow
        dl->AddLine(origin + ImVec2(1, 1), feet + ImVec2(1, 1), IM_COL32(0, 0, 0, 100), 1.f);
        dl->AddLine(origin, feet, col, 1.5f);
    }

    // ----------------------------------------------------------------
    //  Draw skeleton
    // ----------------------------------------------------------------
    static void DrawSkeleton(
        ImDrawList*          dl,
        const Player&        p,
        const ViewPort&      vp,
        float                scrW,
        float                scrH,
        const EspSettings&   cfg)
    {
        ImU32 col    = ImGui::ColorConvertFloat4ToU32(cfg.skeletonColor);
        ImU32 shadow = IM_COL32(0, 0, 0, 120);

        for (int i = 0; i < g_skeleton_pair_count; i++)
        {
            const BonePair& bp = g_skeleton_pairs[i];

            Vec3   posA = p.GetBonePosition(bp.a);
            Vec3   posB = p.GetBonePosition(bp.b);
            ImVec2 scrA, scrB;

            if (!vp.WorldToScreen(posA, scrA, scrW, scrH)) continue;
            if (!vp.WorldToScreen(posB, scrB, scrW, scrH)) continue;

            // Shadow
            dl->AddLine(scrA + ImVec2(1, 1), scrB + ImVec2(1, 1), shadow, cfg.skeletonThick + 1.f);
            // Bone line
            dl->AddLine(scrA, scrB, col, cfg.skeletonThick);
        }
    }

    // ----------------------------------------------------------------
    //  Draw distance text below feet
    // ----------------------------------------------------------------
    static void DrawDistance(
        ImDrawList*        dl,
        const ImVec2&      feet,
        float              dist,
        const EspSettings& cfg)
    {
        char buf[32];
        snprintf(buf, sizeof(buf), "%.0fm", dist);

        ImVec2 sz  = ImGui::CalcTextSize(buf);
        ImVec2 pos(feet.x - sz.x * 0.5f, feet.y + 2.f);

        dl->AddText(pos + ImVec2(1, 1), IM_COL32(0, 0, 0, 200), buf);
        dl->AddText(pos, IM_COL32(200, 200, 200, 220), buf);
    }

    // ----------------------------------------------------------------
    //  Main per-player ESP draw call
    // ----------------------------------------------------------------
    static void DrawPlayer(
        ImDrawList*        dl,
        const Player&      p,
        const char*        name,
        const ViewPort&    vp,
        float              scrW,
        float              scrH,
        const EspSettings& cfg)
    {
        if (!cfg.enabled) return;
        if (!p.IsValid())  return;

        // Head & feet projection
        Vec3 headPos = p.GetBonePosition(EBone::Head);
        // Feet: position is at ground level
        Vec3 feetPos = p.position;

        ImVec2 scrHead, scrFeet;
        if (!vp.WorldToScreen(headPos, scrHead, scrW, scrH)) return;
        if (!vp.WorldToScreen(feetPos, scrFeet, scrW, scrH)) return;

        float playerH = scrFeet.y - scrHead.y;
        if (playerH < 5.f) return; // too small, skip

        // ---- Box ----
        if (cfg.showBox)
            DrawBox(dl, scrHead, scrFeet, cfg);

        // ---- Health bar ----
        if (cfg.showHealthBar)
            DrawHealthBar(dl, scrHead, scrFeet, p.HealthPct(), 
                          (p.armor / 100.f), cfg);

        // ---- Name ----
        if (cfg.showName)
            DrawName(dl, scrHead, name, cfg);

        // ---- Tracer ----
        if (cfg.showTracer)
            DrawTracer(dl, scrFeet, scrW, scrH, cfg);

        // ---- Skeleton ----
        if (cfg.showSkeleton)
            DrawSkeleton(dl, p, vp, scrW, scrH, cfg);

        // ---- Distance ----
        if (cfg.showDistance)
            DrawDistance(dl, scrFeet, p.distance2d, cfg);
    }

    // ----------------------------------------------------------------
    //  Draw all players
    // ----------------------------------------------------------------
    static void DrawAll(
        ImDrawList*        dl,
        const Player*      players,
        int                count,
        const ViewPort&    vp,
        float              scrW,
        float              scrH,
        const EspSettings& cfg)
    {
        for (int i = 0; i < count; i++)
        {
            char name[64];
            snprintf(name, sizeof(name), "Player %d", i + 1);
            DrawPlayer(dl, players[i], name, vp, scrW, scrH, cfg);
        }
    }
}
