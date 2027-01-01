// Reads the game's texture files (only reads them): the common helpers, and where each design is.
//
// Parts of this file come from the work of others, see THIRD-PARTY-NOTICES.txt:
// - How a .ttpf file is laid out, and how the blocks of a picture are ordered: VISE's scripts/stream-texture/ttpf.py
//   (MIT, letilav0), which has the orders from Mesa's addrlib (MIT, Advanced Micro Devices).
// - Inflate follows puff.c by Mark Adler (zlib license). This is an ALTERED version, rewritten as a C++ class.
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace paint {
using Bytes = std::vector<uint8_t>;

// The game's own keys of the designs' pictures. The pictures are not in here.
struct Design { uint64_t key; };
constexpr Design kDesigns[] = {
    {0x2E0E591657E2CF60}, // 1 Sunset Palms
    {0x85A520E00BBB0251}, // 2 Palm Shadows
    {0xA1617F2B944C6801}, // 3 Hibiscus
    {0xAFBCC1DD712D0AA7}, // 4 Pool Flamingo
    {0x3536E948FB5F4899}, // 5 Night Palms
    {0x0DFC70D74C86D985}, // 6 Lionfish
    {0x120A6948ADE51336}, // 7 Octopus
    {0x10B57D5E7A2B5733}, // 8 Leopard Flowers
    {0x6E6B790BAF0717E0}, // 9 Football Helmets
    {0xA2179BD3CBBA0B79}, // 10 Basketball
    {0x7FF86DD619628578}, // 11 Postage Stamps
    {0x73D5A4875EC9FBB3}, // 12 Roosters
    {0x0BB71C108AA1EA10}, // 13 Aliens
    {0x0CAD9BA3FD58120C}, // 14 Neon Leaves
    {0x8BEF43F8E500FA35}, // 15 Zombies
    {0x86554FD15B8AC197}, // 16 Angry Veggies
    {0xA295ECADACF2B414}, // 17 Chrome Skulls
    {0x900C17B14C1C667E}, // 18 Patriot Skulls
    {0x4F429A44A60CA74D}, // 19 Praying Hands
    {0x8E5B5E976CAA1941}, // 20 Bone Skulls
    {0x2227D16619FAB8BC}, // 21 Flames
    {0x7B6C4323C5066A4B}, // 22 Molten Camo
    {0xAB6C9A5139E57595}, // 23 Burning Skulls
    {0x1CE3D9F34ADF0203}, // 24 Caution Tape
    {0x1F0B0008EFE17081}, // 25 Blue Barbed Wire
    {0x9DF932F62BC38430}, // 26 Black Barbed Wire
    {0x0809EA90BF408E12}, // 27 Warped Checkers
    {0xAB258E3ECF87C946}, // 28 Orange Shards
    {0x550B8A5EC844D9AA}, // 29 Green Slash
    {0x21459C9EC56D3F72}, // 30 Patriot Splash
    {0x74F67377F535F471}, // 31 Bold Stars
    {0x0F9EC59F47946486}, // 32 Midnight Stars
    {0x4C45BC86F49C81B0}, // 33 Vice Camo
    {0x85839226910CEDBC}, // 34 Neon Camo
    {0x272B6E1C84B78E9D}, // 35 Pink Digital Camo
    {0x993DB100C7A50F09}, // 36 Red Camo
    {0x005C4026B5ECAA5E}, // 37 Field Camo
    {0x264C56A0F1104E29}, // 38 Tiger Stripe Camo
    {0xA7124F16554EE425}, // 39 Snow Digital Camo
    {0x1E0B443C284FB55A}, // 40 Rose Camo
    {0x179F166DE60B60F0}, // 41 Cheetah
    {0x3F5259255CF368BE}, // 42 Leopard
    {0x9CE33130B944119B}, // 43 Snow Leopard
    {0x03E608DF5E26C57F}, // 44 Zebra
    {0x3FC2691FD9D1FD9F}, // 45 Holo Zebra
    {0x68AE38630ED70CAD}, // 46 Holo Tiger
    {0x4898DAA45F417A33}, // 47 Cowhide
    {0x008CF4C64C91C743}, // 48 Red Plaid
    {0x99DC8E9F6FA1CF69}, // 49 Buffalo Check
    {0x71BC8418C9868FB8}, // 50 Pink Argyle
    {0x94CBD2FC0AB24160}, // 51 Dollar Signs
    {0x8BB50D0BE23E6D9B}, // 52 Gold Monogram
    {0xACB6D77E5EEF0F2C}, // 53 White Monogram
    {0x8FA7F54B84C89E12}, // 54 Black Baroque
    {0x72CF2D3A8E975034}, // 55 Royal Baroque
    {0xA32F0F555530E6B2}, // 56 Golden Tigers
    {0x911AE23E8ADBE3F1}, // 57 Liquid Waves
    {0xA59439A05DA9CEB0}, // 58 Pixel Rain
    {0xAD81B480D1A2347D}, // 59 Purple Swirl
    {0x6E7F177CB5028662}, // 60 Bubblegum Marble
    {0x736406555F198F84}, // 61 Retro Arches
    {0x4623280377D352AA}, // 62 Paper Shapes
    {0x8A1DF8D72B2EE08B}, // 63 Firework Dots
    {0x62494E1F16260961}, // 64 Soft Paint
    {0x3F76B6373F0C572F}, // 65 Cartoon Eyes
    {0x264C5F8B804A7974}, // 66 Gold Flower
    {0x327283853FCB9403}, // 67 Chrome Chaos
    {0xFA554FB6A42680C8}, // 68 Alien Space
    {0x3EB94D1D228C6E8D}, // 69 UFO Files
    {0xD0767FEF659F6B04}, // 70 Pineapples
    {0xB41F557AED523285}, // 71 Bowling Night
    {0xC13D521DECBD5912}, // 72 Fried Chicken
    {0xB8EEFE95383C3975}, // 73 Patriot Beer
    {0xD60001AA5BB352A5}, // 74 Beer Label
    {0x9829505A55A554EF}, // 75 Flamingos
    {0xF550142A8F29CF93}, // 76 Dolphin Club
    {0xF55C17B0332F0826}, // 77 Street Stickers
    {0xBA250395280AB53E}, // 78 Skull Pile
    {0xCF7036AB773DF424}, // 79 Pixel Skulls
    {0xFFD332F65AFF0383}, // 80 Zombie Face
    {0xE7E463D9A8D058DE}, // 81 Pink Danger
    {0xCF55577918AACEB1}, // 82 Trigger Words
    {0xC1E42A30E3F5B271}, // 83 Rifles
    {0x61EE3C455E44D184}, // 84 Bullet Rain
    {0x5B9459D52992D84E}, // 85 Cowhide
    {0x7ED163F53F362F6D}, // 86 Black Cow
    {0x01913701F947357F}, // 87 Wild Stripes
    {0x9E123E431E9EA573}, // 88 Pink Tiger
    {0xA133EC979D6EB450}, // 89 Night Leaves
    {0xF6D4BA2D998CAD3E}, // 90 Midnight Palms
    {0xFF49351C8FB88A7A}, // 91 Deer Diamonds
    {0xF8038DCD66F0CF30}, // 92 Tree Bark
    {0x071537EEB44ED115}, // 93 Black Bark
    {0x122FFA9837E6E377}, // 94 Cracked Ice
    {0xA79CA004E77E6E25}, // 95 Slime Digital
    {0x5CB894981B2690C2}, // 96 Blue Digital
    {0xEDD62C1C8F15BAE5}, // 97 Night Digital
    {0x54FC65AEF9C7EADF}, // 98 Pink Gun Camo
    {0x3B8BC61482B7F8B7}, // 99 Painted Bark
    {0x1787FEBFDC252D4A}, // 100 Big Stars
    {0xC54201B2FB0D22F2}, // 101 White Stars
    {0xCD53FDC29959D7E1}, // 102 Worn Flag
    {0xFD18899B0B5601D4}, // 103 Island Flags
    {0xDC2B56F960A12867}, // 104 Yellow Shards
    {0x4CD48F67C7309AE0}, // 105 Ice Shards
    {0xE41B47A2EA43DE0E}, // 106 Blue Shards
    {0x3B2F97A077D29618}, // 107 Toxic Splatter
    {0xE71134D1EB46C28A}, // 108 Vaporwave
    {0x483BC321243EEA27}, // 109 Gold Circuit
    {0xB6F47B5621F1A26E}, // 110 Copper Circuit
    {0x9C4AD3E52A2AF131}, // 111 Retro Tiles
    {0x34BC97C0518CD9D3}, // 112 Static
    {0x8C7AB9CF63339412}, // 113 Tire Tracks
    {0x5B166DB3D8DFE88D}, // 114 Strawberry Waves
    {0x284AC48EBC2D1094}, // 115 Cream Plaid
    {0x69464CB7767A373D}, // 116 Dark Plaid
};

inline void need(bool ok, const char* what) { if (!ok) throw std::runtime_error(what); }
template <class T> T at(const Bytes& b, size_t i) { need(i + sizeof(T) <= b.size(), "a texture list is cut short"); T v; std::memcpy(&v, &b[i], sizeof v); return v; }

// zlib data (RFC 1950 and 1951) of a known size.
class Inflate {
public:
    Inflate(const Bytes& in, size_t size) : in_(in), size_(size) {
        need(in.size() > 6 && (in[0] & 15) == 8 && (in[0] * 256 + in[1]) % 31 == 0 && !(in[1] & 32), "not packed the way we know");
        pos_ = 2;
        out_.reserve(size);
        for (bool last = false; !last;) {
            last = bits(1);
            switch (bits(2)) {
            case 0: stored(); break;
            case 1: fixed(); break;
            case 2: dynamic(); break;
            default: need(false, "damaged data");
            }
        }
        need(out_.size() == size_, "the unpacked size is wrong");
    }
    Bytes take() { return std::move(out_); }
private:
    struct Codes { uint16_t count[16]{}, symbol[288]{}; };
    int bits(int n) {
        while (have_ < n) { need(pos_ < in_.size(), "the data ends too soon"); hold_ |= uint32_t{in_[pos_++]} << have_; have_ += 8; }
        const int v = static_cast<int>(hold_ & ((1u << n) - 1));
        hold_ >>= n; have_ -= n;
        return v;
    }
    static Codes build(const uint8_t* lengths, int n) {
        Codes c;
        for (int i = 0; i < n; ++i) ++c.count[lengths[i]];
        c.count[0] = 0;
        uint16_t from[16]{};
        for (int l = 1; l < 15; ++l) from[l + 1] = static_cast<uint16_t>(from[l] + c.count[l]);
        for (int i = 0; i < n; ++i) if (lengths[i]) c.symbol[from[lengths[i]]++] = static_cast<uint16_t>(i);
        return c;
    }
    int symbol(const Codes& c) {
        int code = 0, first = 0, index = 0;
        for (int l = 1; l < 16; ++l) {
            code |= bits(1);
            const int n = c.count[l];
            if (code - first < n) return c.symbol[index + code - first];
            index += n; first = (first + n) << 1; code <<= 1;
        }
        need(false, "damaged data");
        return 0;
    }
    void stored() {
        hold_ = 0; have_ = 0;
        need(pos_ + 4 <= in_.size(), "the data ends too soon");
        const size_t n = in_[pos_] | in_[pos_ + 1] << 8, m = in_[pos_ + 2] | in_[pos_ + 3] << 8;
        pos_ += 4;
        need(n == (~m & 0xFFFF) && pos_ + n <= in_.size() && out_.size() + n <= size_, "damaged data");
        out_.insert(out_.end(), in_.begin() + pos_, in_.begin() + pos_ + n);
        pos_ += n;
    }
    void fixed() {
        uint8_t l[288 + 30];
        for (int i = 0; i < 288; ++i) l[i] = static_cast<uint8_t>(i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8);
        std::fill(l + 288, l + 318, uint8_t{5});
        run(build(l, 288), build(l + 288, 30));
    }
    void dynamic() {
        static const uint8_t order[] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
        const int nl = bits(5) + 257, nd = bits(5) + 1, nc = bits(4) + 4;
        need(nl <= 286 && nd <= 30, "damaged data");
        uint8_t l[320]{};
        for (int i = 0; i < nc; ++i) l[order[i]] = static_cast<uint8_t>(bits(3));
        const Codes c = build(l, 19);
        std::fill(l, l + 320, uint8_t{0});
        for (int i = 0; i < nl + nd;) {
            const int s = symbol(c);
            if (s < 16) { l[i++] = static_cast<uint8_t>(s); continue; }
            need(s != 16 || i > 0, "damaged data");
            const uint8_t v = s == 16 ? l[i - 1] : uint8_t{0};
            int n = s == 16 ? 3 + bits(2) : s == 17 ? 3 + bits(3) : 11 + bits(7);
            need(i + n <= nl + nd, "damaged data");
            while (n--) l[i++] = v;
        }
        run(build(l, nl), build(l + nl, nd));
    }
    void run(const Codes& lengths, const Codes& distances) {
        static const uint16_t lb[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
        static const uint8_t le[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
        static const uint16_t db[] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
        for (int s; (s = symbol(lengths)) != 256;) {
            if (s < 256) { need(out_.size() < size_, "damaged data"); out_.push_back(static_cast<uint8_t>(s)); continue; }
            need(s < 286, "damaged data");
            const size_t n = size_t{lb[s - 257]} + bits(le[s - 257]);
            const int d = symbol(distances);
            need(d < 30, "damaged data");
            const size_t back = size_t{db[d]} + bits(d < 4 ? 0 : d / 2 - 1);
            need(back <= out_.size() && out_.size() + n <= size_, "damaged data");
            for (size_t i = 0; i < n; ++i) out_.push_back(out_[out_.size() - back]);
        }
    }
    const Bytes& in_;
    size_t size_, pos_ = 0;
    uint32_t hold_ = 0;
    int have_ = 0;
    Bytes out_;
};

constexpr size_t kSize = 176128; // a picture of 512 x 512 with its 8 sizes, BC1, in 4 KiB tiles

inline Bytes part_of(std::ifstream& in, uint64_t from, size_t size) {
    Bytes b(size);
    in.clear();
    in.seekg(static_cast<std::streamoff>(from));
    in.read(reinterpret_cast<char*>(b.data()), static_cast<std::streamsize>(size));
    need(in.gcount() == static_cast<std::streamsize>(size), "a texture file is cut short");
    return b;
}

// How the game orders the blocks inside a square of memory: for each bit of the place, which bit of x (+) or y (-).
inline std::vector<int> order(size_t block, int tile) {
    std::vector<int> o = block == 8 ? (tile == 16 ? std::vector<int>{1, -1, 2, 3, -2, -3, 4, -4, 5, -5, 6, -6, 7} : std::vector<int>{1, -1, -2, 2, 3, -3, 4, -4, 5})
        : (tile == 16 ? std::vector<int>{1, -1, 2, -2, -3, 3, -4, 4, -5, 5, -6, 6} : std::vector<int>{-1, -2, 1, 2, -3, 3, -4, 4});
    return o;
}
inline std::array<int, 2> spot(size_t n, const std::vector<int>& o) { // the n-th block of a square: where it goes
    std::array<int, 2> at{};
    for (size_t i = 0; i < o.size(); ++i) if (n >> i & 1) { if (o[i] > 0) at[0] |= 1 << (o[i] - 1); else at[1] |= 1 << (-o[i] - 1); }
    return at;
}

// Where block `i` of a picture is: level (0: 512 across, 1: 256 ...) and place in it, in blocks.
struct Place { int level, x, y; };
inline Place place_of(size_t i) {
    static const std::vector<int> o = order(8, 12);
    const auto s = spot(i % 512, o);
    const size_t page = i / 512;
    if (page == 0) { // the smallest ones share the first page
        if (s[0] >= 16) return {3, s[0] - 16, s[1]};
        if (s[0] >= 8 && s[1] >= 8) return {4, s[0] - 8, s[1] - 8};
        if (s[0] < 4 && s[1] >= 12) return {5, s[0], s[1] - 12};
        return {9, 0, 0};
    }
    const int level = page < 3 ? 2 : page < 11 ? 1 : 0, first = page < 3 ? 1 : page < 11 ? 3 : 11, across = 4 >> level, n = static_cast<int>(page) - first;
    return {level, n % across * 32 + s[0], n / across * 16 + s[1]};
}
} // namespace paint
