#pragma once

#include <string>
#include <string_view>

namespace it_log {
void init(const std::wstring& path);
void write(std::string_view message);
} // namespace it_log
