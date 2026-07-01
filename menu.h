#pragma once
// ============================================================
//  menu.h  –  ImGui cheat menu (skid.wtf external style)
//  Uses LianFlow custom widgets
// ============================================================
#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui.h"
#include "imgui_internal.h"
// NOTE: custom_widgets.hpp is already included by main.cpp – do NOT include again here
#include "cheat/cheat_state.h"

namespace menu {

    inline bool g_open      = true;
    inline int  g_aimKeyMode = 0;  // 0=Hold, 1=Toggle

    // Tab indices
    inline int  g_tab    = 0;  // 0=ESP  1=Aimbot  2=Misc
    inline int  g_espSub = 0;

    // ── helpers ───────────────────────────────────────────────
    static const ImU32 kAccent  = IM_COL32(200, 30, 30, 255);
    static const ImU32 kAccent2 = IM_COL32(140, 20, 20, 255);

    static void BeginSection(const char* label) {
        ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
        ImGui::TextColored({0.78f, 0.12f, 0.12f, 1.f}, label);
        ImGui::PopFont();
        ImGui::Separator();
        ImGui::Spacing();
    }

    // ── draw ─────────────────────────────────────────────────
    inline void Draw() {
        if (!g_open) return;

        // toggle
        if (GetAsyncKeyState(VK_INSERT) & 1) g_open = !g_open;

        // Window flags: no title-bar, no resize, no move (we style it ourselves)
        ImGuiWindowFlags wf =
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize   |
            ImGuiWindowFlags_NoScrollbar|
            ImGuiWindowFlags_NoScrollWithMouse;

        ImGui::SetNextWindowSize({650, 420}, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(0.f);          // We draw our own bg below

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0,0});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, {0,0,0,0});

        ImGui::Begin("##skidwtf_menu", nullptr, wf);
        {
            ImVec2 p  = ImGui::GetWindowPos();
            ImVec2 sz = ImGui::GetWindowSize();
            ImDrawList* dl = ImGui::GetWindowDrawList();

            // ── Background ────────────────────────────────────
            // Dark panel
            dl->AddRectFilled(p, p+sz, IM_COL32(10,10,16,240), 10.f);
            // Left sidebar accent strip
            dl->AddRectFilled(p, p+ImVec2(4, sz.y), kAccent, 10.f, ImDrawFlags_RoundCornersLeft);
            // Top bar
            dl->AddRectFilled(p, p+ImVec2(sz.x, 40), IM_COL32(18,18,26,255), 10.f, ImDrawFlags_RoundCornersTop);
            // Border
            dl->AddRect(p, p+sz, IM_COL32(200,30,30,90), 10.f, 0, 1.5f);
            // Top separator line
            dl->AddLine(p+ImVec2(0,40), p+ImVec2(sz.x,40), IM_COL32(200,30,30,60), 1.f);

            // ── Title bar ─────────────────────────────────────
            ImGui::SetCursorPos({14, 10});
            ImGui::PushFont(ImGui::GetIO().Fonts->Fonts.Size > 1
                ? ImGui::GetIO().Fonts->Fonts[1] : ImGui::GetIO().Fonts->Fonts[0]);
            ImGui::TextColored({0.85f,0.13f,0.13f,1.f}, "skid.wtf");
            ImGui::PopFont();

            ImGui::SetCursorPos({90, 13});
            ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
            ImGui::TextColored({0.55f,0.55f,0.55f,1.f}, "external  |  FiveM");
            ImGui::PopFont();

            // [X] close
            ImGui::SetCursorPos({sz.x - 28, 8});
            ImGui::PushStyleColor(ImGuiCol_Button, {0,0,0,0});
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, {0.7f,0.1f,0.1f,0.5f});
            ImGui::PushStyleColor(ImGuiCol_ButtonActive,  {0.9f,0.1f,0.1f,0.8f});
            if (ImGui::Button("X##close", {22,22})) g_open = false;
            ImGui::PopStyleColor(3);

            // ── Tab strip ─────────────────────────────────────
            const char* tabNames[] = { "ESP", "Aimbot", "Misc" };
            ImGui::SetCursorPos({8, 48});
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {6,0});
            for (int i = 0; i < 3; i++) {
                bool active = (g_tab == i);
                if (active) ImGui::PushStyleColor(ImGuiCol_Button, {0.75f,0.1f,0.1f,1.f});
                else        ImGui::PushStyleColor(ImGuiCol_Button, {0.12f,0.12f,0.18f,1.f});
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, {0.55f,0.08f,0.08f,1.f});
                ImGui::PushStyleColor(ImGuiCol_ButtonActive,  {0.85f,0.1f,0.1f,1.f});
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.f);

                if (ImGui::Button(tabNames[i], {76, 24})) g_tab = i;

                ImGui::PopStyleVar();
                ImGui::PopStyleColor(3);
                ImGui::SameLine();
            }
            ImGui::PopStyleVar();

            // ── Content area ──────────────────────────────────
            ImGui::SetCursorPos({8, 82});
            ImGui::BeginChild("##content", {sz.x-16, sz.y-90}, false,
                ImGuiWindowFlags_NoScrollbar);

            // Shared style
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 5.f);
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,   {8,6});
            ImGui::PushStyleColor(ImGuiCol_FrameBg,        {0.08f,0.08f,0.13f,1.f});
            ImGui::PushStyleColor(ImGuiCol_SliderGrab,     {0.75f,0.1f,0.1f,1.f});
            ImGui::PushStyleColor(ImGuiCol_SliderGrabActive,{0.9f,0.15f,0.15f,1.f});
            ImGui::PushStyleColor(ImGuiCol_CheckMark,       {0.9f,0.2f,0.2f,1.f});
            ImGui::PushStyleColor(ImGuiCol_Header,         {0.6f,0.08f,0.08f,0.7f});
            ImGui::PushStyleColor(ImGuiCol_HeaderHovered,  {0.75f,0.1f,0.1f,0.8f});

            // ──────────────────── ESP TAB ─────────────────────
            if (g_tab == 0) {
                ImGui::Columns(2, "##espcols", false);
                ImGui::SetColumnWidth(0, 295);

                // Left column
                BeginSection("PLAYER ESP");
                custom::Checkbox("Enable ESP", &g_cfg.esp.enabled);
                custom::Checkbox("Box",        &g_cfg.esp.box);
                custom::Checkbox("Skeleton",   &g_cfg.esp.skeleton);
                custom::Checkbox("Name",       &g_cfg.esp.name);
                custom::Checkbox("Health Bar", &g_cfg.esp.healthBar);
                custom::Checkbox("Armor Bar",  &g_cfg.esp.armor);
                custom::Checkbox("Tracers",    &g_cfg.esp.tracer);
                custom::Checkbox("Distance",   &g_cfg.esp.distance);

                ImGui::Spacing();
                const char* boxStyles[] = {"Full", "Corner"};
                custom::Combo("Box Style", &g_cfg.esp.boxStyle, boxStyles, 2);
                custom::SliderFloat("Box Thickness",  &g_cfg.esp.boxThick, 0.5f, 4.f, "%.1f");
                custom::SliderFloat("Skel Thickness", &g_cfg.esp.skelThick,0.5f, 4.f, "%.1f");

                // Right column
                ImGui::NextColumn();
                BeginSection("COLORS");
                custom::ColorEdit4("Box Color",     &g_cfg.esp.colBox.x);
                custom::ColorEdit4("Skeleton Color",&g_cfg.esp.colSkel.x);
                custom::ColorEdit4("Name Color",    &g_cfg.esp.colName.x);
                custom::ColorEdit4("Tracer Color",  &g_cfg.esp.colTracer.x);

                ImGui::Columns(1);
            }

            // ─────────────────── AIMBOT TAB ───────────────────
            if (g_tab == 1) {
                ImGui::Columns(2, "##aimcols", false);
                ImGui::SetColumnWidth(0, 295);

                BeginSection("SILENT AIM");
                custom::Checkbox("Enable Silent Aim", &g_cfg.sa.enabled);
                custom::Checkbox("Draw FOV Circle",   &g_cfg.sa.drawFov);

                ImGui::Spacing();
                custom::SliderFloat("FOV",         &g_cfg.sa.fov,        1.f, 180.f, "%.0f deg");
                custom::SliderFloat("Miss Chance",  &g_cfg.sa.missChance, 0.f, 100.f, "%.0f %%");

                ImGui::Spacing();
                BeginSection("AIM BONE");
                const char* boneNames[] = {"Head","Neck","Chest","Pelvis"};
                custom::Combo("Target Bone", &g_cfg.sa.bone, boneNames, 4);

                ImGui::NextColumn();
                BeginSection("KEYBIND");
                custom::Keybind("Aim Key", &g_cfg.sa.keyVK, &g_aimKeyMode);
                ImGui::Spacing();
                custom::ColorEdit4("FOV Color", &g_cfg.sa.fovCol.x);

                ImGui::Columns(1);
            }

            // ─────────────────── MISC TAB ─────────────────────
            if (g_tab == 2) {
                BeginSection("MISC");
                ImGui::TextDisabled("More features coming soon...");
                ImGui::Spacing();
                ImGui::TextColored({0.55f,0.55f,0.55f,1.f}, "skid.wtf external  v1.0");
                ImGui::TextColored({0.55f,0.55f,0.55f,1.f}, "FiveM build b3258");
            }

            ImGui::PopStyleColor(6);
            ImGui::PopStyleVar(2);
            ImGui::EndChild();
        }
        ImGui::End();

        ImGui::PopStyleColor();
        ImGui::PopStyleVar(2);
    }
}
