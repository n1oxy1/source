#pragma once
// ============================================================
//  loader.h  –  Loader / splash screen (ImGui window)
//  Shown while the console_anim thread is running
// ============================================================
#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui.h"
#include "imgui_internal.h"
#include "console_anim.h"
#include <cmath>

namespace loader {

    // State
    inline float   g_alpha     = 0.f;
    inline float   g_progress  = 0.f;
    inline bool    g_finished  = false;

    static ImU32 Lerp4(ImU32 a, ImU32 b, float t) {
        int ar=(a>>0)&0xFF, ag=(a>>8)&0xFF, ab=(a>>16)&0xFF, aa=(a>>24)&0xFF;
        int br=(b>>0)&0xFF, bg=(b>>8)&0xFF, bb=(b>>16)&0xFF, ba=(b>>24)&0xFF;
        return IM_COL32(
            (int)(ar+(br-ar)*t),(int)(ag+(bg-ag)*t),
            (int)(ab+(bb-ab)*t),(int)(aa+(ba-aa)*t));
    }

    // Call every frame; returns true once loader is done
    inline bool Draw(float W, float H) {
        if (g_finished) return true;

        float dt = ImGui::GetIO().DeltaTime;

        // Fade in
        g_alpha = ImLerp(g_alpha, 1.f, dt * 4.f);

        // Progress bar based on console anim state
        float target = 0.f;
        if (console_anim::g_ready) target = 0.6f;
        if (console_anim::g_done)  target = 1.f;
        g_progress = ImLerp(g_progress, target, dt * 2.5f);

        ImDrawList* dl = ImGui::GetForegroundDrawList();

        // Full-screen dark background
        dl->AddRectFilled({0,0},{W,H}, IM_COL32(8,8,12, (int)(g_alpha*240)));

        // Centered box
        float bw=380, bh=180;
        ImVec2 bmin((W-bw)*0.5f,(H-bh)*0.5f), bmax(bmin.x+bw,bmin.y+bh);

        // Box background
        dl->AddRectFilled(bmin, bmax, IM_COL32(15,15,22,(int)(g_alpha*245)), 12.f);
        dl->AddRect      (bmin, bmax, IM_COL32(200,0,0,(int)(g_alpha*180)), 12.f, 0, 1.5f);

        // Title   "skid.wtf external"
        ImGui::PushFont(ImGui::GetIO().Fonts->Fonts.Size > 1
            ? ImGui::GetIO().Fonts->Fonts[1] : ImGui::GetIO().Fonts->Fonts[0]);
        const char* title = "skid.wtf external";
        ImVec2 tsz = ImGui::CalcTextSize(title);
        dl->AddText({bmin.x+(bw-tsz.x)*0.5f, bmin.y+20},
            IM_COL32(220,40,40,(int)(g_alpha*255)), title);
        ImGui::PopFont();

        // Sub-title  "FiveM"
        ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
        const char* sub = "FiveM External";
        ImVec2 ssz = ImGui::CalcTextSize(sub);
        dl->AddText({bmin.x+(bw-ssz.x)*0.5f, bmin.y+50},
            IM_COL32(160,160,160,(int)(g_alpha*200)), sub);
        ImGui::PopFont();

        // Status text
        ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
        const char* status =
            console_anim::g_done  ? "Injected!" :
            console_anim::g_ready ? "Injecting..." :
                                    "Searching FiveM...";
        ImVec2 stssz = ImGui::CalcTextSize(status);
        dl->AddText({bmin.x+(bw-stssz.x)*0.5f, bmin.y+78},
            IM_COL32(200,200,200,(int)(g_alpha*200)), status);
        ImGui::PopFont();

        // Progress bar track
        float pb_x  = bmin.x+30, pb_y = bmin.y+115;
        float pb_w  = bw-60,     pb_h = 6.f;
        dl->AddRectFilled({pb_x,pb_y},{pb_x+pb_w,pb_y+pb_h},
            IM_COL32(30,30,40,220), 3.f);

        // Progress bar fill with red gradient
        float fill = pb_w * g_progress;
        if (fill > 1.f) {
            // simple red glow
            dl->AddRectFilled({pb_x,pb_y},{pb_x+fill,pb_y+pb_h},
                IM_COL32(200,20,20,(int)(g_alpha*255)), 3.f);
        }

        // Spinner dots
        float angle_base = (float)ImGui::GetTime() * 3.f;
        for (int i = 0; i < 8; i++) {
            float a = angle_base + i * (3.14159f*2.f/8.f);
            float r = 14.f;
            ImVec2 c = {bmin.x+bw*0.5f + cosf(a)*r, bmin.y+148 + sinf(a)*r};
            float br2 = (i==0)?3.5f:2.f;
            int   alpha2 = (i==0)?255:(int)(g_alpha*80);
            dl->AddCircleFilled(c, br2, IM_COL32(200,30,30,alpha2));
        }

        // Once done, fade out and signal finish
        if (console_anim::g_done && g_progress > 0.97f) {
            static float fadeOut = 0.f;
            fadeOut += dt * 1.5f;
            if (fadeOut > 1.f) { g_finished = true; }
            // override alpha for fade-out overlay
            dl->AddRectFilled({0,0},{W,H},
                IM_COL32(0,0,0,(int)(fadeOut*220)));
        }

        return false;
    }
}
