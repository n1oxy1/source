#include <windows.h>

// Simple WinMain that forwards to main().
extern int main(int, char**);

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    return main(0, nullptr);
}
