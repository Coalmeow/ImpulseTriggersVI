#pragma once

#include <string>

namespace it_gameinput {
bool init(std::string& detail);
bool acquire(std::string& detail);
bool ready();
void send(float low_grip, float high_grip, float lt, float rt);
void close();
} // namespace it_gameinput
