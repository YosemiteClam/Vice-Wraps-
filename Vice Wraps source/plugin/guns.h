// The game's gun wrap patterns, read out of the player's own files, as chains for card.h.
#pragma once
#include "own.h"

namespace guns {
using paint::Bytes; using paint::need; using paint::part_of;
constexpr const wchar_t* kPool = L"weapons/weapon_liveries.ttpf";
constexpr int kPatterns = static_cast<int>(std::size(paint::kDesigns));
constexpr int kLeftOut[] = {1, 5, 15, 24, 42, 47, 63, 66}; // their small sizes are packed in a way we can't open
inline bool usable(int n) { return own::is(n) || (n >= 0 && n <= kPatterns && std::find(std::begin(kLeftOut), std::end(kLeftOut), n) == std::end(kLeftOut)); }
// The pictures of the wraps we put on the guns, in the script's order (WRAPS there). The last four have only 256.
constexpr uint64_t kBases[] = {
    0x02023B5BD2D76133, // Duck Hunter Camo
    0x584B759F32BCF63E, // Mono Tiger Stripe Camo
    0x264C56A0F1104E29, // Jungle Camo
    0xE5F9FBA728BBB1B0, // Summer Woodland Camo
    0x6E03BCD2848C7125, // Pink Topo Map
    0x63132D77822E626E, // Vintage Floral
    0x850A53E33CE942A5, // Digital Desert Camo
    0x7F967E7D77559022, // Two-Tone Urban Camo
    0x8A80635E8D8A90B4, // Sharp Lines
    0xA3E00719DBA0D45C, // Elite Force
    0x22E216E9AE9D5325, // Pink Classic Camo
    0x2DD21F4E78704A19, // Blue Hexagon Camo
};

// Stored in pieces, small sizes first; how many go into one piece differs.
inline Bytes chain_of(const std::filesystem::path& pool, uint64_t key) {
    std::ifstream in(pool, std::ios::binary);
    need(in.good(), "the wraps' file can't be opened");
    const Bytes head = part_of(in, 0, 16);
    need(std::memcmp(head.data(), "RDS5", 4) == 0, "the wraps' file is of another kind");
    const size_t rows = paint::at<uint32_t>(head, 4);
    need(rows > 2 && rows < 4000000, "the wraps' file is of another kind");
    const Bytes table = part_of(in, 16, rows * 8);
    const uint64_t list = (24 + (rows - 1) * 8 + 255) / 256 * 256;
    const Bytes title = part_of(in, list, 16);
    const size_t count = paint::at<uint32_t>(title, 8);
    need(std::memcmp(title.data(), "ETPF", 4) == 0 && count > 0 && count < 1000000, "the wraps' list is of another version");
    const Bytes records = part_of(in, list + 16, count * 24);
    size_t low = 0, high = count;
    while (low < high) {
        const size_t mid = (low + high) / 2;
        if (paint::at<uint64_t>(records, count * 16 + mid * 8) < key) low = mid + 1; else high = mid;
    }
    need(low < count && paint::at<uint64_t>(records, count * 16 + low * 8) == key, "this game doesn't have that pattern");
    const uint32_t a = paint::at<uint32_t>(records, low * 16), b = paint::at<uint32_t>(records, low * 16 + 4), c = paint::at<uint32_t>(records, low * 16 + 8);
    const uint32_t size = (a & 0x3FFF) + 1;
    need((size == 256 || size == 512) && (a >> 14 & 0x3FFF) + 1 == size && (b >> 3 & 0x7F) == 72 && b >> 23 == (size == 256 ? 4u : 6u), "the pattern is of another kind");
    const uint64_t base = uint64_t{c & 0x1FFFFF} * 4096;
    const size_t whole = size == 256 ? 45056 : paint::kSize;
    Bytes tiled;
    for (size_t i = 0; i + 1 < rows && tiled.size() < whole; ++i) {
        const uint64_t w = paint::at<uint64_t>(table, i * 8), n = paint::at<uint64_t>(table, i * 8 + 8);
        if ((w >> 30 & 0x3FFFFF) * 4096 != base + tiled.size()) continue;
        const uint64_t from = (w & 0x3FFFFFF) * 256, to = (n & 0x3FFFFFF) * 256;
        const uint64_t bytes = (n >> 30 & 0x3FFFFF) * 4096 - (base + tiled.size());
        need(bytes > 0 && bytes <= whole - tiled.size() && to > from && to - from < 400000 && (w >> 26 & 15) == 8, "the pattern is stored another way");
        const Bytes got = paint::Inflate(part_of(in, from, static_cast<size_t>(to - from)), static_cast<size_t>(bytes)).take();
        tiled.insert(tiled.end(), got.begin(), got.end());
    }
    need(tiled.size() == whole, "the pattern is stored another way");
    tiled.resize(paint::kSize);
    Bytes out;
    for (int l = 0; l < card::kLevels; ++l) { const Bytes v = card::level_of(tiled.data(), l); out.insert(out.end(), v.begin(), v.end()); }
    if (size == 256) { // no 512 in it: that is the 256 one four times. Only seen where the gun's own picture has 512
        const int n = card::blocks(0), half = n / 2;
        const uint8_t* one = &out[card::start_of(1)];
        for (int y = 0; y < n; ++y) for (int x = 0; x < n; ++x) std::memcpy(&out[(size_t(y) * n + x) * 8], one + (size_t(y % half) * half + x % half) * 8, 8);
    }
    return out;
}
inline Bytes design(const std::filesystem::path& pool, int n) { return own::is(n) ? own::chain_of(n) : chain_of(pool, paint::kDesigns[n - 1].key); }
inline Bytes look_of(const Bytes& chain) { const auto from = chain.begin() + static_cast<std::ptrdiff_t>(card::start_of(card::kLook)); return Bytes(from, from + 16 * 16 * 8); }
} // namespace guns
