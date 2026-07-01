#pragma once
// ============================================================
//  console_anim.h  –  Fake console "injection" animation
//  Runs in a separate thread, prints lines one by one
// ============================================================
#include <Windows.h>
#include <TlHelp32.h>
#include <cstdio>
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>

namespace console_anim {

    // --- State -----------------------------------------------
    inline std::vector<std::string> g_lines;   // lines printed so far
    inline std::atomic<bool>        g_done  = false;
    inline std::atomic<bool>        g_ready = false; // FiveM found?

    inline HANDLE g_hCon = nullptr;

    // --- Helpers ---------------------------------------------
    static void SetColor(WORD attr) {
        SetConsoleTextAttribute(g_hCon, attr);
    }

    static void PrintLine(const char* text, WORD color, int delayMs) {
        Sleep(delayMs);
        SetColor(color);
        printf("%s\n", text);
        g_lines.push_back(text);
    }

    // --- Thread entry ----------------------------------------
    inline void Run() {
        g_hCon = GetStdHandle(STD_OUTPUT_HANDLE);

        CONSOLE_SCREEN_BUFFER_INFO csbi{};
        GetConsoleScreenBufferInfo(g_hCon, &csbi);

        // Header
        SetColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        printf("\n");
        printf("  ============================================\n");
        printf("  |   skid.wtf external  -  FiveM Cheat     |\n");
        printf("  ============================================\n");
        printf("\n");
        SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

        PrintLine("  [*] Initializing...", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE, 400);
        PrintLine("  [*] Searching FiveM...", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY, 600);

        // Try to find FiveM
        bool found = false;
        for (int attempt = 0; attempt < 30; attempt++) {
            PROCESSENTRY32W e{ sizeof(e) };
            HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
            if (snap != INVALID_HANDLE_VALUE) {
                if (Process32FirstW(snap, &e)) {
                    do {
                        if (_wcsicmp(e.szExeFile, L"FiveM.exe") == 0 ||
                            _wcsicmp(e.szExeFile, L"FiveM_GTAProcess.exe") == 0 ||
                            _wcsicmp(e.szExeFile, L"GTA5.exe") == 0) {
                            found = true;
                        }
                    } while (!found && Process32NextW(snap, &e));
                }
                CloseHandle(snap);
            }
            if (found) break;

            SetColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
            printf("\r  [!] FiveM not found – retrying (%d/30)...", attempt + 1);
            fflush(stdout);
            Sleep(1000);
        }

        printf("\n");

        if (!found) {
            PrintLine("  [X] FiveM not found after 30 tries. Exiting...",
                FOREGROUND_RED | FOREGROUND_INTENSITY, 300);
            Sleep(3000);
            ExitProcess(0);
        }

        PrintLine("  [+] FiveM found!", FOREGROUND_GREEN | FOREGROUND_INTENSITY, 200);
        g_ready = true;

        Sleep(400);
        PrintLine("  [*] Reading process memory...", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY, 500);
        PrintLine("  [*] Resolving offsets...",      FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY, 600);
        PrintLine("  [*] Hooking render pipeline...", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY, 700);

        SetColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        printf("  [+] Injecting");
        for (int i = 0; i < 6; i++) { Sleep(220); printf("."); fflush(stdout); }
        printf("\n");

        Sleep(300);
        PrintLine("  [+] Injected successfully!", FOREGROUND_GREEN | FOREGROUND_INTENSITY, 100);
        Sleep(200);

        SetColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        printf("  [*] Press [INSERT] to toggle menu.\n\n");
        SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

        g_done = true;
    }

    // Call once at startup – spawns the animation thread
    inline std::thread Start() {
        return std::thread(Run);
    }
}
