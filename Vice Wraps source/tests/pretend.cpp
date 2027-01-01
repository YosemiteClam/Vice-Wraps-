// A pretend game with a real graphics card: gun wrap pictures made and filled as the layer does it. Loads the plugin, picks
// designs as the script does and reads every picture back.
#include "../plugin/guns.h"
#include <cstdio>
#include <random>
#include <thread>
namespace fs = std::filesystem; using Microsoft::WRL::ComPtr; using paint::Bytes;
static int bad = 0; static void check(const char* what, bool ok, const std::string& more = "") { printf("%s %s %s\n", ok ? "ok  " : "FAIL", what, more.c_str()); fflush(stdout); bad += !ok; }
static ComPtr<ID3D12Device> device; static ComPtr<ID3D12CommandQueue> queue; static ComPtr<ID3D12Heap> heap; static UINT64 heap_at = 0;
struct Tex { ComPtr<ID3D12Resource> r; int first; };
struct Once {
    ComPtr<ID3D12CommandAllocator> a; ComPtr<ID3D12GraphicsCommandList> l; ComPtr<ID3D12Fence> f; ComPtr<ID3D12Resource> b;
    explicit Once(bool up) {
        device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&a)); device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, a.Get(), nullptr, IID_PPV_ARGS(&l)); device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&f));
        const D3D12_HEAP_PROPERTIES p{up ? D3D12_HEAP_TYPE_UPLOAD : D3D12_HEAP_TYPE_READBACK}; const D3D12_RESOURCE_DESC d{D3D12_RESOURCE_DIMENSION_BUFFER, 0, 400000, 1, 1, 1, DXGI_FORMAT_UNKNOWN, {1, 0}, D3D12_TEXTURE_LAYOUT_ROW_MAJOR};
        device->CreateCommittedResource(&p, D3D12_HEAP_FLAG_NONE, &d, up ? D3D12_RESOURCE_STATE_GENERIC_READ : D3D12_RESOURCE_STATE_COPY_DEST, nullptr, IID_PPV_ARGS(&b));
    }
    void move(ID3D12Resource* r, UINT from, UINT to) { D3D12_RESOURCE_BARRIER x{}; x.Transition = {r, D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES, D3D12_RESOURCE_STATES(from), D3D12_RESOURCE_STATES(to)}; l->ResourceBarrier(1, &x); }
    void copy(const Tex& t, int level, UINT64 at, bool in) {
        D3D12_TEXTURE_COPY_LOCATION x{t.r.Get(), D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX, {}}, y{b.Get(), D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, {}}; x.SubresourceIndex = level - t.first;
        y.PlacedFootprint = {at, {t.r->GetDesc().Format, 512u >> level, 512u >> level, 1, card::pitch(level)}}; l->CopyTextureRegion(in ? &x : &y, 0, 0, 0, in ? &y : &x, nullptr);
    }
    void go() { l->Close(); ID3D12CommandList* one = l.Get(); queue->ExecuteCommandLists(1, &one); queue->Signal(f.Get(), 1); while (f->GetCompletedValue() < 1) Sleep(1); }
};
static UINT64 room(int l) { return (UINT64{card::pitch(l)} * card::blocks(l) + 511) & ~511ull; }
static Tex make(const Bytes& chain, int first) {
    Tex t{nullptr, first}; const UINT size = 512u >> first; const D3D12_RESOURCE_DESC d{D3D12_RESOURCE_DIMENSION_TEXTURE2D, 0, size, size, 1, static_cast<UINT16>(8 - first), DXGI_FORMAT_BC1_UNORM_SRGB, {1, 0}, D3D12_TEXTURE_LAYOUT_UNKNOWN};
    device->CreatePlacedResource(heap.Get(), heap_at, &d, D3D12_RESOURCE_STATE_COPY_DEST, nullptr, IID_PPV_ARGS(&t.r)); heap_at += 256 << 10;
    Once o(true); uint8_t* m; o.b->Map(0, nullptr, reinterpret_cast<void**>(&m)); UINT64 at = 0;
    for (int l = first; l < card::kLevels; at += room(l), ++l) { for (int y = 0; y < card::blocks(l); ++y) std::memcpy(m + at + y * card::pitch(l), &chain[card::start_of(l) + size_t(y) * card::blocks(l) * 8], card::blocks(l) * 8); o.copy(t, l, at, true); }
    o.move(t.r.Get(), D3D12_RESOURCE_STATE_COPY_DEST, 0xC0); o.go(); return t;
}
static void fill(const Tex& t, const Bytes& chain) {
    Once o(true); o.move(t.r.Get(), 0xC0, D3D12_RESOURCE_STATE_COPY_DEST); const int first = t.first; uint8_t* m; o.b->Map(0, nullptr, reinterpret_cast<void**>(&m)); UINT64 at = 0;
    for (int l = first; l < card::kLevels; at += room(l), ++l) { for (int y = 0; y < card::blocks(l); ++y) std::memcpy(m + at + y * card::pitch(l), &chain[card::start_of(l) + size_t(y) * card::blocks(l) * 8], card::blocks(l) * 8); o.copy(t, l, at, true); }
    o.move(t.r.Get(), D3D12_RESOURCE_STATE_COPY_DEST, 0xC0); o.go();
}
static bool holds(const Tex& t, const Bytes& chain) {
    Once o(false); UINT64 at = 0; o.move(t.r.Get(), 0xC0, D3D12_RESOURCE_STATE_COPY_SOURCE); for (int l = t.first; l < card::kLevels; at += room(l), ++l) o.copy(t, l, at, false);
    o.move(t.r.Get(), D3D12_RESOURCE_STATE_COPY_SOURCE, 0xC0); o.go(); const uint8_t* m; o.b->Map(0, nullptr, reinterpret_cast<void**>(const_cast<uint8_t**>(&m))); at = 0; bool same = true;
    for (int l = t.first; l < card::kLevels; at += room(l), ++l) for (int y = 0; y < card::blocks(l); ++y) same &= std::memcmp(m + at + y * card::pitch(l), &chain[card::start_of(l) + size_t(y) * card::blocks(l) * 8], card::blocks(l) * 8) == 0;
    return same;
}
static const int kTurn[] = {3, 207, 40, 116, 212, 21, 68};
int wmain(int, wchar_t** v) {
    { // ours: what comes out of the blocks is what was drawn
        double worst = 0; bool level = true;
        for (int n = own::kFirst; n < own::kFirst + own::kCount; ++n) {
            const Bytes c = own::chain_of(n); double off = 0;
            for (size_t i = 0; i < 128 * 128; ++i) { uint64_t b; std::memcpy(&b, &c[i * 8], 8); const uint32_t a = b & 0xFFFF, e = b >> 16 & 0xFFFF; level &= a > e || (a == e && b >> 32 == 0);
                for (int j = 0; j < 16; ++j) { const int k = b >> (32 + 2 * j) & 3; const auto want = own::at(own::kLooks[n - own::kFirst], int(i % 128) * 4 + j % 4, int(i / 128) * 4 + j / 4);
                    for (int q = 0; q < 3; ++q) { const auto part = [&](uint32_t x) { return q == 0 ? (x >> 11) * 255 / 31.0 : q == 1 ? (x >> 5 & 63) * 255 / 63.0 : (x & 31) * 255 / 31.0; }; const double p = part(a), r = part(e); off += std::abs((k == 0 ? p : k == 1 ? r : k == 2 ? (2 * p + r) / 3 : (p + 2 * r) / 3) - want[q]); } } }
            worst = std::max(worst, off / (512 * 512 * 3));
        }
        check("our own colors come out right", level && worst < 4, "off by " + std::to_string(worst) + " of 255");
        if (v[1] && !wcscmp(v[1], L"draw")) { std::ofstream out(v[2], std::ios::binary); for (int n = own::kFirst; n < own::kFirst + own::kCount; ++n) { const Bytes c = own::chain_of(n); out.write(reinterpret_cast<const char*>(c.data()), c.size()); } return 0; }
    }
    const fs::path root = v[1], game = v[2], pool = game / L"data" / L"ttdb" / guns::kPool; fs::remove_all(root); fs::create_directories(root / "VODKA/scripts/.data");
    SetEnvironmentVariableW(L"LOCALAPPDATA", root.c_str()); SetEnvironmentVariableW(L"VISE_GAME_DIR", game.c_str());
    constexpr int kAll = int(std::size(guns::kBases)); const auto kind = [](int n, int i) { return n ? kTurn[(n + i) % 7] : 0; }; // a different one for each base
    const auto list = [&](int n) { std::string s; for (int i = 0; i < kAll; ++i) s += (i ? "," : "") + std::to_string(kind(n, i)); return s; };
    const auto ask = [&](int n) { std::ofstream(root / "VODKA/scripts/.data/vice_wraps.json") << "{\"design\":5,\"paint\":\"" << list(n) << "\",\"x\":1}"; }; ask(0);
    std::map<int, Bytes> designs; bool read = true; for (int n = 1; n < own::kFirst + own::kCount; ++n) if (guns::usable(n)) try { designs[n] = guns::design(pool, n); } catch (const std::exception& e) { read = false; printf("  %d: %s\n", n, e.what()); }
    check("all designs can be read or drawn", read && designs.size() == 59 + 49 + own::kCount, std::to_string(designs.size())); if (!read) return 1; Bytes own[kAll]; for (int i = 0; i < kAll; ++i) own[i] = guns::chain_of(pool, guns::kBases[i]); check("the wraps' own pictures can be read", true);
    if (FAILED(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_0, IID_PPV_ARGS(&device)))) { printf("no card\n"); return 2; }
    const D3D12_COMMAND_QUEUE_DESC qd{D3D12_COMMAND_LIST_TYPE_DIRECT}; device->CreateCommandQueue(&qd, IID_PPV_ARGS(&queue)); const D3D12_HEAP_DESC hd{256ull << 20, {D3D12_HEAP_TYPE_DEFAULT}, 0, D3D12_HEAP_FLAG_ALLOW_ONLY_NON_RT_DS_TEXTURES}; device->CreateHeap(&hd, IID_PPV_ARGS(&heap));
    if (v[4]) check("CamRoll's plugin loads first", LoadLibraryW(v[4]) != nullptr); check("the plugin loads", LoadLibraryW(v[3]) != nullptr); Sleep(4000);
    std::atomic<bool> run{true}; std::thread frames([&] { ComPtr<ID3D12CommandAllocator> a; ComPtr<ID3D12GraphicsCommandList> l; device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&a)); device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, a.Get(), nullptr, IID_PPV_ARGS(&l)); l->Close(); while (run) { ID3D12CommandList* one = l.Get(); queue->ExecuteCommandLists(1, &one); Sleep(8); } });
    std::vector<Tex> guns_; for (int i = 0; i < kAll; ++i) guns_.push_back(make(own[i], i < 8 ? 0 : 1)); guns_.push_back(make(own[1], 2));
    const auto which = [](int i) { return i == kAll ? 1 : i; }; std::mt19937 rng(5); std::vector<Tex> others; std::vector<Bytes> what;
    for (int i = 0; i < 300; ++i) { Bytes b(card::kChain); for (size_t k = 0; k < b.size(); k += 4) { const uint32_t r = rng(); std::memcpy(&b[k], &r, 4); } others.push_back(make(b, i % 3)); if (i < 30) what.push_back(b); }
    const Tex real = make(designs[2], 1); Sleep(3000); // another gun that really has design 2
    const auto all = [&](int n) { for (int i = 0; i <= kAll; ++i) if (!holds(guns_[i], n ? designs[kind(n, which(i))] : own[which(i)])) return false; return true; };
    check("nothing asked: as the game made them", all(0));
    for (int n : {1, 2, 3, 0, 4}) { ask(n); const auto t0 = GetTickCount64(); while (!all(n) && GetTickCount64() - t0 < 5000) Sleep(20); check(("design " + std::to_string(n)).c_str(), all(n), std::to_string(GetTickCount64() - t0) + " ms"); }
    guns_[1] = make(own[1], 1); const auto t1 = GetTickCount64(); while (!all(4) && GetTickCount64() - t1 < 6000) Sleep(30); check("a gun taken out later gets it too", all(4), std::to_string(GetTickCount64() - t1) + " ms");
    // The game fills its big sizes a little after ours went on: they are done once more
    { guns_[0] = make(own[0], 0); const auto t2 = GetTickCount64(); while (!holds(guns_[0], designs[kind(4, 0)]) && GetTickCount64() - t2 < 3000) Sleep(10); check("a new gun is painted quickly", GetTickCount64() - t2 < 600, std::to_string(GetTickCount64() - t2) + " ms");
      fill(guns_[0], own[0]); Sleep(1600); check("the game fills late: painted again", all(4)); }
    ask(0); Sleep(1500); check("back to the game's own", all(0)); check("the gun that has design 2 itself is left alone", holds(real, designs[2]));
    bool rest = true; for (int i = 0; i < 30; ++i) rest &= holds(others[i], what[i]); check("other pictures as they were", rest); check("the card is still fine", device->GetDeviceRemovedReason() == S_OK);
    run = false; frames.join(); printf("%s\n", bad ? "failed" : "all passed"); fflush(stdout); TerminateProcess(GetCurrentProcess(), bad);
}
