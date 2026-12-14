#include "xinput_input.hpp"

#include <windows.h>
#include <atomic>
#include <mutex>

namespace it_xinput {
namespace {
struct XInputGamepad {
    std::uint16_t buttons;
    std::uint8_t left_trigger;
    std::uint8_t right_trigger;
    std::int16_t thumb_lx;
    std::int16_t thumb_ly;
    std::int16_t thumb_rx;
    std::int16_t thumb_ry;
};
struct XInputState {
    std::uint32_t packet_number;
    XInputGamepad gamepad;
};
using GetStateFn = std::uint32_t(__cdecl*)(std::uint32_t, XInputState*);

std::mutex g_mutex;
GetStateFn g_get_state = nullptr;
std::atomic<std::uint32_t> g_slot{0};

GetStateFn resolve() {
    if (g_get_state) return g_get_state;
    for (const wchar_t* name : {L"xinput1_4.dll", L"xinput1_3.dll", L"xinput9_1_0.dll"}) {
        HMODULE lib = LoadLibraryW(name);
        if (!lib) continue;
        auto fn = reinterpret_cast<GetStateFn>(GetProcAddress(lib, "XInputGetState"));
        if (fn) {
            g_get_state = fn;
            return fn;
        }
    }
    return nullptr;
}
} // namespace

bool read(std::uint8_t& lt, std::uint8_t& rt, std::uint32_t& slot) {
    std::lock_guard lock(g_mutex);
    const auto fn = resolve();
    if (!fn) return false;

    // Prefer the slot that worked last time, then scan the four XInput slots.
    const std::uint32_t first = g_slot.load();
    for (std::uint32_t i = 0; i < 4; ++i) {
        const std::uint32_t candidate = (first + i) % 4;
        XInputState state{};
        if (fn(candidate, &state) == 0) {
            g_slot.store(candidate);
            lt = state.gamepad.left_trigger;
            rt = state.gamepad.right_trigger;
            slot = candidate;
            return true;
        }
    }
    return false;
}
} // namespace it_xinput
