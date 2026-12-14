#include "gameinput_output.hpp"

#include <GameInput.h>
#include <windows.h>
#include <atomic>
#include <cstdio>
#include <mutex>

#pragma comment(lib, "gameinput.lib")

namespace it_gameinput {
namespace {
std::mutex g_mutex;
IGameInput* g_input = nullptr;
IGameInputDevice* g_device = nullptr;
std::atomic<bool> g_ready{false};
std::uint64_t g_last_refresh = 0;

bool refresh_locked(std::string* detail) {
    if (!g_input) return false;
    IGameInputReading* reading = nullptr;
    const HRESULT hr = g_input->GetCurrentReading(GameInputKindGamepad, nullptr, &reading);
    if (FAILED(hr) || !reading) {
        if (detail) {
            char buf[128]{};
            std::snprintf(buf, sizeof(buf), "GetCurrentReading hr=0x%08lX",
                          static_cast<unsigned long>(hr));
            *detail = buf;
        }
        return false;
    }
    IGameInputDevice* device = nullptr;
    reading->GetDevice(&device);
    reading->Release();
    if (!device) {
        if (detail) *detail = "reading has no device";
        return false;
    }
    if (g_device) g_device->Release();
    g_device = device;
    g_ready.store(true);
    return true;
}
} // namespace

bool init(std::string& detail) {
    std::lock_guard lock(g_mutex);
    if (g_input) return true;
    const HRESULT hr = GameInputCreate(&g_input);
    if (FAILED(hr) || !g_input) {
        char buf[128]{};
        std::snprintf(buf, sizeof(buf), "GameInputCreate hr=0x%08lX",
                      static_cast<unsigned long>(hr));
        detail = buf;
        return false;
    }
    detail = "GameInput created";
    return true;
}

bool acquire(std::string& detail) {
    std::lock_guard lock(g_mutex);
    if (g_device) return true;
    for (int i = 0; i < 50; ++i) {
        if (refresh_locked(&detail)) {
            detail = "gamepad acquired";
            return true;
        }
        Sleep(100);
    }
    return false;
}

bool ready() {
    return g_ready.load(std::memory_order_acquire);
}

void send(float low_grip, float high_grip, float lt, float rt) {
    std::lock_guard lock(g_mutex);
    if (!g_device) return;

    const auto now = GetTickCount64();
    if (now - g_last_refresh >= 1000) {
        g_last_refresh = now;
        std::string ignored;
        if (!refresh_locked(&ignored)) {
            g_device->Release();
            g_device = nullptr;
            g_ready.store(false);
            return;
        }
    }

    GameInputRumbleParams p{};
    p.lowFrequency = low_grip;
    p.highFrequency = high_grip;
    p.leftTrigger = lt;
    p.rightTrigger = rt;
    g_device->SetRumbleState(&p);
}

void close() {
    std::lock_guard lock(g_mutex);
    if (g_device) {
        GameInputRumbleParams p{};
        g_device->SetRumbleState(&p);
        g_device->Release();
        g_device = nullptr;
    }
    if (g_input) {
        g_input->Release();
        g_input = nullptr;
    }
    g_ready.store(false);
}
} // namespace it_gameinput
