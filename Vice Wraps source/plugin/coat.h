// The places of a gun (plastic, wood, metal, body) in any of the game's finishes or with a wrap's pattern. Parts of the game
// cover them. While the script puts them on the player's gun they are changed, and right after it they are the game's own
// again: the gun keeps what it got, and nobody else's gun changes. For a finish a part names another look. For a pattern it
// borrows the setup of a wrap the mod doesn't use, sent to the part's place and naming the wanted wrap's look.
// Order in vice_wraps.json: "looks": "774DF077 WC79C4B72 0": small parts, metal (only a wrap: the game has parts for the
// finishes), body (only a finish). W is a wrap's look, 0 the game's own; "0" alone is all back to normal.
#pragma once
#include <windows.h>
#include <psapi.h>
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>
namespace coat {
constexpr uint64_t kOrigin = 0xAB83EC0, kList = 0xA922F88; // in the game's own module
// The parts, where they go (two places for plastic, one for wood, four for metal) and their looks.
constexpr uint32_t kParts[] = {0x5746BC56, 0x8C4B46B0, 0x1442643F, 0xACE0FF4C, 0x90B6C3D3, 0x947700F3, 0x36F917B6};
constexpr uint32_t kPlaces[] = {5, 4, 6, 0, 1, 2, 3}, kMetal = 0x49A61BF3;
constexpr uint32_t kOwn[] = {0x4BF46BB7, 0x4BF46BB7, 0xDC8CC9EF, kMetal, kMetal, kMetal, kMetal};
constexpr int kCount = 7, kSmall = 3; // the small parts come first
constexpr uint32_t kLent[] = {0x6BFD15E7, 0x86D41F9A, 0x8A32E454, 0xD310A2DA, 0x52403813, 0x1D27EDA6, 0x34A03261}; // wraps to borrow from
constexpr uint32_t kBody = 0x05F32784, kWrapPlace = 8, kPattern = 3; // a wrap that gets a finish: its second setup has no pattern
struct Look { uint32_t look = 0; bool wrap = false; bool operator==(const Look&) const = default; };
struct Order { Look grip, metal, body; bool operator==(const Order&) const = default; };

struct Coat {
    HANDLE process = GetCurrentProcess();
    uint64_t base = 0;
    struct Change { uint64_t where, was, now; size_t size; };
    std::vector<Change> changes; // to undo, last one first
    struct Part { uint64_t pointer = 0, asset = 0, block = 0; }; // where its setup is named, the setup, and its numbers
    Part cover[kCount], lent[kCount], body;

    bool read(uint64_t from, void* to, size_t size) const {
        SIZE_T got = 0;
        return from > 0xFFFF && ReadProcessMemory(process, reinterpret_cast<void*>(from), to, size, &got) && got == size;
    }
    template <class T> T at(uint64_t from) const { T v{}; return read(from, &v, sizeof v) ? v : T{}; }

    bool module() {
        HMODULE all[1024]; DWORD size = 0;
        if (!K32EnumProcessModules(process, all, sizeof all, &size)) return false;
        for (size_t i = 0; i < std::min<size_t>(size / sizeof(HMODULE), 1024); ++i) {
            wchar_t name[MAX_PATH]{}; MODULEINFO info{};
            K32GetModuleBaseNameW(process, all[i], name, MAX_PATH);
            if (!wcsncmp(name, L"larp-image", 10) && K32GetModuleInformation(process, all[i], &info, sizeof info)
                && info.SizeOfImage > kOrigin + 8) base = reinterpret_cast<uint64_t>(info.lpBaseOfDll);
        }
        return base != 0;
    }
    Part part(uint64_t origin, const std::vector<uint32_t>& offsets, uint32_t number, uint32_t which = 0) const {
        size_t low = 0, high = offsets.size(); // sorted by number
        while (low < high) {
            const size_t mid = (low + high) / 2;
            if (at<uint32_t>(origin + offsets[mid] + 0x20) < number) low = mid + 1; else high = mid;
        }
        const uint64_t entry = low < offsets.size() ? origin + offsets[low] : 0;
        if (!entry || at<uint32_t>(entry + 0x20) != number || at<uint32_t>(entry + 0x28) <= which) return {};
        Part p;
        p.pointer = at<uint64_t>(entry + 0x30);
        p.asset = at<uint64_t>(p.pointer + which * 8ull);
        p.block = at<uint64_t>(p.asset + 0x10);
        return p;
    }
    // Empty when fine. Takes only what looks exactly as expected, so another build of the game is left alone.
    std::string find() {
        if (!base && !module()) return "the game's module isn't there";
        const auto origin = at<uint64_t>(base + kOrigin), list = at<uint64_t>(base + kList);
        const auto count = at<uint32_t>(list + 0x14);
        if (!origin || !list || count < 100 || count > 100000) return "no list of parts";
        std::vector<uint32_t> offsets(count);
        if (!read(at<uint64_t>(list + 0x18), offsets.data(), count * 4ull)) return "no list of parts";
        for (int i = 0; i < kCount; ++i) {
            cover[i] = part(origin, offsets, kParts[i]);
            lent[i] = part(origin, offsets, kLent[i]);
            if (!cover[i].block || at<uint32_t>(cover[i].block + 0x20) != kPlaces[i] || at<uint32_t>(cover[i].block + 0x28) != kOwn[i])
                return "a part is not as expected";
            if (!lent[i].block || at<uint32_t>(lent[i].block + 0x20) != kWrapPlace || at<uint32_t>(lent[i].block + 0x2C) != kPattern)
                return "a wrap is not as expected";
        }
        body = part(origin, offsets, kBody, 1);
        if (!body.block || at<uint32_t>(body.block + 0x20) != kWrapPlace || at<uint32_t>(body.block + 0x2C) != 0) return "the body's wrap is not as expected";
        return "";
    }
    bool write(uint64_t where, uint64_t value, size_t size) const {
        SIZE_T done = 0;
        return WriteProcessMemory(process, reinterpret_cast<void*>(where), &value, size, &done) && done == size;
    }
    uint64_t value(uint64_t where, size_t size) const { return size == 8 ? at<uint64_t>(where) : at<uint32_t>(where); }
    bool change(uint64_t where, uint64_t to, size_t size) {
        const Change c{where, value(where, size), to, size};
        if (!write(where, to, size)) return false;
        changes.push_back(c);
        return true;
    }
    bool undo() {
        bool fine = true;
        for (; !changes.empty(); changes.pop_back()) {
            const Change& c = changes.back(); // somebody else's by now: not ours to touch
            fine = value(c.where, c.size) == c.now && write(c.where, c.was, c.size) && fine;
        }
        return fine;
    }
    std::string set(const Order& order) {
        if (!undo()) return "the parts moved";
        if (order == Order{}) return "";
        if (const auto problem = find(); !problem.empty()) return problem;
        bool fine = true;
        for (int i = 0; i < kCount && fine; ++i) {
            const Look& want = i < kSmall ? order.grip : order.metal;
            if (!want.look) continue;
            if (!want.wrap) fine = change(cover[i].block + 0x28, want.look, 4);
            else fine = change(lent[i].block + 0x20, kPlaces[i], 4) && change(lent[i].block + 0x28, want.look, 4)
                && change(cover[i].pointer, lent[i].asset, 8);
        }
        if (fine && order.body.look) fine = change(body.block + 0x28, order.body.look, 4) && change(body.pointer, body.asset, 8);
        if (!fine) undo();
        return fine ? "" : "can't be changed";
    }
};

// The order in the script's file; `before` when it is missing or half-written.
inline Order ordered(const std::string& s, const Order& before) {
    size_t i = s.find("\"looks\"");
    if (i == std::string::npos || (i = s.find(':', i)) == std::string::npos || (i = s.find('"', i)) == std::string::npos) return before;
    const size_t end = s.find('"', ++i);
    if (end == std::string::npos || end == i) return before;
    Order out;
    Look* const all[] = {&out.grip, &out.metal, &out.body};
    int n = 0;
    for (; i < end; ++i, ++n) {
        if (n == 3) return before;
        Look& l = *all[n];
        if (s[i] == 'W') { l.wrap = true; ++i; }
        const size_t from = i;
        for (; i < end && s[i] != ' '; ++i) {
            const char c = s[i];
            const int d = c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
            if (d < 0 || i - from >= 8) return before;
            l.look = l.look * 16 + d;
        }
        if (i == from) return before;
    }
    return n == 1 || n == 3 ? out : before;
}
}
