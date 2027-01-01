// Paints designs over the pictures of the game's gun wraps while it runs. The script (vice_wraps.luau) puts one of those
// wraps on each gun and says in scripts/.data/vice_wraps.json which design each has: "paint": "3,0,21,..", in the order of
// guns::kBases, 0 is the game's own. Log: scripts/vice-wraps.log
#include "guns.h"
#include "coat.h"
#include <windows.h>
namespace fs = std::filesystem;
using paint::Bytes;

static fs::path folder(const wchar_t* variable) { wchar_t v[MAX_PATH]{}; GetEnvironmentVariableW(variable, v, MAX_PATH); return v; }
static fs::path scripts() { return folder(L"LOCALAPPDATA") / L"VODKA" / L"scripts"; }
static void note(const std::string& text) {
    SYSTEMTIME t; GetLocalTime(&t); char when[32];
    sprintf_s(when, "%02d:%02d:%02d.%03d ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    std::ofstream(scripts() / L"vice-wraps.log", std::ios::app) << when << text << "\n";
}
static fs::path game() {
    if (const auto set = folder(L"VISE_GAME_DIR"); !set.empty()) return set;
    std::ifstream in(folder(L"APPDATA") / L"app.skuza.vodka" / L"launcher-config.json");
    const std::string s((std::istreambuf_iterator<char>(in)), {});
    size_t i = s.find("\"gameDir\"");
    if (i == std::string::npos || (i = s.find('"', s.find(':', i))) == std::string::npos) return {};
    std::string dir;
    for (++i; i < s.size() && s[i] != '"'; ++i) { if (s[i] == '\\') ++i; dir += s[i]; }
    return fs::path(std::u8string(dir.begin(), dir.end()));
}
constexpr size_t kOwn = std::size(guns::kBases);
using Asked = std::array<int, kOwn>;
static Asked asked(const Asked& before) { // half-written or missing: as before
    std::ifstream in(scripts() / L".data" / L"vice_wraps.json", std::ios::binary);
    const std::string s((std::istreambuf_iterator<char>(in)), {});
    size_t i = s.find("\"paint\"");
    if (i == std::string::npos || (i = s.find(':', i)) == std::string::npos || (i = s.find('"', i)) == std::string::npos) return before;
    const size_t end = s.find('"', ++i);
    if (end == std::string::npos) return before;
    Asked out{};
    size_t n = 0;
    for (; i < end && n < kOwn; ++n) {
        int v = 0;
        for (; i < end && s[i] >= '0' && s[i] <= '9' && v < 1000; ++i) v = v * 10 + (s[i] - '0');
        if (!guns::usable(v) || (i < end && s[i] != ',')) return before;
        out[n] = v;
        ++i;
    }
    return n == kOwn ? out : before;
}

static DWORD WINAPI follow_coat(void*) { // quick and apart from the painting, the script waits for it
    coat::Coat plastic;
    coat::Order order;
    fs::file_time_type seen{};
    std::string said;
    for (;; Sleep(15)) {
        std::error_code bad;
        const auto file = scripts() / L".data" / L"vice_wraps.json";
        const auto when = fs::last_write_time(file, bad);
        if (bad || when == seen) continue;
        std::ifstream in(file, std::ios::binary);
        const std::string s((std::istreambuf_iterator<char>(in)), {});
        if (s.empty()) continue;
        seen = when;
        const coat::Order want = coat::ordered(s, order);
        if (want == order) continue;
        order = want;
        const std::string problem = plastic.set(want);
        if (!problem.empty() && problem != said) note("plastic: " + (said = problem));
    }
}

static DWORD WINAPI run(void*) {
    std::ofstream(scripts() / L"vice-wraps.log", std::ios::trunc); // only this start
    std::array<Bytes, kOwn> own;
    std::map<int, Bytes> designs; // kept: the card compares them by where they are
    std::vector<card::Version> known;
    const fs::path pool = game() / L"data" / L"ttdb" / guns::kPool;
    for (size_t i = 0; i < kOwn; ++i) {
        try { own[i] = guns::chain_of(pool, guns::kBases[i]); known.push_back({own[i].data(), i, guns::look_of(own[i])}); }
        catch (const std::exception& e) { note("pattern " + std::to_string(i) + ": " + e.what()); }
    }
    while (!GetModuleHandleW(L"D3D12Core.dll")) Sleep(20);
    Sleep(1500); // after CamRoll, which waits for the same: one at a time
    int tables = 0;
    const std::string problem = card::start(tables);
    note(problem.empty() ? "watching for " + std::to_string(known.size()) + " patterns" : "PROBLEM: " + problem);
    if (!problem.empty() || known.empty()) return 0;
    card::Painter painter;
    std::string said;
    Asked design{};
    ULONGLONG next = 0, again = 0;
    for (;; Sleep(50)) {
        try {
            const Asked want = asked(design);
            const bool changed = want != design;
            design = want; // one that can't be read is not tried again and again
            if (changed) for (const int d : want) if (d > 0 && !designs.count(d)) designs[d] = guns::design(pool, d);
            const auto now = [&](size_t i) { const auto it = designs.find(design[i]); return it == designs.end() ? own[i].data() : it->second.data(); };
            const auto start = GetTickCount64();
            int found = 0;
            if (GetTickCount64() >= next) {
                found = painter.look(known);
                next = GetTickCount64() + (painter.more ? 0 : 150);
                if (found) again = GetTickCount64() + 900;
                if (!painter.problem.empty() && painter.problem != said) note("PROBLEM: " + (said = painter.problem));
                if (found) {
                    std::array<int, kOwn> n{};
                    { const std::lock_guard hold(card::lock); for (const auto& [id, t] : card::noted) if (t.is) ++n[t.which]; }
                    std::string text = "on the card now:";
                    for (size_t i = 0; i < kOwn; ++i) text += " pattern " + std::to_string(i) + " x" + std::to_string(n[i]);
                    note(text + ", " + std::to_string(painter.looked) + " looked at");
                }
            }
            // Painted right after it was made: the game may still have been filling it
            const bool twice = again && GetTickCount64() >= again;
            if (twice) { again = 0; painter.anew([&](size_t i) { return own[i].data(); }); }
            if (changed || found || twice) {
                const int n = painter.paint(now);
                if (!painter.problem.empty()) note("PROBLEM: " + painter.problem);
                std::string list;
                for (const int d : design) list += (list.empty() ? "" : ",") + std::to_string(d);
                note("designs " + list + ": " + std::to_string(n) + " painted in " + std::to_string(GetTickCount64() - start) + " ms");
            }
        } catch (const std::exception& e) { note(std::string("problem: ") + e.what()); }
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, void*) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        HMODULE pinned = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&run), &pinned);
        if (HANDLE thread = CreateThread(nullptr, 0, follow_coat, nullptr, 0, nullptr)) CloseHandle(thread);
        if (HANDLE thread = CreateThread(nullptr, 0, run, nullptr, 0, nullptr)) CloseHandle(thread);
    }
    return TRUE;
}
