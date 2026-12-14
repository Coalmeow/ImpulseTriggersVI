#pragma once

#include "config.hpp"

#include <cstdint>

namespace it_haptics {
struct Sample {
    bool valid = false;
    bool airborne = false;
    float speed = 0.0f;
    float local_x = 0.0f;
    float local_y = 0.0f;
    float local_z = 0.0f;
    float engine_health = 1.0f;
    float throttle = 0.0f; // 0..1, right trigger
    float brake = 0.0f;    // 0..1, left trigger
    std::uint64_t now_ms = 0;
};

struct Motors {
    float lt = 0.0f;
    float rt = 0.0f;
};

void reset();
Motors update(const Sample& sample, const it_config::Config& config);
} // namespace it_haptics
