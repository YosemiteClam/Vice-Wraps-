// From CamRoll's companion/card.h, for gun wraps: the pictures come as chains (one size after the other, rows in order).
// Paints over textures on the graphics card while the game runs.
// The layer keeps a streamed texture on the card only. Every texture of a camera's size is noted when it is made and forgotten
// when it goes. About once a second the new ones are looked at, on the game's graphics queue just before one of its submissions:
// a small size of each is copied out, and one that is a camera's (compared with every version we know) is remembered. New paint
// goes to those the same way, so all of it is in order with the game's own work.
#pragma once
#include <windows.h>
#include <d3d12.h>
#include <wrl/client.h>
#include <atomic>
#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include "pool.h"
extern "C" const size_t slot_placed, slot_placed1, slot_placed2, slot_committed, slot_execute;

namespace card {
using Microsoft::WRL::ComPtr;
using paint::Bytes;
constexpr int kLevels = 6;       // 512 to 16 pixels: those paint.h knows the places of
constexpr int kLook = 3;         // compared: 64 pixels, 16 x 16 blocks
constexpr UINT kState = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_COPY_SOURCE; // how the layer leaves them
constexpr int blocks(int level) { return 128 >> level; }
constexpr UINT pitch(int level) { return static_cast<UINT>(std::max(256, blocks(level) * 8)); }

// One size, row after row, out of the console's order.
inline Bytes level_of(const uint8_t* tiled, int level) {
    const int n = blocks(level);
    Bytes out(size_t(n) * n * 8);
    for (size_t i = 0; i < paint::kSize / 8; ++i) {
        const auto at = paint::place_of(i);
        if (at.level == level && at.x < n && at.y < n) std::memcpy(&out[(size_t(at.y) * n + at.x) * 8], tiled + i * 8, 8);
    }
    return out;
}

// Where a size starts in a chain.
constexpr size_t start_of(int level) { size_t at = 0; for (int l = 0; l < level; ++l) at += size_t(blocks(l)) * blocks(l) * 8; return at; }
constexpr size_t kChain = start_of(kLevels);

struct Noted { ID3D12Resource* texture; int first, levels; ULONGLONG made; int looks; const uint8_t* is; size_t which; }; // is: the version in it, if it is ours
inline std::mutex lock;                                   // over all below
inline std::unordered_map<uint64_t, Noted> noted;
inline uint64_t next_id = 1;
inline std::function<bool(ID3D12CommandQueue*)> job;      // done before the graphics queue's next submission; false: not on this queue
inline std::atomic<bool> waiting{false};
inline std::map<ID3D12CommandQueue*, uint64_t> busy;      // direct queues, how many submissions
inline std::atomic<uint64_t> made_count{0};

// Goes with its texture, and tells us.
constexpr GUID kTag = {0x5c1e6d0b, 0x7f0c, 0x4a55, {0x9c, 0x31, 0x43, 0x52, 0x4c, 0x4c, 0x49, 0x56}};
class Tag final : public IUnknown {
public:
    explicit Tag(uint64_t id) : id_(id) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (iid != __uuidof(IUnknown)) { *out = nullptr; return E_NOINTERFACE; }
        *out = this; AddRef(); return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++count_; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG left = --count_;
        if (left == 0) { { const std::lock_guard hold(lock); noted.erase(id_); } delete this; }
        return left;
    }
private:
    ~Tag() = default;
    std::atomic<ULONG> count_{1};
    uint64_t id_;
};

template <class Desc> void note(const Desc* d, HRESULT hr, void** out) {
    if (FAILED(hr) || !d || !out || !*out || d->Dimension != D3D12_RESOURCE_DIMENSION_TEXTURE2D || d->Width != d->Height || d->DepthOrArraySize != 1) return;
    if (d->Format != DXGI_FORMAT_BC1_TYPELESS && d->Format != DXGI_FORMAT_BC1_UNORM && d->Format != DXGI_FORMAT_BC1_UNORM_SRGB) return;
    int first = 0;
    while (first < kLook && (512u >> first) != d->Width) ++first;
    if ((512u >> first) != d->Width || first + d->MipLevels <= kLook || d->MipLevels > 10) return;
    ComPtr<ID3D12Resource> r;
    if (FAILED(static_cast<IUnknown*>(*out)->QueryInterface(IID_PPV_ARGS(&r)))) return;
    uint64_t id;
    { const std::lock_guard hold(lock); id = next_id++; noted[id] = {r.Get(), first, d->MipLevels, GetTickCount64(), 0, nullptr, 0}; }
    ++made_count;
    auto* tag = new Tag(id);
    if (FAILED(r->SetPrivateDataInterface(kTag, tag))) { const std::lock_guard hold(lock); noted.erase(id); }
    tag->Release();
}

using Placed = HRESULT(STDMETHODCALLTYPE*)(ID3D12Device*, ID3D12Heap*, UINT64, const D3D12_RESOURCE_DESC*, D3D12_RESOURCE_STATES, const D3D12_CLEAR_VALUE*, REFIID, void**);
using Placed1 = HRESULT(STDMETHODCALLTYPE*)(ID3D12Device*, ID3D12Heap*, UINT64, const D3D12_RESOURCE_DESC1*, D3D12_RESOURCE_STATES, const D3D12_CLEAR_VALUE*, REFIID, void**);
using Placed2 = HRESULT(STDMETHODCALLTYPE*)(ID3D12Device*, ID3D12Heap*, UINT64, const D3D12_RESOURCE_DESC1*, D3D12_BARRIER_LAYOUT, const D3D12_CLEAR_VALUE*, UINT32, const DXGI_FORMAT*, REFIID, void**);
using Committed = HRESULT(STDMETHODCALLTYPE*)(ID3D12Device*, const D3D12_HEAP_PROPERTIES*, D3D12_HEAP_FLAGS, const D3D12_RESOURCE_DESC*, D3D12_RESOURCE_STATES, const D3D12_CLEAR_VALUE*, REFIID, void**);
using Execute = void(STDMETHODCALLTYPE*)(ID3D12CommandQueue*, UINT, ID3D12CommandList* const*);
inline Placed placed; inline Placed1 placed1; inline Placed2 placed2; inline Committed committed; inline Execute execute;

inline HRESULT STDMETHODCALLTYPE on_placed(ID3D12Device* d, ID3D12Heap* h, UINT64 at, const D3D12_RESOURCE_DESC* desc, D3D12_RESOURCE_STATES s, const D3D12_CLEAR_VALUE* c, REFIID iid, void** out) {
    const HRESULT hr = placed(d, h, at, desc, s, c, iid, out); note(desc, hr, out); return hr;
}
inline HRESULT STDMETHODCALLTYPE on_placed1(ID3D12Device* d, ID3D12Heap* h, UINT64 at, const D3D12_RESOURCE_DESC1* desc, D3D12_RESOURCE_STATES s, const D3D12_CLEAR_VALUE* c, REFIID iid, void** out) {
    const HRESULT hr = placed1(d, h, at, desc, s, c, iid, out); note(desc, hr, out); return hr;
}
inline HRESULT STDMETHODCALLTYPE on_placed2(ID3D12Device* d, ID3D12Heap* h, UINT64 at, const D3D12_RESOURCE_DESC1* desc, D3D12_BARRIER_LAYOUT l, const D3D12_CLEAR_VALUE* c, UINT32 n, const DXGI_FORMAT* f, REFIID iid, void** out) {
    const HRESULT hr = placed2(d, h, at, desc, l, c, n, f, iid, out); note(desc, hr, out); return hr;
}
inline HRESULT STDMETHODCALLTYPE on_committed(ID3D12Device* d, const D3D12_HEAP_PROPERTIES* p, D3D12_HEAP_FLAGS hf, const D3D12_RESOURCE_DESC* desc, D3D12_RESOURCE_STATES s, const D3D12_CLEAR_VALUE* c, REFIID iid, void** out) {
    const HRESULT hr = committed(d, p, hf, desc, s, c, iid, out); note(desc, hr, out); return hr;
}
inline void STDMETHODCALLTYPE on_execute(ID3D12CommandQueue* q, UINT n, ID3D12CommandList* const* lists) {
    if (waiting.load(std::memory_order_acquire) && q->GetDesc().Type == D3D12_COMMAND_LIST_TYPE_DIRECT) {
        const std::lock_guard hold(lock);
        ++busy[q];
        if (job && job(q)) { job = nullptr; waiting = false; }
    }
    execute(q, n, lists);
}

template <class F> bool replace(void* object, size_t slot, F with, F& was) {
    void** at = *static_cast<void***>(object) + slot;
    if (*at == reinterpret_cast<void*>(with)) return true;
    if (was && *at != reinterpret_cast<void*>(was)) return false; // another table with other methods: left alone
    DWORD old;
    if (!VirtualProtect(at, sizeof *at, PAGE_READWRITE, &old)) return false;
    was = reinterpret_cast<F>(*at);
    InterlockedExchangePointer(at, reinterpret_cast<void*>(with));
    VirtualProtect(at, sizeof *at, old, &old);
    return true;
}
template <class I> int tables(ID3D12Device* device) {
    ComPtr<I> d;
    return SUCCEEDED(device->QueryInterface(IID_PPV_ARGS(&d))) && replace(d.Get(), slot_placed, &on_placed, placed) && replace(d.Get(), slot_committed, &on_committed, committed);
}
// Empty: done. The process has one device to a card, so this asks for the game's.
inline std::string start(int& found) {
    const HMODULE dll = GetModuleHandleW(L"d3d12.dll");
    const auto create = dll ? reinterpret_cast<PFN_D3D12_CREATE_DEVICE>(GetProcAddress(dll, "D3D12CreateDevice")) : nullptr;
    ComPtr<ID3D12Device> device;
    if (!create || FAILED(create(nullptr, D3D_FEATURE_LEVEL_12_0, IID_PPV_ARGS(&device)))) return "no graphics device";
    found = tables<ID3D12Device>(device.Get()) + tables<ID3D12Device4>(device.Get()) + tables<ID3D12Device8>(device.Get()) + tables<ID3D12Device10>(device.Get());
    if (ComPtr<ID3D12Device8> d; SUCCEEDED(device.As(&d))) replace(d.Get(), slot_placed1, &on_placed1, placed1);
    if (ComPtr<ID3D12Device10> d; SUCCEEDED(device.As(&d))) replace(d.Get(), slot_placed2, &on_placed2, placed2);
    const D3D12_COMMAND_QUEUE_DESC direct{D3D12_COMMAND_LIST_TYPE_DIRECT, 0, D3D12_COMMAND_QUEUE_FLAG_NONE, 0};
    ComPtr<ID3D12CommandQueue> queue;
    if (FAILED(device->CreateCommandQueue(&direct, IID_PPV_ARGS(&queue)))) return "no graphics queue";
    if (!found || !replace(queue.Get(), slot_execute, &on_execute, execute)) return "the methods can't be replaced";
    return {};
}

// A command list of ours with its buffer, sent once.
struct Work {
    ComPtr<ID3D12Device> device; ComPtr<ID3D12CommandAllocator> memory; ComPtr<ID3D12GraphicsCommandList> list; ComPtr<ID3D12Resource> buffer; ComPtr<ID3D12Fence> fence; UINT64 sent = 0;
    bool prepare(ID3D12CommandQueue* q, UINT64 size, D3D12_HEAP_TYPE heap) {
        const D3D12_HEAP_PROPERTIES p{heap, D3D12_CPU_PAGE_PROPERTY_UNKNOWN, D3D12_MEMORY_POOL_UNKNOWN, 0, 0};
        const D3D12_RESOURCE_DESC d{D3D12_RESOURCE_DIMENSION_BUFFER, 0, size, 1, 1, 1, DXGI_FORMAT_UNKNOWN, {1, 0}, D3D12_TEXTURE_LAYOUT_ROW_MAJOR, D3D12_RESOURCE_FLAG_NONE};
        return SUCCEEDED(q->GetDevice(IID_PPV_ARGS(&device))) && SUCCEEDED(device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&memory)))
            && SUCCEEDED(device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, memory.Get(), nullptr, IID_PPV_ARGS(&list)))
            && SUCCEEDED(device->CreateCommittedResource(&p, D3D12_HEAP_FLAG_NONE, &d, heap == D3D12_HEAP_TYPE_UPLOAD ? D3D12_RESOURCE_STATE_GENERIC_READ : D3D12_RESOURCE_STATE_COPY_DEST, nullptr, IID_PPV_ARGS(&buffer)))
            && SUCCEEDED(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)));
    }
    bool again() { return wait(5000) && SUCCEEDED(memory->Reset()) && SUCCEEDED(list->Reset(memory.Get(), nullptr)); }
    void move(const std::vector<ID3D12Resource*>& all, UINT from, UINT to) {
        std::vector<D3D12_RESOURCE_BARRIER> b(all.size());
        for (size_t i = 0; i < all.size(); ++i) { b[i].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION; b[i].Transition = {all[i], D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES, D3D12_RESOURCE_STATES(from), D3D12_RESOURCE_STATES(to)}; }
        if (!b.empty()) list->ResourceBarrier(static_cast<UINT>(b.size()), b.data());
    }
    void copy(ID3D12Resource* texture, int sub, UINT64 at, int level, bool in) {
        D3D12_TEXTURE_COPY_LOCATION t{texture, D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX, {}}, b{buffer.Get(), D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, {}};
        t.SubresourceIndex = static_cast<UINT>(sub);
        const UINT size = 512u >> level;
        b.PlacedFootprint = {at, {texture->GetDesc().Format, size, size, 1, pitch(level)}};
        list->CopyTextureRegion(in ? &t : &b, 0, 0, 0, in ? &b : &t, nullptr);
    }
    bool send(ID3D12CommandQueue* q) {
        if (FAILED(list->Close())) return false;
        ID3D12CommandList* one = list.Get();
        execute(q, 1, &one);
        return SUCCEEDED(q->Signal(fence.Get(), ++sent));
    }
    bool wait(DWORD ms) const { for (const auto end = GetTickCount64() + ms; fence && fence->GetCompletedValue() < sent; Sleep(1)) if (GetTickCount64() > end) return false; return fence != nullptr; }
};

// Gives `f` to the graphics queue's thread. The game's queue is the one with the most submissions, found out once.
inline ComPtr<ID3D12CommandQueue> game_queue;
inline bool on_queue(const std::function<void(ID3D12CommandQueue*)>& f, DWORD ms = 1500) {
    if (!game_queue) {
        { const std::lock_guard hold(lock); busy.clear(); job = [](ID3D12CommandQueue*) { return false; }; waiting = true; }
        Sleep(200);
        const std::lock_guard hold(lock);
        job = nullptr; waiting = false;
        const auto most = std::max_element(busy.begin(), busy.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
        if (most == busy.end() || most->second < 3) return false;
        game_queue = most->first;
    }
    auto done = std::make_shared<std::atomic<bool>>(false);
    { const std::lock_guard hold(lock); job = [&f, done, q = game_queue.Get()](ID3D12CommandQueue* on) { if (on != q) return false; f(on); *done = true; return true; }; waiting = true; }
    for (const auto end = GetTickCount64() + ms; !*done && GetTickCount64() < end;) Sleep(1);
    const std::lock_guard hold(lock); // not after we have gone
    if (!*done) { job = nullptr; waiting = false; }
    return *done;
}

struct Version { const uint8_t* tiled; size_t texture; Bytes look; };   // one we know, and its small size

class Painter {
public:
    size_t looked = 0; // so far
    std::string problem;
    bool more = false; // there are others waiting to be looked at

    // Those found in the last seconds count as the game's own again, so `paint` does them once more.
    void anew(const std::function<const uint8_t*(size_t)>& own) {
        const std::lock_guard hold(lock);
        const auto time = GetTickCount64();
        for (auto& [id, n] : noted) if (n.is && time - n.made < 6000) n.is = own(n.which);
    }

    // Looks at new textures. Gives how many of them are ours.
    int look(const std::vector<Version>& versions) {
        problem.clear();
        more = false;
        constexpr size_t kMost = 1024;
        constexpr UINT64 kEach = 256 * 16;
        const auto due = [](const Noted& n, ULONGLONG time) { return !n.is && ((n.looks == 0 && time - n.made > 100) || (n.looks == 1 && time - n.made > 700) || (n.looks == 2 && time - n.made > 4000)); }; // newer ones may not be filled yet
        { const std::lock_guard hold(lock); const auto time = GetTickCount64(); if (std::none_of(noted.begin(), noted.end(), [&](const auto& n) { return due(n.second, time); })) return 0; }
        if (!on_queue([](ID3D12CommandQueue*) {})) return 0; // the game rests
        if (!out_) { out_ = std::make_shared<Work>(); if (!out_->prepare(game_queue.Get(), kMost * kEach, D3D12_HEAP_TYPE_READBACK)) { out_.reset(); problem = "no memory to look with"; return 0; } }
        else if (!out_->again()) { problem = "looking can't go on"; return 0; }
        std::vector<uint64_t> ids;
        bool sent = false;
        if (!on_queue([&](ID3D12CommandQueue* q) {
                std::vector<ID3D12Resource*> all; std::vector<int> first;
                const auto time = GetTickCount64();
                for (auto& [id, n] : noted) if (due(n, time)) { ++n.looks; all.push_back(n.texture); first.push_back(n.first); ids.push_back(id); if (ids.size() == kMost) break; }
                out_->move(all, kState, D3D12_RESOURCE_STATE_COPY_SOURCE);
                for (size_t i = 0; i < all.size(); ++i) out_->copy(all[i], kLook - first[i], i * kEach, kLook, false);
                out_->move(all, D3D12_RESOURCE_STATE_COPY_SOURCE, kState);
                sent = out_->send(q);
            })) return 0;
        if (!sent || !out_->wait(5000)) { problem = "the card's textures could not be read"; return 0; }
        const uint8_t* data = nullptr;
        if (FAILED(out_->buffer->Map(0, nullptr, reinterpret_cast<void**>(const_cast<uint8_t**>(&data))))) { problem = "the copy could not be opened"; return 0; }
        int ours = 0;
        Bytes seen(16 * 16 * 8);
        for (size_t i = 0; i < ids.size(); ++i) {
            for (int y = 0; y < 16; ++y) std::memcpy(&seen[size_t(y) * 128], data + i * kEach + size_t(y) * 256, 128);
            for (const auto& v : versions) {
                if (v.look != seen) continue;
                const std::lock_guard hold(lock);
                if (const auto n = noted.find(ids[i]); n != noted.end()) { n->second.is = v.tiled; n->second.which = v.texture; ++ours; }
                break;
            }
        }
        const D3D12_RANGE none{0, 0};
        out_->buffer->Unmap(0, &none);
        looked += ids.size();
        more = ids.size() == kMost;
        return ours;
    }

    // Every camera's texture found so far becomes what `now` says for it. Gives how many were changed.
    int paint(const std::function<const uint8_t*(size_t)>& now) {
        problem.clear();
        std::map<size_t, UINT64> base; // where each texture's new paint starts in the buffer
        UINT64 size = 0;
        {
            const std::lock_guard hold(lock);
            for (const auto& [id, n] : noted) if (n.is && now(n.which) && n.is != now(n.which) && !base.count(n.which)) { base[n.which] = size; for (int l = 0; l < kLevels; ++l) size += room(l); }
        }
        if (base.empty()) return 0;
        if (!on_queue([](ID3D12CommandQueue*) {})) { problem = "the game sent nothing to the card"; return 0; }
        auto in = std::make_shared<Work>();
        uint8_t* memory;
        if (!in->prepare(game_queue.Get(), size, D3D12_HEAP_TYPE_UPLOAD) || FAILED(in->buffer->Map(0, nullptr, reinterpret_cast<void**>(&memory)))) { problem = "no memory for the paint"; return 0; }
        for (const auto& [t, from] : base) {
            UINT64 at = from;
            for (int l = 0; l < kLevels; at += room(l), ++l) {
                const uint8_t* level = now(t) + start_of(l);
                for (int y = 0; y < blocks(l); ++y) std::memcpy(memory + at + size_t(y) * pitch(l), &level[size_t(y) * blocks(l) * 8], size_t(blocks(l)) * 8);
            }
        }
        in->buffer->Unmap(0, nullptr);
        int count = 0;
        bool sent = false;
        if (!on_queue([&](ID3D12CommandQueue* q) {
                std::vector<Noted*> to; std::vector<ID3D12Resource*> all;
                for (auto& [id, n] : noted) if (n.is && base.count(n.which) && n.is != now(n.which)) { to.push_back(&n); all.push_back(n.texture); }
                if (all.empty()) return;
                in->move(all, kState, D3D12_RESOURCE_STATE_COPY_DEST);
                for (Noted* n : to) {
                    UINT64 at = base.at(n->which);
                    for (int l = 0; l < kLevels; at += room(l), ++l) if (l >= n->first && l - n->first < n->levels) in->copy(n->texture, l - n->first, at, l, true);
                }
                in->move(all, D3D12_RESOURCE_STATE_COPY_DEST, kState);
                sent = in->send(q);
                if (sent) for (Noted* n : to) { n->is = now(n->which); ++count; }
            })) { problem = "the game sent nothing to the card"; return 0; }
        if (sent && !in->wait(5000)) { problem = "the new paint did not arrive"; new std::shared_ptr<Work>(in); } // still in use: never let go
        return count;
    }
private:
    static UINT64 room(int l) { return (UINT64{pitch(l)} * blocks(l) + 511) & ~511ull; }
    std::shared_ptr<Work> out_;
};
} // namespace card
