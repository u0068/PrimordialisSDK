#pragma once
#include "plasmid_log.h"
#include <numbers>
#include <cmath>
#include <string_view>
#include <cstdint>
#include <string_view>

#include "general.h"

namespace P
{
    inline uint32_t HashId(const char *name) {
        uint32_t hash = 2166136261u;

        auto hash_byte = [&](uint8_t c) {
            hash ^= c;
            hash *= 16777619u;
        };

        for (char c : std::string_view(mod_name)) {
            hash_byte(static_cast<uint8_t>(c));
        }

        hash_byte(':');

        for (char c : std::string_view(name)) {
            hash_byte(static_cast<uint8_t>(c));
        }

        // 24 bits -> four 6-bit Base64 characters.
        constexpr char alphabet[] =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz"
            "0123456789+-";

        uint32_t value = hash & 0xFFFFFFu;

        uint32_t id =
             static_cast<uint32_t>(alphabet[(value >> 18) & 0x3F]) |
            (static_cast<uint32_t>(alphabet[(value >> 12) & 0x3F]) << 8) |
            (static_cast<uint32_t>(alphabet[(value >>  6) & 0x3F]) << 16) |
            (static_cast<uint32_t>(alphabet[ value        & 0x3F]) << 24);

        Internal::PLog(COL_INFO)
                << "Generated id: "
                << P::UintToStr(id)
                << " (" << id << ") for: "
                << name;

        return id;
    }

    inline float AngleDifference(float a, float b) {
        auto angle_diff = (float) fmod(abs(a - b), 2.0f * std::numbers::pi);
        if (angle_diff > std::numbers::pi) {
            angle_diff = 2.0f * (float) std::numbers::pi - angle_diff;
        }
        return angle_diff;
    }

    inline float AngleTo(float a, float b) {
        auto angle_diff = (float) fmod(abs(a - b), 2.0f * std::numbers::pi);
        if (angle_diff > std::numbers::pi) {
            angle_diff = 2.0f * (float) std::numbers::pi - angle_diff;
        }
        if (a > b) {
            angle_diff = -angle_diff;
        }
        return angle_diff;
    }

    // For some reason the game's math stuff doesn't work properly
    // Here temporary fixes
    inline float cross(const real_2 a, const real_2 b) {
        return a.y * b.x - a.x * b.y;
    }
    inline float dot(const real_2 a, const real_2 b) {
        return a.x * b.x + a.y * b.y;
    }
    inline real_2 operator+(const real_2 a, const real_2 b) {
        return {.x = a.x + b.x, .y = a.y + b.y};
    }
    inline real_2 operator-(const real_2 a, const real_2 b) {
        return {.x = a.x - b.x, .y = a.y - b.y};
    }
    inline real_2 operator*(const real_2 a, const float b) {
        return {.x = a.x * b, .y = a.y * b};
    }
    inline real_2 operator/(const real_2 a, const float b) {
        return {.x = a.x / b, .y = a.y / b};
    }
    inline float norm(real_2 a) {
        return sqrt(dot(a, a));
    }
    inline real_2 normalize_or_zero(real_2 a) {
        const float n = norm(a);
        if (n > 0.001f) {
            return a / n;
        }
        return real_2{.x=0.0,.y=0.0};
    }
}
