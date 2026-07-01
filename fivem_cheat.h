#pragma once
#include "fivem_entities.h"
#include "fivem_silentaim.h"
#include "fivem_esp.h"
#include <thread>
#include <atomic>
#include <mutex>

// =====================================================================
//  Global cheat state
// =====================================================================
struct CheatState
{
    // ---- Settings (edited in GUI thread) ----
    SilentAimSettings silentAim;
    EspSettings       esp;

    // ---- Runtime data (written by background thread) ----
    static constexpr int MAX_PLAYERS = 32;

    std::mutex   dataMutex;
    Player       players[MAX_PLAYERS]{};
    int          playerCount = 0;
    ViewPort     viewPort{};

    bool         attached    = false;
    bool         running     = false;

    // ---- Background update thread ----
    std::thread updateThread;

    void StartUpdateThread()
    {
        running = true;
        updateThread = std::thread([this]()
        {
            while (running)
            {
                // Attempt attach
                if (!g_mem.IsValid())
                {
                    attached = g_mem.Attach(L"FiveM_b3258_GTAProcess.exe") ||
                               g_mem.Attach(L"GTA5.exe") ||
                               g_mem.Attach(L"fivem.exe");
                    if (!attached)
                    {
                        Sleep(2000);
                        continue;
                    }

                    // Set silent-aim bullet func address
                    silentaim::bulletfuncaddr = g_mem.baseAddr + offset::bulletfunc;
                }

                // --- Read world data ---
                Player  tmp[MAX_PLAYERS]{};
                int     cnt  = fivem::GetPlayers(tmp, MAX_PLAYERS);
                ViewPort vp  = fivem::GetViewPort();

                {
                    std::lock_guard<std::mutex> lk(dataMutex);
                    memcpy(players, tmp, cnt * sizeof(Player));
                    playerCount = cnt;
                    viewPort    = vp;
                    attached    = true;
                }

                Sleep(4); // ~250 Hz update
            }
        });
    }

    void Stop()
    {
        running = false;
        if (updateThread.joinable())
            updateThread.join();
        g_mem.Detach();
        attached = false;
    }
};

inline CheatState g_cheat;
