#pragma once
#include "entities.h"
#include "imgui.h"

struct EspCfg {
    bool  enabled      = true;
    bool  box          = true;
    bool  skeleton     = true;
    bool  name         = true;
    bool  healthBar    = true;
    bool  tracer       = false;
    bool  armor        = false;
    bool  distance     = false;
    int   boxStyle     = 0;    // 0=full, 1=corner
    float boxThick     = 1.5f;
    float skelThick    = 1.5f;
    ImVec4 colBox      = {1,1,1,0.9f};
    ImVec4 colSkel     = {0,0.85f,1,0.85f};
    ImVec4 colName     = {1,1,1,1};
    ImVec4 colTracer   = {1,0.8f,0,0.8f};
};

namespace esp {
    static ImU32 HealthCol(float p) {
        return IM_COL32((int)((1-p)*255),(int)(p*255),0,220);
    }

    static void Box(ImDrawList* dl, ImVec2 head, ImVec2 feet, const EspCfg& c) {
        float h = feet.y-head.y; if(h<4) return;
        float w = h*0.45f;
        ImVec2 tl(head.x-w*0.5f, head.y), br(head.x+w*0.5f, feet.y);
        ImU32 col = ImGui::ColorConvertFloat4ToU32(c.colBox);
        ImU32 shd = IM_COL32(0,0,0,110);
        if (c.boxStyle == 0) {
            dl->AddRect(tl-ImVec2(1,1), br+ImVec2(1,1), shd, 0, 0, c.boxThick+1);
            dl->AddRect(tl, br, col, 0, 0, c.boxThick);
        } else {
            float cw=(br.x-tl.x)*0.25f, ch=(br.y-tl.y)*0.25f;
            auto L=[&](ImVec2 a,ImVec2 b){dl->AddLine(a,b,col,c.boxThick);};
            L(tl,tl+ImVec2(cw,0)); L(tl,tl+ImVec2(0,ch));
            L({br.x,tl.y},{br.x-cw,tl.y}); L({br.x,tl.y},{br.x,tl.y+ch});
            L({tl.x,br.y},{tl.x+cw,br.y}); L({tl.x,br.y},{tl.x,br.y-ch});
            L(br,br-ImVec2(cw,0)); L(br,br-ImVec2(0,ch));
        }
    }

    static void HealthBar(ImDrawList* dl, ImVec2 head, ImVec2 feet, float hp, float arm, const EspCfg& c) {
        float h=feet.y-head.y, w=h*0.45f;
        float bx = head.x-w*0.5f-6;
        dl->AddRectFilled({bx-3,head.y},{bx,feet.y},IM_COL32(0,0,0,140));
        float filled=h*hp;
        dl->AddRectFilled({bx-3,feet.y-filled},{bx,feet.y},HealthCol(hp));
        if(c.armor && arm>0){ float af=h*arm; dl->AddRectFilled({bx-5,feet.y-af},{bx-4,feet.y},IM_COL32(100,180,255,200)); }
    }

    static void Name(ImDrawList* dl, ImVec2 head, const char* n, const EspCfg& c) {
        if(!n||!*n) return;
        ImU32 col=ImGui::ColorConvertFloat4ToU32(c.colName);
        ImVec2 sz=ImGui::CalcTextSize(n), p(head.x-sz.x*0.5f, head.y-sz.y-2);
        dl->AddText(p+ImVec2(1,1),IM_COL32(0,0,0,200),n);
        dl->AddText(p,col,n);
    }

    static void Tracer(ImDrawList* dl, ImVec2 feet, float W, float H, const EspCfg& c) {
        ImU32 col=ImGui::ColorConvertFloat4ToU32(c.colTracer);
        ImVec2 orig(W*0.5f,H);
        dl->AddLine(orig+ImVec2(1,1),feet+ImVec2(1,1),IM_COL32(0,0,0,80),1);
        dl->AddLine(orig,feet,col,1.5f);
    }

    static void Skeleton(ImDrawList* dl, const Player& p, uintptr_t vp, float W, float H, const EspCfg& c) {
        ImU32 col=ImGui::ColorConvertFloat4ToU32(c.colSkel);
        ImU32 shd=IM_COL32(0,0,0,110);
        for(int i=0;i<g_skeleton_pair_count;i++){
            ImVec2 a,b;
            if(!WorldToScreen(p.GetBone(g_skeleton_pairs[i].a),a,W,H,vp)) continue;
            if(!WorldToScreen(p.GetBone(g_skeleton_pairs[i].b),b,W,H,vp)) continue;
            dl->AddLine(a+ImVec2(1,1),b+ImVec2(1,1),shd,c.skelThick+1);
            dl->AddLine(a,b,col,c.skelThick);
        }
    }

    static void DrawPlayer(ImDrawList* dl, const Player& p, const char* nm, uintptr_t vp, float W, float H, const EspCfg& c) {
        if(!c.enabled||!p.IsValid()) return;
        ImVec2 sh, sf;
        if(!WorldToScreen(p.GetBone(EBone::Head),sh,W,H,vp)) return;
        if(!WorldToScreen(p.pos,sf,W,H,vp)) return;
        if(sf.y-sh.y < 5) return;
        if(c.box)       Box(dl,sh,sf,c);
        if(c.healthBar) HealthBar(dl,sh,sf,p.HpPct(),p.armor/100.f,c);
        if(c.name)      Name(dl,sh,nm,c);
        if(c.tracer)    Tracer(dl,sf,W,H,c);
        if(c.skeleton)  Skeleton(dl,p,vp,W,H,c);
        if(c.distance) {
            char buf[32]; snprintf(buf,32,"%.0fm",p.pos.Len());
            ImVec2 sz=ImGui::CalcTextSize(buf), pp(sf.x-sz.x*0.5f,sf.y+2);
            dl->AddText(pp+ImVec2(1,1),IM_COL32(0,0,0,200),buf);
            dl->AddText(pp,IM_COL32(200,200,200,220),buf);
        }
    }

    static void DrawAll(ImDrawList* dl, const Player* ps, int cnt, uintptr_t vp, float W, float H, const EspCfg& c) {
        for(int i=0;i<cnt;i++){
            char nm[32]; snprintf(nm,32,"Player %d",i+1);
            DrawPlayer(dl,ps[i],nm,vp,W,H,c);
        }
    }
}
