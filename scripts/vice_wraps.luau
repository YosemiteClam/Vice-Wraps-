-- Vice Wraps 1.0: 46 designs for your guns, free, picked in VISE Menu > Lua mods and changed while you look at the gun.
-- A gun with one of our designs gets one of the game's wraps, each gun another one (only the gun in the hand: what you own
-- stays as it is), and the plugin (vice_wraps.asi) paints the design over that wrap's picture on the graphics card.
local MenuBridge = require("menu_bridge")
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
} :: { any }
local gun_name, order = {} :: { [number]: string }, {} :: { any }
for _, row in GUNS do
    local new = true
    for _, had in order do new = new and had[2] ~= row[2] end
    if new then table.insert(order, row) end
    gun_name[row[1]] = row[2]
end

-- The player's own guns that got a design in the menu, each by the game's number for that very gun: another one of the same
-- kind, bought or picked up, stays as it is. Kept one per line: number|character|the plugin's number of the design|name.
local mine = {} :: { [string]: any }
local place = {} :: { [number]: number } -- of a design in the list, by the plugin's number
for i, row in DESIGNS do place[row[1]] = i end
for key, who, design, name in string.gmatch(tostring(vise.storage.get("mine") or ""), "(%x+)|(%w+)|(%d+)|([^\n]+)") do
    local n = place[tonumber(design) or 0]
    if n then mine[key] = { n = n, who = who, name = name } end
end
local function keep()
    local lines = {}
    for key, g in mine do table.insert(lines, key .. "|" .. g.who .. "|" .. DESIGNS[g.n][1] .. "|" .. g.name) end
    table.sort(lines)
    vise.storage.set("mine", table.concat(lines, "\n"))
end

-- Which gun each of WRAPS is for, and when it was last in the hand. The one longest away gives its wrap to the next gun.
local users, used, clock = {} :: { [number]: string }, {} :: { [number]: number }, 0
local real = {} :: { [number]: boolean } -- the player has this one on a gun as it is: not ours to paint
local function wrap_for(gun: string): number
    local best = 0
    for i in WRAPS do
        if users[i] == gun and not real[i] then best = i end
    end
    if best == 0 then
        for i in WRAPS do
            if not real[i] and (best == 0 or (used[i] or 0) < (used[best] or 0)) then best = i end
        end
        if best == 0 then best = 1 end
        for i in WRAPS do
            if users[i] == gun then users[i] = nil end
        end
        users[best] = gun
    end
    clock += 1
    used[best] = clock
    return best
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
        local g = if users[i] and not real[i] then mine[users[i]] else nil
        out[i] = tostring(if g then DESIGNS[g.n][1] else 0)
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
            local guid, rec = buffer.create(32), buffer.create(256)
            for k = 0, 15 do buffer.writeu8(guid, k, tonumber(string.sub(key, k * 2 + 1, k * 2 + 2), 16) or 0) end
            if call("INVENTORY::INVENTORY_GET_INVENTORY_ITEM", "i32,buf,buf,b->b", inventory, guid, rec, false) then found += 1 end
        end
    end
    if #all == 0 then return end
    log(string.format("%d of your %d wrapped guns found again", found, #all))
    if found == 0 then
        for _, key in all do lost[key] = true end
    end
end

local current, key, person = "", "", "" -- the gun the menu is about: the last one in the player's hand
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
        current, key = name, gun
    end
    local mine_too = place_of(own)
    if mine[gun] then
        local i = wrap_for(gun)
        local wrap = WRAPS[i]
        tell()
        if not has(object, wrap) and times < 3 then
            times += 1
            if own ~= 0 then take_off(object, own) end
            for _, w in WRAPS do
                if w ~= wrap and has(object, w) then take_off(object, w) end
            end
            log(string.format("%s: wrap %d on %s, now there %s, own %08X", name, i, tostring(put_on(object, wrap)), tostring(has(object, wrap)), own))
        end
    else
        if mine_too then real[mine_too] = true end -- a wrap of the game's that shows as it is
        local off = false
        for _, w in WRAPS do
            if w ~= own and times < 3 and has(object, w) then
                take_off(object, w)
                off = true
            end
        end
        if off then
            times += 1
            if own ~= 0 and not has(object, own) then put_on(object, own) end
            log(name .. ": wrap off again")
        end
        for i in WRAPS do
            if users[i] == gun then users[i] = nil end
        end
        tell()
    end
end

local bridge = MenuBridge.new()
local page = bridge:add_menu("vice_wraps", "Vice Wraps", "Free designs for the gun in your hand")
local list = bridge:add_menu("vice_wraps_guns", "Vice Wraps: All Guns", "All guns. Pick one you own to take it out")
local shown = nil :: string?
local function labels()
    local g = mine[key]
    local n = if g then g.n else nil
    local now = key .. "/" .. tostring(n)
    if shown == now then return end
    shown = now
    page:set_label("gun", "Gun: " .. (if current == "" then "take one out" else current))
    page:set_label("next", "Wrap: " .. (if n then DESIGNS[n][2] else "None"))
    for i, row in DESIGNS do page:set_label("d" .. i, row[2] .. (if i == n then "  (on)" else "")) end
    for i, row in order do
        local m = nil
        for k, other in mine do
            if other.name == row[2] and (m == nil or k == key) then m = other.n end
        end
        list:set_label("g" .. i, row[2] .. ": " .. (if m then DESIGNS[m][2] else "None"))
    end
    if not bridge:sync() then log("the menu was not taken") end
end
local function choose(n: number?)
    if key == "" then return end
    mine[key] = if n then { n = n, who = person, name = current } else nil
    times, shown = 0, nil
    keep()
end
local function step(by: number)
    local g = mine[key]
    local n = if g then g.n else nil
    choose(if n then (n - 1 + by) % #DESIGNS + 1 elseif by > 0 then 1 else #DESIGNS)
end
page:add_action("gun", "Gun: take one out", "The designs go only on this gun of yours. Take out another one to change it")
page:add_action("next", "Wrap: None", "The next design, on the gun at once", function() step(1) end)
page:add_action("back", "Previous Wrap", "One design back", function() step(-1) end)
page:add_action("off", "Take Wrap Off", "Back to the gun's own look", function() choose(nil) end)
for i, row in DESIGNS do
    page:add_action("d" .. i, row[2], "Puts this design on the gun at once", function() choose(i) end)
end
for i, row in order do
    list:add_action("g" .. i, row[2] .. ": None", "Takes this gun out if you own it. Then pick a design for it on the Vice Wraps page", function()
        if not vise.native.available() then return end
        local ped = call("PLAYER::PLAYER_PED_ID", "->h")
        if not there(ped) then return end
        for hash, name in gun_name do
            if name == row[2] and call("WEAPON::HAS_PED_GOT_WEAPON", "h,u32,i32,b->b", ped, hash, 0, false) then
                call("WEAPON::SET_CURRENT_PED_WEAPON", "h,u32,b,i32,b,b,i32->", ped, hash, true, 0, false, false, 0)
                return
            end
        end
    end)
end
labels()

local settle, wait, broken = 2, 0, false
vise.on_tick(function(dt: number)
    local fine, problem = pcall(function() bridge:poll() end)
    if not fine then log("the menu: " .. tostring(problem)) end
    if broken or not vise.native.available() then return end
    settle -= dt
    wait -= dt
    if settle > 0 or wait > 0 then return end
    wait = 0.05
    local ok, err = pcall(look)
    if not ok then
        broken = true
        pcall(tell_nothing)
        log("stopped: " .. tostring(err))
    end
    labels()
end)
vise.on_unload(function() pcall(tell_nothing) end)
log("ready")
