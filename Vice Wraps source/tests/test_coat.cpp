// The parts of a gun in a pretend game's memory: are they set, and put back, as the plugin should?
#include "../plugin/coat.h"
#include <cstdio>
#include <cstring>
static int bad = 0;
static void check(const char* n, bool ok) { printf("%s%s\n", ok ? "ok   " : "FAIL ", n); bad += !ok; }
int main() {
    using namespace coat;
    std::vector<uint8_t> image(kOrigin + 64), pool(1 << 20);
    const auto P = reinterpret_cast<uint64_t>(pool.data()), I = reinterpret_cast<uint64_t>(image.data());
    auto put = [&](size_t o, auto x) { memcpy(&pool[o], &x, sizeof x); };
    const uint64_t list = P + 0x100, offs = P + 0x1000;
    memcpy(&image[kOrigin], &P, 8); memcpy(&image[kList], &list, 8);
    std::vector<uint32_t> parts; for (uint32_t i = 1; i <= 300; ++i) parts.push_back(i * 0x00D00001u);
    for (int i = 0; i < kCount; ++i) { parts.push_back(kParts[i]); parts.push_back(kLent[i]); }
    parts.push_back(kBody); size_t bodyAt = 0;
    std::sort(parts.begin(), parts.end());
    put(0x114, uint32_t(parts.size())); put(0x118, offs);
    size_t cover[kCount]{}, lent[kCount]{};
    for (size_t i = 0; i < parts.size(); ++i) {
        const uint32_t e = uint32_t(0x4000 + i * 0x200); put(0x1000 + i * 4, e); put(e + 0x20, parts[i]); put(e + 0x28, 1u); put(e + 0x30, P + e + 0x60);
        put(e + 0x60, P + e + 0x80); put(e + 0x90, P + e + 0xC0); put(e + 0xC0 + 0x28, 7u);
        if (parts[i] == kBody) { bodyAt = e; put(e + 0x28, 2u); put(e + 0x68, P + e + 0x100); put(e + 0x110, P + e + 0x140); put(e + 0x160, kWrapPlace); put(e + 0x168, 9u); }
        for (int k = 0; k < kCount; ++k) {
            if (parts[i] == kParts[k]) { cover[k] = e; put(e + 0xC0 + 0x20, kPlaces[k]); put(e + 0xC0 + 0x28, kOwn[k]); }
            if (parts[i] == kLent[k]) { lent[k] = e; put(e + 0xC0 + 0x20, kWrapPlace); put(e + 0xC0 + 0x28, 9u); put(e + 0xC0 + 0x2C, kPattern); }
        }
    }
    auto u32 = [&](size_t o) { uint32_t a; memcpy(&a, &pool[o], 4); return a; };
    auto u64 = [&](size_t o) { uint64_t a; memcpy(&a, &pool[o], 8); return a; };
    auto finish = [&](uint32_t x) { bool ok = true; for (int k = 0; k < kSmall; ++k) ok = ok && u32(cover[k] + 0xE8) == x && u64(cover[k] + 0x60) == P + cover[k] + 0x80; return ok; };
    auto wrapped = [&](uint32_t x, int a, int b) { bool ok = true; for (int k = a; k < b; ++k) ok = ok && u64(cover[k] + 0x60) == P + lent[k] + 0x80
        && u32(lent[k] + 0xE0) == kPlaces[k] && u32(lent[k] + 0xE8) == x && u32(cover[k] + 0xE8) == kOwn[k]; return ok; };
    auto plain = [&](int a, int b) { bool ok = true; for (int k = a; k < b; ++k) ok = ok && u64(cover[k] + 0x60) == P + cover[k] + 0x80 && u32(cover[k] + 0xE8) == kOwn[k]; return ok; };
    auto bodied = [&](uint32_t x) { return u64(bodyAt + 0x60) == P + bodyAt + 0x100 && u32(bodyAt + 0x168) == x; };
    const Look chrome{0x774DF077}, gold{0x5B4BC0F0}, duck{0xC79C4B72, true}, tiger{0x71AAF183, true};
    Coat g; g.base = I; const auto was = pool;
    check("chrome on the small parts only", g.set({chrome}).empty() && finish(0x774DF077) && plain(kSmall, kCount));
    check("straight to a wrap", g.set({duck}).empty() && wrapped(0xC79C4B72, 0, kSmall) && plain(kSmall, kCount));
    check("a wrap on the metal too", g.set({duck, tiger}).empty() && wrapped(0xC79C4B72, 0, kSmall) && wrapped(0x71AAF183, kSmall, kCount));
    check("all three", g.set({chrome, tiger, gold}).empty() && finish(0x774DF077) && wrapped(0x71AAF183, kSmall, kCount) && bodied(0x5B4BC0F0));
    check("only the body", g.set({{}, {}, gold}).empty() && bodied(0x5B4BC0F0) && plain(0, kCount));
    check("back, nothing else touched", g.set({}).empty() && pool == was);
    put(cover[1] + 0xE8, 9u); auto other = pool;
    check("another build is left alone", !g.set({chrome}).empty() && pool == other);
    pool = was; put(lent[0] + 0xEC, 0u); other = pool;
    check("another build's wraps too", !g.set({duck}).empty() && pool == other);
    pool = was; put(bodyAt + 0x160, 3u); other = pool;
    check("another build's body too", !g.set({{}, {}, gold}).empty() && pool == other);
    pool = was; check("fine again", g.set({duck, duck, chrome}).empty() && wrapped(0xC79C4B72, 0, kCount)); g.set({}); check("and back", pool == was);
    Coat none; none.base = P; check("no list", !none.set({chrome}).empty());
    const Order five{{5}}, w{{6, true}, {7, true}, {8}};
    check("order read", ordered("{\"looks\":\"774DF077 WC79C4B72 5B4BC0F0\",\"a\":1}", {}) == Order{chrome, duck, gold} && ordered("{\"looks\":\"0\"}", five) == Order{} && ordered("{\"looks\":\"0 W71AAF183 0\"}", {}) == Order{{}, tiger, {}});
    for (const char* s : {"{\"looks\":\"774D", "{}", "{\"looks\":\"zz\"}", "{\"looks\":\"\"}", "{\"looks\":\"W\"}", "{\"looks\":\"0 0\"}", "{\"looks\":\"1 2 3 4\"}", "{\"looks\":\"123456789\"}", "{\"looks\":\"1  2\"}"})
        check(s, ordered(s, five) == five && ordered(s, w) == w);
    puts(bad ? "failed" : "all passed"); return bad;
}
