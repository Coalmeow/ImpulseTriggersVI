#pragma once

#include <cstdint>

namespace it_native {
constexpr std::uint64_t PLAYER_PED_ID                = 0x6471F11FF69D8A77;
constexpr std::uint64_t GET_VEHICLE_PED_IS_IN        = 0xE5D157829F6B52FE;
constexpr std::uint64_t GET_ENTITY_SPEED             = 0x5ACC207E04945AEF;
constexpr std::uint64_t GET_ENTITY_SPEED_VECTOR      = 0x95BE623A0D24F67E;
constexpr std::uint64_t IS_ENTITY_IN_AIR             = 0xB68DFF497791C813;
constexpr std::uint64_t GET_VEHICLE_ENGINE_HEALTH    = 0xBC4DDF7E6F240053;
constexpr std::uint64_t GET_CONTROL_NORMAL           = 0xACD84A9C13C36472;
constexpr std::uint64_t GET_CURRENT_PED_WEAPON       = 0x465FE2ABC5781BB4;
constexpr std::uint64_t GET_WEAPONTYPE_GROUP         = 0xAE6600DA1235EB35;
constexpr std::uint64_t IS_PED_IN_ANY_VEHICLE        = 0xE2DA35F466854298;
} // namespace it_native

namespace it_math {
struct Vector3 {
    float x;
    float y;
    float z;
};
} // namespace it_math
