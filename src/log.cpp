#include "log.hpp"

#include <windows.h>
#include <cstdio>
#include <mutex>
#include <share.h>
#include <string>

namespace it_log {
namespace {
std::mutex g_mutex;
FILE* g_file = nullptr;
std::wstring g_path;

void open_locked() {
    if (g_file || g_path.empty()) return;
    // _SH_DENYNO keeps the log readable while the game is running.
    g_file = _wfsopen(g_path.c_str(), L"a", _SH_DENYNO);
    if (!g_file) _wfopen_s(&g_file, g_path.c_str(), L"a");
}
} // namespace

void init(const std::wstring& path) {
    std::lock_guard lock(g_mutex);
    g_path = path;
    open_locked();
}

void write(std::string_view message) {
    OutputDebugStringA(std::string(message).c_str());
    std::lock_guard lock(g_mutex);
    open_locked();
    if (!g_file) return;

    SYSTEMTIME st{};
    GetLocalTime(&st);
    std::fprintf(g_file, "[%02u:%02u:%02u.%03u] %.*s\n",
                 st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
                 static_cast<int>(message.size()), message.data());
    std::fflush(g_file);
}
} // namespace it_log
