// The designs that are ours and not the game's: plain colors, fades and carbon fiber, drawn here.
#pragma once
#include "card.h"

namespace own {
using paint::Bytes;
using Color = std::array<float, 3>; // 0 to 255, as on the screen
constexpr int kFirst = 201;         // their numbers for the script start here, so the game's can grow
struct Look { std::array<uint32_t, 5> colors; int count; }; // 1: plain, more: from top to bottom, and it goes on into itself. 0: carbon fiber
constexpr Look kLooks[] = {
    {{0x141416}, 1}, // 201 Blackout
    {{0xECEEF0}, 1}, // 202 Snow White
    {{0xFF3D9A}, 1}, // 203 Vice Pink
    {{0x12B8B0}, 1}, // 204 Miami Teal
    {{0xA5121C}, 1}, // 205 Blood Red
    {{0x5A2AA8}, 1}, // 206 Royal Purple
    {{0xFF8A3C, 0xFF3D8B, 0x6A35C9, 0xFF3D8B, 0xFF8A3C}, 5}, // 207 Miami Sunset
    {{0x8FD8FF, 0xFFB3E2, 0x8FD8FF}, 3}, // 208 Cotton Candy
    {{0x04244A, 0x19B5C9, 0x04244A}, 3}, // 209 Ocean Fade
    {{0x101510, 0x6CF02C, 0x101510}, 3}, // 210 Toxic Fade
    {{0xFFD23C, 0xF0441C, 0x3A0806, 0xF0441C, 0xFFD23C}, 5}, // 211 Fire Fade
    {{}, 0}, // 212 Carbon Fiber
};
constexpr int kCount = static_cast<int>(std::size(kLooks));
inline bool is(int n) { return n >= kFirst && n < kFirst + kCount; }

inline Color color(uint32_t c) { return {float(c >> 16 & 255), float(c >> 8 & 255), float(c & 255)}; }
inline Color at(const Look& k, int x, int y) { // on a picture of 512
    if (k.count == 1) return color(k.colors[0]);
    if (k.count > 1) {
        const float p = (y + .5f) / 512 * (k.count - 1);
        const int i = std::min(static_cast<int>(p), k.count - 2);
        const Color a = color(k.colors[i]), b = color(k.colors[i + 1]);
        const float t = p - i, s = t * t * (3 - 2 * t); // no edge where two fades meet
        return {a[0] + (b[0] - a[0]) * s, a[1] + (b[1] - a[1]) * s, a[2] + (b[2] - a[2]) * s};
    }
    // Two threads over, two under, each round so that its middle is the brightest
    const int cx = x / 16, cy = y / 16;
    const bool across = (cx + cy) % 4 < 2;
    const float r = ((across ? y : x) % 16 + .5f) / 8 - 1, light = (across ? 58.f : 34.f) * (1 - .6f * r * r);
    return {light, light * 1.02f, light * 1.08f};
}

inline uint64_t block(const std::array<Color, 16>& px, int bx, int by, bool plain) { // BC1: two colors, and two between them
    const auto light = [](const Color& c) { return c[0] * .3f + c[1] * .59f + c[2] * .11f; };
    const auto [low, high] = std::minmax_element(px.begin(), px.end(), [&](const Color& a, const Color& b) { return light(a) < light(b); });
    static const float step[4] = {.125f, .625f, .875f, .375f}; // neighbors round another way, so fades have no stripes
    const float d = plain ? .5f : step[(by & 1) * 2 + (bx & 1)];
    const auto pack = [&](const Color& c) {
        const auto part = [&](float v, int most) { return static_cast<uint32_t>(std::clamp(static_cast<int>(v * most / 255 + d), 0, most)); };
        return part(c[0], 31) << 11 | part(c[1], 63) << 5 | part(c[2], 31);
    };
    uint32_t a = pack(*high), b = pack(*low);
    if (a == b) return a | uint64_t{b} << 16; // all of the first color
    if (a < b) std::swap(a, b);
    const auto open = [](uint32_t c) { return Color{(c >> 11) * 255 / 31.f, (c >> 5 & 63) * 255 / 63.f, (c & 31) * 255 / 31.f}; };
    std::array<Color, 4> p{open(a), open(b)};
    for (int k = 0; k < 3; ++k) { p[2][k] = (2 * p[0][k] + p[1][k]) / 3; p[3][k] = (p[0][k] + 2 * p[1][k]) / 3; }
    uint64_t out = a | uint64_t{b} << 16;
    for (int i = 0; i < 16; ++i) {
        int best = 0; float least = 1e9f;
        for (int j = 0; j < 4; ++j) { float s = 0; for (int k = 0; k < 3; ++k) s += (px[i][k] - p[j][k]) * (px[i][k] - p[j][k]); if (s < least) { least = s; best = j; } }
        out |= uint64_t(best) << (32 + 2 * i);
    }
    return out;
}

inline Bytes chain_of(int n) { // as guns::chain_of
    paint::need(is(n), "there is no such design of ours");
    const Look& look = kLooks[n - kFirst];
    int size = 512;
    std::vector<Color> px(size_t(size) * size);
    for (int y = 0; y < size; ++y) for (int x = 0; x < size; ++x) px[size_t(y) * size + x] = at(look, x, y);
    Bytes out(card::kChain);
    for (int l = 0; l < card::kLevels; ++l) {
        const int across = card::blocks(l);
        for (int by = 0; by < across; ++by) for (int bx = 0; bx < across; ++bx) {
            std::array<Color, 16> b;
            for (int i = 0; i < 16; ++i) b[i] = px[size_t(by * 4 + i / 4) * size + bx * 4 + i % 4];
            const uint64_t v = block(b, bx, by, look.count == 1);
            std::memcpy(&out[card::start_of(l) + (size_t(by) * across + bx) * 8], &v, 8);
        }
        std::vector<Color> half(px.size() / 4); // each size the average of the one before
        for (int y = 0; y < size / 2; ++y) for (int x = 0; x < size / 2; ++x) for (int k = 0; k < 3; ++k)
            half[size_t(y) * (size / 2) + x][k] = (px[size_t(y * 2) * size + x * 2][k] + px[size_t(y * 2) * size + x * 2 + 1][k] + px[size_t(y * 2 + 1) * size + x * 2][k] + px[size_t(y * 2 + 1) * size + x * 2 + 1][k]) / 4;
        px.swap(half); size /= 2;
    }
    return out;
}
} // namespace own
