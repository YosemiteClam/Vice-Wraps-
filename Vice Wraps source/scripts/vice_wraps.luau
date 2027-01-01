-- Vice Wraps 2.0: 107 designs and 21 metals for your guns, free. In a gun store: a counter with a menu for the wrap, the
-- metal and the small parts (vice_wraps_store.luau). That is the only menu.
-- A gun with one of our designs gets one of the game's wraps, each place another one (only on the player's own gun: what you
-- own stays as it is), and the plugin (vice_wraps.asi) paints the design over that wrap's picture on the graphics card.
local call = vise.native.call
local WRAP_SPOT = 0x06FF21B4
-- In the order of the plugin's kBases. All sit on a gun the same way.
local WRAPS = {
    0x1578B627, -- Duck Hunter Camo
    0xFB6570E7, -- Mono Tiger Stripe Camo
    0xFEB456F6, -- Jungle Camo
    0x21168E37, -- Summer Woodland Camo
    0x043DEDD7, -- Pink Topo Map
    0x06270B67, -- Vintage Floral
    0xC96B59B5, -- Digital Desert Camo
    0x89E405E7, -- Two-Tone Urban Camo
    0xBDF84EB6, -- Sharp Lines
    0xC500917D, -- Elite Force
    0x5A8C52F0, -- Pink Classic Camo
    0xFB999718, -- Blue Hexagon Camo
}
local function log(text: string) vise.log("[vicewraps] " .. text) end

local GUNS = {
    { 0xD20C3144, "AdB FRA" },
    { 0xD1882243, "AdB M350" },
    { 0x78F78BAD, "AdB PD-90" },
    { 0x9C7767FE, "Arras Bullhead" },
    { 0xCECD88AB, "Arras Flasher" },
    { 0x5EA6E528, "BZI Vatra" },
    { 0x3B209582, "Deever Tech DSG" },
    { 0x7115D13A, "Deever Tech GLR40" },
    { 0x63701876, "Duke 1922" },
    { 0x298D4E30, "Duke 556" },
    { 0x63900E61, "Duke Mustang .357" },
    { 0xF6F083A9, "Fairview FF-50" },
    { 0x2F824957, "Fairview FF-SR" },
    { 0x29EB8AE0, "Fairview Kalinga .50" },
    { 0x73C0E6BD, "Fortune & Son Gorse 425" },
    { 0x13A8DC79, "Fortune & Son Laird 350" },
    { 0xF238661C, "Fortune & Son Moreland 850" },
    { 0x2E40179C, "Girardi AZ1200" },
    { 0xB46F4EFE, "Girardi ES18" },
    { 0x362C337E, "Girardi ES9" },
    { 0xA4C51AAE, "Girardi Super400" },
    { 0x218CBD7D, "Girardi Verro" },
    { 0x8A47693C, "Goodwin Comshot 12" },
    { 0xF2FB85F4, "Goodwin LMG 6" },
    { 0x1FEF3CBD, "Hauners H-AT" },
    { 0x5DDF8E20, "Hauners H-AT" },
    { 0xB0942FB7, "Hawk & Little .38" },
    { 0xE685E32F, "Hawk & Little Mediator" },
    { 0x796A1F2A, "Hawk & Little Morgan" },
    { 0x9A605B86, "Hillinger Boomer" },
    { 0x1CDD313E, "Hillinger Heathen" },
    { 0xACBF3E81, "Hillinger M306" },
    { 0xCF339C0D, "Hillinger M306 TMR" },
    { 0x5875B5DC, "Klose K17" },
    { 0x58A6DAA2, "Klose K17 MCD" },
    { 0x01B42DD9, "Kozlov Hind" },
    { 0x62315124, "Kozlov KVGA-12" },
    { 0x5DD5E66D, "Kozlov KZ-59" },
    { 0x6EE185AC, "Mason & Keen Longshot" },
    { 0xDD26FA33, "Mason & Keen Shortstraw" },
    { 0x9FCAD864, "Schlamm DRX" },
    { 0x42A2194A, "Schlamm DW-9" },
    { 0xA96D4140, "Scorpio Akulus" },
    { 0xA0F6D6A7, "Scorpio Nipper .38" },
    { 0x3A7F4DE1, "Shrewsbury Drifter" },
    { 0xF6A49C8C, "Shrewsbury Hobo" },
    { 0x3DB03763, "Shrewsbury SM-69" },
    { 0xC4E9D4ED, "Shrewsbury SMS-01" },
    { 0xB371B958, "Vom Feuer VF-G1" },
    { 0x9B877501, "Vom Feuer VF5" },
    { 0xEDDA1BF8, "Vom Feuer VF5C" },
    { 0x241C85A2, "Wortham W-10" },
    { 0x77080F3E, "Wortham W-14" },
    { 0x5694B416, "Wortham W-22" },
    { 0x40C2BFB8, "Wortham WCR1" },
    { 0x817F229B, "Zhang Wu Type 9" },
} :: { any }
-- The plugin's numbers.
local DESIGNS = {
    { 3, "Hibiscus" },
    { 2, "Palm Shadows" },
    { 4, "Pool Flamingo" },
    { 6, "Lionfish" },
    { 7, "Octopus" },
    { 8, "Leopard Flowers" },
    { 9, "Football Helmets" },
    { 11, "Postage Stamps" },
    { 12, "Roosters" },
    { 13, "Aliens" },
    { 14, "Neon Leaves" },
    { 16, "Angry Veggies" },
    { 17, "Chrome Skulls" },
    { 18, "Patriot Skulls" },
    { 19, "Praying Hands" },
    { 21, "Flames" },
    { 22, "Molten Camo" },
    { 23, "Burning Skulls" },
    { 26, "Black Barbed Wire" },
    { 27, "Warped Checkers" },
    { 28, "Orange Shards" },
    { 29, "Green Slash" },
    { 30, "Patriot Splash" },
    { 31, "Bold Stars" },
    { 32, "Midnight Stars" },
    { 35, "Pink Digital Camo" },
    { 39, "Snow Digital Camo" },
    { 40, "Rose Camo" },
    { 41, "Cheetah" },
    { 48, "Red Plaid" },
    { 49, "Buffalo Check" },
    { 50, "Pink Argyle" },
    { 51, "Dollar Signs" },
    { 52, "Gold Monogram" },
    { 53, "White Monogram" },
    { 55, "Royal Baroque" },
    { 56, "Golden Tigers" },
    { 57, "Liquid Waves" },
    { 58, "Pixel Rain" },
    { 59, "Purple Swirl" },
    { 60, "Bubblegum Marble" },
    { 61, "Retro Arches" },
    { 62, "Paper Shapes" },
    { 64, "Soft Paint" },
    { 65, "Cartoon Eyes" },
    { 67, "Chrome Chaos" },
    { 68, "Alien Space" },
    { 69, "UFO Files" },
    { 70, "Pineapples" },
    { 71, "Bowling Night" },
    { 72, "Fried Chicken" },
    { 73, "Patriot Beer" },
    { 74, "Beer Label" },
    { 75, "Flamingos" },
    { 76, "Dolphin Club" },
    { 77, "Street Stickers" },
    { 78, "Skull Pile" },
    { 79, "Pixel Skulls" },
    { 80, "Zombie Face" },
    { 81, "Pink Danger" },
    { 82, "Trigger Words" },
    { 83, "Rifles" },
    { 84, "Bullet Rain" },
    { 85, "Cowhide" },
    { 86, "Black Cow" },
    { 87, "Wild Stripes" },
    { 88, "Pink Tiger" },
    { 89, "Night Leaves" },
    { 90, "Midnight Palms" },
    { 91, "Deer Diamonds" },
    { 92, "Tree Bark" },
    { 93, "Black Bark" },
    { 94, "Cracked Ice" },
    { 95, "Slime Digital" },
    { 96, "Blue Digital" },
    { 97, "Night Digital" },
    { 98, "Pink Gun Camo" },
    { 99, "Painted Bark" },
    { 100, "Big Stars" },
    { 101, "White Stars" },
    { 102, "Worn Flag" },
    { 103, "Island Flags" },
    { 104, "Yellow Shards" },
    { 105, "Ice Shards" },
    { 106, "Blue Shards" },
    { 107, "Toxic Splatter" },
    { 108, "Vaporwave" },
    { 109, "Gold Circuit" },
    { 110, "Copper Circuit" },
    { 111, "Retro Tiles" },
    { 112, "Static" },
    { 113, "Tire Tracks" },
    { 114, "Strawberry Waves" },
    { 115, "Cream Plaid" },
    { 116, "Dark Plaid" },
    { 201, "Blackout" },
    { 202, "Snow White" },
    { 203, "Vice Pink" },
    { 204, "Miami Teal" },
    { 205, "Blood Red" },
    { 206, "Royal Purple" },
    { 207, "Miami Sunset" },
    { 208, "Cotton Candy" },
    { 209, "Ocean Fade" },
    { 210, "Toxic Fade" },
    { 211, "Fire Fade" },
    { 212, "Carbon Fiber" },
} :: { any }
-- The game's own finishes: name, look, and the four parts for a gun's metal, one for each area.
local FINISHES = {
    { "Chrome", "774DF077", 0x3BF3996A, 0x70E1805F, 0xC7FCDB08, 0xE2575A4A },
    { "Gold", "5B4BC0F0", 0x10ADA8F2, 0xC2198643, 0x7CB117E3, 0xAFBD4838 },
    { "Gold, satin", "FC7752B4", 0x7C6404F5, 0x6FCF1FF4, 0xD4945BB4, 0xB24B8469 },
    { "Gold, matte", "2A546C14", 0xEFFF2DA7, 0x6631F6D1, 0x585ACC94, 0x7CC2C1EA },
    { "Silver", "4E8AFF19", 0x40A4E837, 0xBF23B9B4, 0x49BEC8F8, 0x1B24390F },
    { "Silver, satin", "89C6ECD0", 0xC34516C1, 0xFD8488B3, 0x3807CE70, 0xD33ED061 },
    { "Silver, matte", "C29F2261", 0xD98FCBF5, 0x49063F0B, 0xAE2D52D1, 0x95017FA4 },
    { "Copper", "180694AC", 0xBF4E3220, 0xB214FE9B, 0xAFB2EB66, 0x133682B2 },
    { "Copper, satin", "09F793F6", 0x552D737F, 0xF366BC7F, 0x3493F11D, 0xC644F1AF },
    { "Copper, matte", "5A130DFD", 0x48178758, 0xE507793A, 0xA2732165, 0xA6E55239 },
    { "Brass", "E82EDCC8", 0xFD2C3B09, 0x44105E91, 0x85B10B87, 0x46CF7142 },
    { "Brass, satin", "31D753ED", 0x3DEDE7BB, 0xCEFB948E, 0x3E49CFBC, 0xFCF28B9A },
    { "Brass, matte", "FB6DCE76", 0x226D712E, 0xBE22CA57, 0x281FF781, 0xBEC77083 },
    { "Bronze", "DA930DEA", 0xE6D657AC, 0xB776EC38, 0x98BAE716, 0x1396D48F },
    { "Bronze, satin", "2578FB32", 0xBC37A94E, 0xAC82CF51, 0x79529696, 0x57A252F1 },
    { "Bronze, matte", "84AF3B15", 0xE5BFE173, 0xED4D8CF4, 0x8409E54C, 0xEB5D78A3 },
    { "Titanium Gold", "CEDFA7E7", 0x44AF4105, 0xE94E89F3, 0x33C9BA59, 0x17423C6E },
    { "Nickel", "F8CA7BD2", 0x5FDA3A1E, 0x7FBBE37A, 0x1DA44BB7, 0x0B6ADB93 },
    { "Blued Steel", "84850E83", 0xC2FF5DBE, 0x8C4CF38C, 0x984D65C9, 0x63C4E572 },
    { "Black Oxide", "294822EA", 0x33DE63F4, 0xDD8E932C, 0x6516E87D, 0xED0BA25D },
    { "Iridescent", "C8807298", 0xFEFD10A4, 0xCED8549C, 0xB60E6AB5, 0xD217D669 },
} :: { any }
-- A gun's small parts (grip, handguard, stock) have two places for plastic and one for wood. These three parts cover them; while they are
-- put on, the plugin gives them the look of a finish or of one of WRAPS.
local COVER = { 0x5746BC56, 0x8C4B46B0, 0x1442643F }
local METAL_COVER = { 0xACE0FF4C, 0x90B6C3D3, 0x947700F3, 0x36F917B6 } -- the same for a design on the metal
local BODY = 0x05F32784 -- a wrap of the game that gets a finish's look: for a finish where the wrap goes
local WRAP_LOOKS = { "C79C4B72", "71AAF183", "306B049A", "FED9C8E0", "236FBAE6", "FE9DC346", "A8F5D271", "3FAC34A3", "3733E1FB", "98EBB47A", "D36ED127", "5545C351" }
local DESIGN = 1000 -- in `shine` and `coat`: a design's place in DESIGNS plus this, below it a finish
local SMALL = {
    0x5746BC56, 0xCE4986D4, 0x053CADCC, 0x1F587E2C, 0x8C4B46B0, 0xF462BB1C, 0x91AEAF8F, 0x2009227D,
    0x038BA372, 0x1243602D, 0x25F81E5A, 0x3704AA9C, 0x9DF5CB21, 0xEFD5A29A, 0x08EBCE6B, 0x09C25673,
    0x54C2FBEF, 0x8FEA2F0A, 0xE9140DCF, 0xF5C207DF, 0x1C187B1F, 0x2E06F850, 0x5076DD80, 0x58DE841E,
    0x72E2F4F8, 0xAECE1944, 0x4A40B0DB, 0x582C82C2, 0xAC43E7BD, 0xE26E8098, 0xE8DE8E51, 0xED8A9E04,
    0x1442643F, 0x16CF6A32, 0x209A5D8F, 0x2B816636, 0x697B255F, 0xD2B0E851,
}
-- All parts of the game that sit in the four areas of the metal.
local METAL = {
    0x01356070, 0x06AFA14C, 0x08D62CF9, 0x0B6ADB93, 0x0F9B744A, 0x10ADA8F2, 0x133682B2, 0x139072F1,
    0x1396D48F, 0x15D5F880, 0x17423C6E, 0x1AB3948C, 0x1B24390F, 0x1DA44BB7, 0x1EAD5147, 0x1FD695B8,
    0x226D712E, 0x281FF781, 0x29D632D1, 0x2BA5231E, 0x2C651AEE, 0x2C7DC1DE, 0x30FEF5EA, 0x33C9BA59,
    0x33DE63F4, 0x3493F11D, 0x34AAF174, 0x36F917B6, 0x371B4349, 0x3807CE70, 0x392F864F, 0x3BF3996A,
    0x3DEDE7BB, 0x3E49CFBC, 0x40A4E837, 0x44105E91, 0x44AF4105, 0x4584C959, 0x46CF7142, 0x47146D4D,
    0x4727DA23, 0x48178758, 0x49063F0B, 0x49BEC8F8, 0x4B99AB23, 0x4D8B4D5F, 0x4FE8E2DF, 0x552D737F,
    0x57A252F1, 0x584E0FD8, 0x585ACC94, 0x588C7CEC, 0x5FDA3A1E, 0x6056294B, 0x6180AF67, 0x61C75A73,
    0x63C4E572, 0x6516E87D, 0x6615AB67, 0x6631F6D1, 0x6E673E46, 0x6FCF1FF4, 0x703E9A18, 0x70E1805F,
    0x70E3C103, 0x76D18936, 0x79529696, 0x7B27D577, 0x7C6404F5, 0x7CB117E3, 0x7CC2C1EA, 0x7FBBE37A,
    0x813FCE5E, 0x81AE6298, 0x8313A282, 0x8409E54C, 0x84711CD1, 0x85B10B87, 0x86868BAC, 0x89307188,
    0x895B85D8, 0x8C4CF38C, 0x90B6C3D3, 0x93A05188, 0x947700F3, 0x95017FA4, 0x984D65C9, 0x988B4759,
    0x98BAE716, 0x998F082F, 0x9A330967, 0x9F1FF450, 0xA2732165, 0xA540EA36, 0xA6E55239, 0xA854CDBB,
    0xA8638605, 0xAC82CF51, 0xACBD5FB5, 0xACE0FF4C, 0xACF3A5B9, 0xAE2D52D1, 0xAFB2EB66, 0xAFBD4838,
    0xB13BF2D4, 0xB214FE9B, 0xB24B8469, 0xB341FCD4, 0xB40028F7, 0xB60E6AB5, 0xB65FC1D0, 0xB776EC38,
    0xBC37A94E, 0xBCF20DD2, 0xBE22CA57, 0xBEC77083, 0xBF23B9B4, 0xBF40454B, 0xBF4E3220, 0xC2198643,
    0xC2FF5DBE, 0xC34516C1, 0xC36A2504, 0xC644F1AF, 0xC7FCDB08, 0xC8C86691, 0xCAB4EA7A, 0xCB17A2D9,
    0xCED8549C, 0xCEFB948E, 0xCFEED58E, 0xD217D669, 0xD31F8092, 0xD33ED061, 0xD4945BB4, 0xD79DA045,
    0xD86DC4C9, 0xD98FCBF5, 0xDD8E932C, 0xE1861820, 0xE2575A4A, 0xE4188249, 0xE507793A, 0xE5519674,
    0xE5BFE173, 0xE6D657AC, 0xE93C6666, 0xE94E89F3, 0xE9898126, 0xEB5D78A3, 0xED0BA25D, 0xED4D8CF4,
    0xEDA7DF36, 0xEE6EB8DF, 0xEFFF2DA7, 0xF366BC7F, 0xF4F4BEFD, 0xF5DB3787, 0xF8502B6F, 0xFCF28B9A,
    0xFD2C3B09, 0xFD8488B3, 0xFEAE492D, 0xFEFD10A4,
}
local gun_name, order = {} :: { [number]: string }, {} :: { any }
for _, row in GUNS do
    local new = true
    for _, had in order do new = new and had[2] ~= row[2] end
    if new then table.insert(order, row) end
    gun_name[row[1]] = row[2]
end

-- The player's own guns that got a design in the menu, each by the game's number for that very gun: another one of the same
-- kind, bought or picked up, stays as it is. Kept one per line: number|character|the plugin's number of the design|name.
-- Seen in the game: these take a wrap but never show it.
local BARE = { ["Fortune & Son Laird 350"] = true }
local mine = {} :: { [string]: any }
local place = {} :: { [number]: number } -- of a design in the list, by the plugin's number
for i, row in DESIGNS do place[row[1]] = i end
for key, who, design, name in string.gmatch(tostring(vise.storage.get("mine") or ""), "(%x+)|(%w+)|(%d+)|([^\n]+)") do
    local n = place[tonumber(design) or 0]
    if n then mine[key] = { n = n, who = who, name = name } end
end
-- A gun that is dropped and picked up again is a new one to the game, and by then the wrap we had put on it is its own.
-- Those are not the player's: number of the gun = that wrap. Kept as number:wrap.
local ours = {} :: { [string]: number }
for gun, wrap in string.gmatch(tostring(vise.storage.get("ours") or ""), "(%x+):(%x+)") do ours[gun] = tonumber(wrap, 16) end
local function not_theirs(gun: string, wrap: number)
    ours[gun] = wrap
    local out = {}
    for k, w in ours do table.insert(out, string.format("%s:%08X", k, w)) end
    table.sort(out)
    vise.storage.set("ours", table.concat(out, ","))
end
-- Finishes by the gun's number, for the metal (`shine`), the small parts (`coat`) and the body (`body`, instead of a wrap): the place in FINISHES. One per line: number|character|finish|name.
local function finishes_in(where: string): { [string]: any }
    local all = {}
    for key, who, f, name in string.gmatch(tostring(vise.storage.get(where) or ""), "(%x+)|(%w+)|(%d+)|([^\n]+)") do
        local n = tonumber(f) or 0
        if FINISHES[n] or (where ~= "body" and DESIGNS[n - DESIGN]) then all[key] = { f = n, who = who, name = name } end
    end
    return all
end
local function write_finishes(where: string, all: { [string]: any })
    local lines = {}
    for key, g in all do table.insert(lines, key .. "|" .. g.who .. "|" .. g.f .. "|" .. g.name) end
    table.sort(lines)
    vise.storage.set(where, table.concat(lines, "\n"))
end
local shine, coat, body = finishes_in("shine"), finishes_in("coat_kept"), finishes_in("body")
local function keep()
    write_finishes("shine", shine)
    write_finishes("coat_kept", coat)
    write_finishes("body", body)
    local lines = {}
    for key, g in mine do table.insert(lines, key .. "|" .. g.who .. "|" .. DESIGNS[g.n][1] .. "|" .. g.name) end
    table.sort(lines)
    vise.storage.set("mine", table.concat(lines, "\n"))
end

-- What each of WRAPS is for, and when it was last in the hand: a gun's number, with "+" for its small parts and "*" for its
-- metal. The one longest away gives its wrap to the next. Guns put away only take one that no gun on the player needs.
local users, used, clock = {} :: { [number]: string }, {} :: { [number]: number }, 0
local held, in_use = "", {} :: { [string]: boolean } -- the gun in the hand, and all guns on the player
local real = {} :: { [number]: boolean } -- the player has this one on a gun as it is: not ours to paint
local function gun_of(user: string): string
    local last = string.sub(user, -1)
    return if last == "+" or last == "*" then string.sub(user, 1, -2) else user
end
local function wrap_for(user: string): number?
    local best, gun = 0, gun_of(user)
    for i in WRAPS do
        if users[i] == user and not real[i] then best = i end
    end
    if best == 0 then
        for round = 1, if gun == held then 2 else 1 do
            for i in WRAPS do
                local other = if users[i] then gun_of(users[i]) else ""
                if not real[i] and (other == "" or not in_use[other] or (round == 2 and other ~= gun))
                    and (best == 0 or (used[i] or 0) < (used[best] or 0)) then best = i end
            end
            if best > 0 then break end
        end
        if best == 0 then
            if gun ~= held then return nil end
            best = 1
        end
        for i in WRAPS do
            if users[i] == user then users[i] = nil end
        end
        users[best] = user
    end
    clock += 1
    used[best] = clock
    return best
end
local function give_back(user: string)
    for i in WRAPS do
        if users[i] == user then users[i] = nil end
    end
end
local function place_of(wrap: number): number?
    for i, w in WRAPS do
        if w == wrap then return i end
    end
    return nil
end
local function tell() -- to the plugin; 0: the game's own picture
    local out = {}
    for i in WRAPS do
        local n = nil :: number?
        local gun = users[i]
        if gun and not real[i] then
            local last = string.sub(gun, -1)
            if last == "+" or last == "*" then
                local c = (if last == "+" then coat else shine)[gun_of(gun)]
                if c and c.f > DESIGN then n = c.f - DESIGN end
            elseif mine[gun] then
                n = mine[gun].n
            end
        end
        out[i] = tostring(if n then DESIGNS[n][1] else 0)
    end
    local all = table.concat(out, ",")
    if vise.storage.get("paint") ~= all then vise.storage.set("paint", all) end
end
local function tell_nothing()
    users = {}
    tell()
end
local function there(object: any): boolean
    return vise.native.handle_valid(object) and call("ENTITY::DOES_ENTITY_EXIST", "h->b", object)
end
local function has(object: string, piece: number): boolean
    return call("WEAPON::_IS_WEAPON_MOD_ON_WEAPON_OBJECT", "h,u32->b", object, piece)
end
local function put_on(object: string, piece: number): boolean
    -- As the game reads it: how many at 8, how far apart at 16, the first at 40
    local list = buffer.create(64)
    buffer.writeu32(list, 8, 1)
    buffer.writeu32(list, 16, 8)
    buffer.writeu32(list, 40, piece)
    return call("WEAPON::_ADD_WEAPON_OBJECT_COMPONENTS", "h,buf->b", object, list)
end
local function take_off(object: string, piece: number): boolean
    return call("WEAPON::_REMOVE_WEAPON_OBJECT_COMPONENT", "h,u32->b", object, piece)
end

-- Pieces of an item: number at 0x10, spot at 0x24, in use at 0x28, how many it has at 0x38.
-- The finish of a gun the player carries, for its metal, its small parts and its body. `bare`: the player's own, from the game's
-- list of what this gun has; what it wears is no proof, parts of ours can come back on it. `on`: ours on it now, 0 is none.
type Layer = { kind: string, all: { number }, bare: { number }, on: number, tries: number, took: boolean }
type Worn = { object: string, gun: string, metal: Layer, small: Layer, body: Layer, tries: number }
-- A dropped gun comes back with another number, and what it wore is its own then. `wore`: what of ours each gun has on, and its
-- own parts. `swaps`: for a gun that came back, the parts that are ours after all, and its own ones we had taken off.
type Wore = { at: number, parts: { [string]: { number } }, bare: { [string]: { number } } }
local wore = {} :: { [string]: Wore }
local swaps = {} :: { [string]: { ours: { number }, bare: { number } } }
for gun, a, b in string.gmatch(tostring(vise.storage.get("swaps") or ""), "(%x+):([%x,]*):([%x,]*)") do
    local s = { ours = {}, bare = {} }
    for p in string.gmatch(a, "%x+") do table.insert(s.ours, tonumber(p, 16) :: number) end
    for p in string.gmatch(b, "%x+") do table.insert(s.bare, tonumber(p, 16) :: number) end
    swaps[gun] = s
end
local function write_swaps()
    local function text(all: { number }): string
        local out = {}
        for _, p in all do table.insert(out, string.format("%08X", p)) end
        return table.concat(out, ",")
    end
    local lines = {}
    for gun, s in swaps do table.insert(lines, gun .. ":" .. text(s.ours) .. ":" .. text(s.bare)) end
    table.sort(lines)
    vise.storage.set("swaps", table.concat(lines, "\n"))
end
local function note(layer: any, object: string, gun: string, want: number, parts: { number })
    local w = wore[gun] or { at = 0, parts = {}, bare = {} }
    wore[gun] = w
    local on = {}
    if want > 0 then
        for _, p in parts do
            if has(object, p) then table.insert(on, p) end
        end
    end
    w.parts[layer.kind] = if #on > 0 then on else nil :: any
    w.bare[layer.kind] = layer.bare
end
local touched = {} :: { [string]: boolean } -- guns whose metal we changed: only those are set right
for gun in string.gmatch(tostring(vise.storage.get("touched") or ""), "%x+") do touched[gun] = true end
local function touch(gun: string)
    if touched[gun] then return end
    touched[gun] = true
    local all = {}
    for k in touched do table.insert(all, k) end
    vise.storage.set("touched", table.concat(all, " "))
end
local function parts_of(layer: Layer, f: number): { number }
    if f == 0 then return layer.bare end
    if layer.kind == "body" then return { BODY } end
    if layer.kind == "small" then return COVER end
    return if f > DESIGN then METAL_COVER else { table.unpack(FINISHES[f], 3) }
end
local function any_on(object: string, parts: { number }): boolean
    for _, p in parts do
        if has(object, p) then return true end
    end
    return false
end
local function layer_of(kind: string, object: string, gun: string, want: number, own: { [number]: boolean }, own_wrap: number): Layer
    local all, covers = SMALL, COVER
    if kind == "metal" then all, covers = METAL, METAL_COVER elseif kind == "body" then all, covers = { BODY }, { BODY } end
    local layer = { kind = kind, all = all, bare = {}, on = 0, tries = 0, took = false } :: Layer
    for _, p in all do
        if own[p] then table.insert(layer.bare, p) end
    end
    if kind == "body" and own_wrap ~= 0 and own_wrap ~= BODY then table.insert(layer.bare, own_wrap) end
    local strange = false -- wears what isn't the player's
    for _, p in covers do -- with the game's own look until the plugin is ready: rather bare for that moment
        if has(object, p) and not own[p] then
            strange = true
            take_off(object, p)
        end
    end
    if strange then
        layer.on = -1
    elseif kind == "metal" then
        if want > 0 and want < DESIGN and any_on(object, parts_of(layer, want)) then
            layer.on, layer.took = want, true
            touch(gun)
            note(layer, object, gun, want, parts_of(layer, want))
        elseif touched[gun] then
            for _, p in METAL do
                if has(object, p) and not own[p] then layer.on = -1 end
            end
        end
    end
    return layer
end
local function dress(layer: Layer, object: string, gun: string, want: number)
    for _, p in layer.all do
        if has(object, p) then take_off(object, p) end
    end
    local parts = parts_of(layer, want)
    if layer.kind == "body" then
        if want > 0 then -- it goes where the wraps go
            for _, p in WRAPS do
                if has(object, p) then take_off(object, p) end
            end
            for _, p in layer.bare do
                if has(object, p) then take_off(object, p) end
            end
        elseif mine[gun] then
            parts = {}
        end
    end
    for _, p in parts do put_on(object, p) end
    layer.tries = if want == layer.on then layer.tries + 1 else 0
    layer.on, layer.took = want, any_on(object, parts)
    if layer.kind == "metal" and want > 0 then touch(gun) end
    note(layer, object, gun, want, parts)
end
local function fine(layer: Layer, object: string, want: number): boolean
    return want == layer.on and (want == 0 or layer.tries >= 3 or (if layer.took then any_on(object, parts_of(layer, want)) else layer.kind ~= "metal"))
end
-- All but a finish on the metal waits a moment for the plugin, and the plugin's change is undone when the gun has it. The
-- order is three looks, for small parts, metal and body; "W" is a wrap's, "0" none. One gun at a time
-- (`turn`): there is one order for all of them.
local ordered, since, turn = "0", 9, nil :: string?
local function tell_looks(look: string)
    if look ~= ordered then
        ordered, since = look, 0
        vise.storage.set("looks", look)
    end
end
vise.storage.set("looks", "0")
local function ready(object: string, look: string): boolean
    if turn and turn ~= object then return false end
    turn = object
    tell_looks(look)
    if since < 0.3 then return false end
    since = 0.3
    return true
end
local function looks_time(dt: number)
    since += dt
    if since >= 0.9 then turn = nil end
    if since >= 1.3 then tell_looks("0") end
end
type Looks = { small: number, metal: number, body: number, order: string }
-- What a gun gets. The same picture serves every design: only another place for it means putting the parts on again.
local function looks_of(gun: string): Looks?
    local looks = { small = 0, metal = 0, body = if body[gun] and not mine[gun] then body[gun].f else 0, order = "0" } :: Looks
    local function one(f: number, last: string): (number, string)
        local user = gun .. last
        local n = f - DESIGN
        if n <= 0 then
            give_back(user)
            return f, if f > 0 then FINISHES[f][2] else "0"
        end
        local same = user -- the gun's other place with this design has the picture already
        if mine[gun] and mine[gun].n == n then
            same = gun
        elseif last == "*" and coat[gun] and coat[gun].f == f then
            same = gun .. "+"
        end
        if same ~= user then give_back(user) end
        local i = wrap_for(same)
        if not i then return -1, "0" end
        return DESIGN + i, "W" .. WRAP_LOOKS[i]
    end
    local small, metal = "0", "0"
    looks.small, small = one(if coat[gun] then coat[gun].f else 0, "+")
    looks.metal, metal = one(if shine[gun] then shine[gun].f else 0, "*")
    tell()
    if looks.small < 0 or looks.metal < 0 then return nil end -- no picture free: this gun stays as it is
    if looks.metal < DESIGN then metal = "0" end -- the game's own parts do that
    if looks.small > 0 or looks.body > 0 or metal ~= "0" then
        looks.order = small .. " " .. metal .. " " .. (if looks.body > 0 then FINISHES[looks.body][2] else "0")
    end
    return looks
end
-- Any part put on or taken off makes the game set up the whole gun again: the plugin has to be ready for all of it.
local function may_change(object: string, gun: string): boolean
    local looks = looks_of(gun)
    return looks ~= nil and (looks.order == "0" or ready(object, looks.order))
end
local function polish(w: Worn)
    local object, gun = w.object, w.gun
    local looks = looks_of(gun)
    if not looks then return end
    for _, kind in { "body", "metal", "small" } do
        local layer = (w :: any)[kind] :: Layer
        local want = (looks :: any)[kind] :: number
        if not fine(layer, object, want) then
            local go = if looks.order == "0" and (ordered == "0" or #layer.bare == 0) then true else ready(object, looks.order)
            if go then dress(layer, object, gun, want) end
        end
    end
end
local function worn_by(object: string, gun: string, own: { [number]: boolean }, own_wrap: number): Worn
    local m = if shine[gun] then shine[gun].f else 0
    return { object = object, gun = gun, tries = 0, metal = layer_of("metal", object, gun, m, own, 0), small = layer_of("small", object, gun, 0, own, 0),
        body = layer_of("body", object, gun, 0, own, own_wrap) }
end
local in_hand = nil :: Worn?

local function each_piece(inventory: number, guid: buffer, seen: (buffer) -> ())
    local rec = buffer.create(256)
    if not call("INVENTORY::INVENTORY_GET_INVENTORY_ITEM", "i32,buf,buf,b->b", inventory, guid, rec, false) then return end
    for i = 0, math.min(buffer.readu32(rec, 0x38), 60) - 1 do
        local child = buffer.create(256)
        if call("INVENTORY::_INVENTORY_GET_INVENTORY_ITEM_CHILD", "i32,buf,i32,buf->b", inventory, guid, i, child)
            and buffer.readu8(child, 0x28) ~= 0 then seen(child) end
    end
end
local function own_wrap(inventory: number, guid: buffer): number -- the game's wrap the player has on this gun, 0: none
    local wrap = 0
    each_piece(inventory, guid, function(kind)
        local up = buffer.create(32)
        buffer.copy(up, 0, kind, 0, 16)
        each_piece(inventory, up, function(piece)
            if buffer.readu32(piece, 0x24) == WRAP_SPOT then wrap = buffer.readu32(piece, 0x10) end
        end)
    end)
    return wrap
end

local function own_of(inventory: number, guid: buffer, gun: string): { [number]: boolean } -- finishes the player has on this gun in the game
    local all = {}
    each_piece(inventory, guid, function(kind)
        local up = buffer.create(32)
        buffer.copy(up, 0, kind, 0, 16)
        each_piece(inventory, up, function(piece) all[buffer.readu32(piece, 0x10)] = true end)
    end)
    local s = swaps[gun]
    if s then
        for _, p in s.ours do all[p] = nil :: any end
        for _, p in s.bare do all[p] = true end
    end
    return all
end

local function owned(inventory: number, gun: string): boolean
    local guid, rec = buffer.create(32), buffer.create(256)
    for k = 0, 15 do buffer.writeu8(guid, k, tonumber(string.sub(gun, k * 2 + 1, k * 2 + 2), 16) or 0) end
    return call("INVENTORY::INVENTORY_GET_INVENTORY_ITEM", "i32,buf,buf,b->b", inventory, guid, rec, false)
end

-- Do the game's numbers for guns outlast a restart? Looked at once per character, with the guns kept from last time. When
-- none of them is there any more, each design goes to the first gun of its kind the player takes out.
local checked = {} :: { [string]: boolean }
local lost = {} :: { [string]: boolean }
local function find_again(inventory: number, who: string)
    checked[who] = true
    local all, found = {}, 0
    for key, g in mine do
        if g.who == who then
            table.insert(all, key)
            if owned(inventory, key) then found += 1 end
        end
    end
    if #all == 0 then return end
    log(string.format("%d of your %d wrapped guns found again", found, #all))
    if found == 0 then
        for _, key in all do lost[key] = true end
    end
end

local person = "" -- the character's model
-- Picked up again after a drop: has what one of our guns wore, and that gun is gone. Its looks go on.
local function picked_up(inventory: number, gun: string, name: string, its: { [number]: boolean }, wrap: number)
    local best, latest = nil :: string?, -1
    local function check(old: string, g: any)
        if old == gun or g.name ~= name or g.who ~= person then return end
        local w, m = wore[old], mine[old]
        local same, seen = 0, if m then m.at or 0 else 0
        if m then
            if not m.worn or WRAPS[m.worn] ~= wrap then return end
            same += 1
        end
        if w then
            seen = math.max(seen, w.at)
            for _, parts in w.parts do
                local found = false
                for _, p in parts do found = found or its[p] == true end
                if not found then return end
                same += 1
            end
        end
        if same > 0 and seen > latest and not owned(inventory, old) then best, latest = old, seen end
    end
    for _, all in { mine, shine, coat, body } do
        for old, g in all do check(old, g) end
    end
    if not best then return end
    local w = wore[best]
    if w then
        local s = { ours = {}, bare = {} }
        for kind, parts in w.parts do
            for _, p in parts do table.insert(s.ours, p) end
            for _, p in w.bare[kind] or {} do
                if kind ~= "body" then table.insert(s.bare, p) end
            end
        end
        if #s.ours > 0 or #s.bare > 0 then swaps[gun] = s end
        swaps[best] = nil
        wore[best] = nil
        write_swaps()
    end
    for i in WRAPS do
        if users[i] and gun_of(users[i]) == best then users[i] = gun .. string.sub(users[i], #(best :: string) + 1) end
    end
    if wrap ~= 0 and (mine[best] or body[best]) then not_theirs(gun, wrap) end
    if touched[best] then touch(gun) end
    mine[gun], mine[best] = mine[best], nil
    shine[gun], shine[best] = shine[best], nil
    coat[gun], coat[best] = coat[best], nil
    body[gun], body[best] = body[best], nil
    keep()
    log(name .. ": picked up again, keeps its looks")
end

local current, key = "", "" -- the gun the menu is about: the last one in the player's hand
local dressed, times, own = nil :: string?, 0, 0
local function look()
    local ped = call("PLAYER::PLAYER_PED_ID", "->h")
    if not there(ped) then return end
    local b = buffer.create(16)
    if not call("WEAPON::GET_CURRENT_PED_WEAPON", "h,buf,i32,b->b", ped, b, 0, false) then return end
    local name = gun_name[buffer.readu32(b, 0)]
    if not name then return end -- the design stays painted, so it is there when the gun comes out again
    local object = call("WEAPON::GET_CURRENT_PED_WEAPON_ENTITY_INDEX", "h,i32->h", ped, 0)
    if not there(object) then return end
    local guid = buffer.create(32)
    if not call("WEAPON::_GET_CURRENT_PED_WEAPON_GUID", "h,buf->b", ped, guid) then return end
    local gun = ""
    for k = 0, 15 do gun ..= string.format("%02X", buffer.readu8(guid, k)) end
    if gun == string.rep("0", 32) then return end
    held = gun
    if object ~= dressed or gun ~= key then
        local inventory = call("INVENTORY::_INVENTORY_GET_INVENTORY_ID_FROM_PED", "h->i32", ped)
        if inventory == -1 then return end
        person = string.gsub(tostring(call("ENTITY::GET_ENTITY_MODEL", "h->u64", ped)), "%W", "")
        if not checked[person] then find_again(inventory, person) end
        if not mine[gun] then
            for old, g in mine do
                if lost[old] and g.name == name and g.who == person then
                    mine[gun], mine[old], lost[old] = g, nil, nil
                    keep()
                    break
                end
            end
        end
        dressed, times, own = object, 0, own_wrap(inventory, guid)
        if own ~= 0 and ours[gun] ~= own and mine[gun] and mine[gun].worn == place_of(own) then not_theirs(gun, own) end
        if not (mine[gun] or shine[gun] or coat[gun] or body[gun]) and not swaps[gun] then
            picked_up(inventory, gun, name, own_of(inventory, guid, gun), own)
        end
        if ours[gun] == own then own = 0 end
        in_hand = worn_by(object, gun, own_of(inventory, guid, gun), own)
        log(string.format("%s ..%s in the hand, %s", name, string.sub(gun, -8), if mine[gun] or shine[gun] or coat[gun] or body[gun] then "known" else "new"))
        current, key = name, gun
    end
    local mine_too = place_of(own)
    if mine[gun] then
        local i = wrap_for(gun) or 1
        local wrap = WRAPS[i]
        mine[gun].worn, mine[gun].at = i, clock
        tell()
        if not has(object, wrap) and times < 3 and may_change(object, gun) then
            times += 1
            if own ~= 0 then take_off(object, own) end
            for _, w in WRAPS do
                if w ~= wrap and has(object, w) then take_off(object, w) end
            end
            if has(object, BODY) then take_off(object, BODY) end
            put_on(object, wrap)
        end
    else
        if mine_too then real[mine_too] = true end -- a wrap of the game's that shows as it is
        local off = false
        for _, w in WRAPS do
            if (w ~= own or body[gun]) and times < 3 and has(object, w) and may_change(object, gun) then
                take_off(object, w)
                off = true
            end
        end
        if off then
            times += 1
            if own ~= 0 and not body[gun] and not has(object, own) then put_on(object, own) end
        end
        for i in WRAPS do
            if users[i] == gun then users[i] = nil end
        end
        tell()
    end
    if in_hand then polish(in_hand) end
    if wore[gun] then wore[gun].at = clock end
end

-- The guns on the back, at the hip and so on: the game makes them anew when they are put away, without what we put on.
local carried = {} :: { [number]: Worn }
local function look_at_carried()
    local ped = call("PLAYER::PLAYER_PED_ID", "->h")
    if not there(ped) then return end
    local now = { [held] = true }
    for _, w in carried do now[w.gun] = true end
    in_use = now
    for place = 1, 24 do
        local object = call("WEAPON::GET_CURRENT_PED_WEAPON_ENTITY_INDEX", "h,i32->h", ped, place)
        local w = carried[place]
        if not there(object) then
            carried[place] = nil
        elseif w == nil or w.object ~= object then
            carried[place] = nil
            local guid = buffer.create(32)
            local inventory = call("INVENTORY::_INVENTORY_GET_INVENTORY_ID_FROM_PED", "h->i32", ped)
            if inventory ~= -1 and call("WEAPON::GET_PED_WEAPON_GUID_AT_ATTACH_POINT", "h,buf,i32,b->b", ped, guid, place, false) then
                local gun = ""
                for k = 0, 15 do gun ..= string.format("%02X", buffer.readu8(guid, k)) end
                if gun ~= string.rep("0", 32) then
                    local under = own_wrap(inventory, guid)
                    carried[place] = worn_by(object, gun, own_of(inventory, guid, gun), if ours[gun] == under then 0 else under)
                end
            end
        else
            if mine[w.gun] and w.tries < 3 then
                local i = wrap_for(w.gun)
                local wrap = WRAPS[i or 1]
                tell()
                if i and not has(object, wrap) and may_change(object, w.gun) then
                    w.tries += 1
                    for _, other in WRAPS do
                        if other ~= wrap and has(object, other) then take_off(object, other) end
                    end
                    if has(object, BODY) then take_off(object, BODY) end
                    put_on(object, wrap)
                end
            end
            polish(w)
        end
    end
end

-- The place in the gun store. What is tried out there is in `mine`, `shine`, `coat` and `body` like the rest, but only written down when
-- it is kept; `was` is how the gun came in.
local Store = require("vice_wraps_store")
local was = nil :: any
local holding = nil :: number? -- the gun to have in the hand there
local function before()
    if key ~= "" and (was == nil or was.key ~= key) then
        was = { key = key, wrap = mine[key], metal = shine[key], small = coat[key], body = body[key] }
    end
end
local function undo()
    if was then
        mine[was.key], shine[was.key], coat[was.key], body[was.key] = was.wrap, was.metal, was.small, was.body
        was, times = nil, 0
    end
    holding = nil
end
local function hand(): (any, number)
    local ped = call("PLAYER::PLAYER_PED_ID", "->h")
    local b = buffer.create(16)
    if not there(ped) or not call("WEAPON::GET_CURRENT_PED_WEAPON", "h,buf,i32,b->b", ped, b, 0, false) then return nil, 0 end
    return ped, buffer.readu32(b, 0)
end
local function take(hash: number)
    local ped, now = hand()
    if ped and now ~= hash then call("WEAPON::SET_CURRENT_PED_WEAPON", "h,u32,b,i32,b,b,i32->", ped, hash, true, 0, false, false, 0) end
end
local bag = {} :: { number }
local wraps, metals = { "None" }, { "None" }
for _, row in DESIGNS do table.insert(wraps, row[2]) end
for _, row in FINISHES do
    table.insert(metals, row[1])
    table.insert(wraps, row[1]) -- below the designs
end
local smalls = table.clone(metals) -- finishes first, then the designs
for _, row in DESIGNS do table.insert(smalls, row[2]) end
local function finish_tab(title: string, part: string, all: { [string]: any }, names: { string }): any
    local function place(g: any): number
        return if not g then 1 elseif g.f > DESIGN then #metals + g.f - DESIGN else g.f + 1
    end
    return {
        name = title,
        rows = function(): { string } return names end,
        now = function(): number return place(all[key]) end,
        kept = function(): number
            return place(if was and was.key == key then was[part] else all[key])
        end,
        try = function(i: number)
            if key == "" or not holding or gun_name[holding] ~= current then return end
            before()
            local f = if i > #metals then DESIGN + i - #metals else i - 1
            all[key] = if f > 0 then { f = f, who = person, name = current } else nil
        end,
    }
end
local function wrap_place(g: any, b: any): number
    return if g then g.n + 1 elseif b then 1 + #DESIGNS + b.f else 1
end
Store.start({
    gun = function(): string return if holding and key ~= "" then current else "" end,
    undo = undo,
    hold = function()
        if holding then take(holding) end
    end,
    keep = function(): boolean
        if key == "" or not holding then return false end
        keep()
        was = nil
        before()
        return true
    end,
    tabs = {
        {
            name = "GUN",
            rows = function(): { string }
                local ped, names = hand(), {}
                bag = {}
                if not ped then return names end
                for _, row in order do
                    for hash, name in gun_name do
                        if name == row[2] and not BARE[name] and call("WEAPON::HAS_PED_GOT_WEAPON", "h,u32,i32,b->b", ped, hash, 0, false) then
                            table.insert(bag, hash)
                            table.insert(names, name)
                            break
                        end
                    end
                end
                return names
            end,
            now = function(): number return table.find(bag, holding or 0) or 1 end,
            kept = function(): number? return table.find(bag, holding or 0) end,
            try = function(i: number)
                if holding == bag[i] then return end
                undo()
                holding = bag[i]
                if holding then take(holding) end
            end,
        },
        {
            name = "WRAP",
            rows = function(): { string } return wraps end,
            now = function(): number return wrap_place(mine[key], body[key]) end,
            kept = function(): number
                return if was and was.key == key then wrap_place(was.wrap, was.body) else wrap_place(mine[key], body[key])
            end,
            try = function(i: number)
                if key == "" or not holding or gun_name[holding] ~= current then return end
                before()
                local n, f = i - 1, i - 1 - #DESIGNS
                mine[key] = if n > 0 and f <= 0 then { n = n, who = person, name = current } else nil
                body[key] = if f > 0 then { f = f, who = person, name = current } else nil
                times = 0
            end,
        },
        finish_tab("METAL", "metal", shine, smalls),
        finish_tab("SMALL PARTS", "small", coat, smalls),
    },
})

local settle, wait, broken = 2, 0, false
local store_broken, carry = false, true
vise.on_tick(function(dt: number)
    if broken or not vise.native.available() then return end
    if not store_broken and settle <= 0 then
        local good, why = pcall(Store.tick, dt)
        if not good then
            store_broken = true
            pcall(Store.close)
            log("the store stopped: " .. tostring(why))
        end
    end
    settle -= dt
    wait -= dt
    looks_time(dt)
    if settle > 0 or wait > 0 then return end
    wait = 0.05
    local ok, err = pcall(look)
    if ok and carry then
        local good, why = pcall(look_at_carried)
        if not good then
            carry = false
            log("guns put away stay as they are: " .. tostring(why))
        end
    end
    if not ok then
        broken = true
        pcall(Store.close)
        pcall(tell_nothing)
        log("stopped: " .. tostring(err))
    end
end)
vise.on_unload(function()
    pcall(Store.close, true)
    vise.storage.set("looks", "0")
    pcall(tell_nothing)
end)
log("ready")
