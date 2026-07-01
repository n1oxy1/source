#pragma once
#include <Windows.h>
#include <cstdint>
#include <TlHelp32.h>
#include <string>
#include <vector>

// =====================================================================
//  Read/Write external memory helper
//  Uses ReadProcessMemory / WriteProcessMemory – no driver required
// =====================================================================

class Memory
{
public:
    HANDLE    hProcess = nullptr;
    uintptr_t baseAddr = 0;

    // Open the target process
    bool Attach(const wchar_t* procName)
    {
        PROCESSENTRY32W entry{};
        entry.dwSize = sizeof(entry);

        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap == INVALID_HANDLE_VALUE) return false;

        DWORD pid = 0;
        if (Process32FirstW(snap, &entry))
        {
            do {
                if (_wcsicmp(entry.szExeFile, procName) == 0)
                {
                    pid = entry.th32ProcessID;
                    break;
                }
            } while (Process32NextW(snap, &entry));
        }
        CloseHandle(snap);

        if (!pid) return false;

        hProcess = OpenProcess(
            PROCESS_VM_READ | PROCESS_VM_WRITE |
            PROCESS_VM_OPERATION | PROCESS_QUERY_INFORMATION,
            FALSE, pid);

        if (!hProcess || hProcess == INVALID_HANDLE_VALUE) return false;

        // Find module base
        MODULEENTRY32W mod{};
        mod.dwSize = sizeof(mod);
        HANDLE snapMod = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
        if (snapMod == INVALID_HANDLE_VALUE) return false;

        if (Module32FirstW(snapMod, &mod))
        {
            do {
                if (_wcsicmp(mod.szModule, procName) == 0)
                {
                    baseAddr = (uintptr_t)mod.modBaseAddr;
                    break;
                }
            } while (Module32NextW(snapMod, &mod));
        }
        CloseHandle(snapMod);
        return baseAddr != 0;
    }

    bool IsValid() const { return hProcess && hProcess != INVALID_HANDLE_VALUE && baseAddr != 0; }

    // ---------- READ ----------
    template<typename T>
    T Read(uintptr_t addr) const
    {
        T val{};
        ReadProcessMemory(hProcess, reinterpret_cast<LPCVOID>(addr), &val, sizeof(T), nullptr);
        return val;
    }

    template<typename T>
    T ReadChain(uintptr_t base, std::initializer_list<uintptr_t> offsets) const
    {
        uintptr_t addr = base;
        auto it = offsets.begin();
        while (it != offsets.end())
        {
            if (std::next(it) == offsets.end())
            {
                addr += *it;
                break;
            }
            addr = Read<uintptr_t>(addr + *it);
            ++it;
        }
        return Read<T>(addr);
    }

    // ---------- WRITE ----------
    template<typename T>
    bool Write(uintptr_t addr, const T& value) const
    {
        return WriteProcessMemory(
            hProcess,
            reinterpret_cast<LPVOID>(addr),
            reinterpret_cast<LPCVOID>(&value),
            sizeof(T),
            nullptr) != 0;
    }

    template<typename T>
    bool WriteChain(uintptr_t base, std::initializer_list<uintptr_t> offsets, const T& value) const
    {
        uintptr_t addr = base;
        auto it = offsets.begin();
        while (it != offsets.end())
        {
            if (std::next(it) == offsets.end())
            {
                addr += *it;
                break;
            }
            addr = Read<uintptr_t>(addr + *it);
            ++it;
        }
        return Write<T>(addr, value);
    }

    void Detach()
    {
        if (hProcess && hProcess != INVALID_HANDLE_VALUE)
            CloseHandle(hProcess);
        hProcess = nullptr;
        baseAddr = 0;
    }

    ~Memory() { Detach(); }
};

inline Memory g_mem;
