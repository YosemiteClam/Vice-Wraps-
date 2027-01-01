-- Vice Wraps in the gun store: a place to walk up to, and a screen with the gun in the hand in front of the camera.
-- What is highlighted is on the gun at once. Select keeps it, leaving without that puts the gun back as it was.
-- `mod` is what vice_wraps.luau gives: guns(), take(hash), gun(), tabs and how to read, try, keep and undo a choice.
local UI = require("ui_kit")
local Prompt = require("prompt_helpers")
local call = vise.native.call
local Store = {}

-- One in each gun store: where the player stands and looks, and where the button shows. Facing in radians.
Store.SPOTS = {
    { x = -1179.072, y = -1193.386, z = 3.098, facing = 0.546, px = -1179.25, py = -1193.09, pz = 3.50 },
    { x = -1795.924, y = -2461.136, z = 5.007, facing = 2.3, px = -1796.18, py = -2461.37, pz = 5.41 },
    { x = -2575.412, y = -3049.061, z = 11.181, facing = 1.3, px = -2575.75, py = -3048.97, pz = 11.58 },
    { x = -2321.086, y = -3403.822, z = 9.354, facing = 1.6, px = -2321.44, py = -3403.83, pz = 9.75 },
    { x = -2141.385, y = -5538.578, z = 5.075, facing = 2.7, px = -2141.53, py = -5538.89, pz = 5.48 },
    { x = -4836.691, y = -3365.284, z = 3.222, facing = 5.4, px = -4836.42, py = -3365.06, pz = 3.62 },
    { x = -5566.849, y = -1444.061, z = 40.513, facing = 2.3, px = -5567.11, py = -1444.29, pz = 40.91 },
    { x = -6759.748, y = -105.348, z = 7.892, facing = 4.5, px = -6759.41, py = -105.42, pz = 8.29 },
    { x = -6344.162, y = 3369.000, z = 5.946, facing = 0.2, px = -6344.23, py = 3369.34, pz = 6.35 },
    { x = -3301.159, y = 4245.310, z = 31.592, facing = 1.9, px = -3301.49, py = 4245.20, pz = 31.99 },
    { x = -2010.325, y = 2817.158, z = 23.308, facing = 5.3, px = -2010.03, py = 2817.35, pz = 23.71 },
    { x = -2575.184, y = 1375.638, z = 8.599, facing = 2.2, px = -2575.47, py = 1375.43, pz = 9.00 },
    { x = -1722.168, y = 419.429, z = 3.979, facing = 2.0, px = -1722.49, py = 419.28, pz = 4.38 },
    { x = -1251.772, y = 640.103, z = 3.219, facing = 4.1, px = -1251.49, py = 639.90, pz = 3.62 },
    { x = -759.031, y = 655.176, z = 3.159, facing = 1.1, px = -759.34, py = 655.33, pz = 3.56 },
    { x = -659.447, y = 212.852, z = 3.619, facing = 1.7, px = -659.79, py = 212.81, pz = 4.02 },
    { x = -1219.578, y = 132.416, z = 1.092, facing = 0.6, px = -1219.78, py = 132.70, pz = 1.49 },
    { x = -1364.239, y = -601.750, z = 3.541, facing = 3.9, px = -1364.00, py = -602.00, pz = 3.94 },
    { x = -1120.710, y = 1320.951, z = 5.519, facing = 4.6, px = -1120.36, py = 1320.91, pz = 5.92 },
    { x = -260.191, y = 1844.016, z = 3.601, facing = 6.2, px = -260.16, py = 1844.36, pz = 4.00 },
    { x = 1676.026, y = 1377.245, z = 3.565, facing = 0.3, px = 1675.92, py = 1377.58, pz = 3.96 },
    { x = -3160.008, y = 6962.160, z = 139.749, facing = 5.4, px = -3159.74, py = 6962.38, pz = 140.15 },
    { x = -6421.546, y = -6339.443, z = 2.750, facing = 0.3, px = -6421.65, py = -6339.11, pz = 3.15 },
    { x = -6750.952, y = 4033.796, z = 3.876, facing = 2.5, px = -6751.16, py = 4033.52, pz = 4.28 },
}
local SHOWN = 11 -- rows
local EMPTY_HAND = 0x5595784F
local WHITE, GREY, DARK, PINK = { 255, 255, 255, 1 }, { 190, 190, 200, 1 }, { 18, 16, 24, 1 }, { 255, 95, 174, 1 }

local mod = nil :: any
local prompt = nil :: number?
local age, stepped_up = 0, false -- of the button: seconds, and whether the player has come up to it
local near = nil :: any
local cam = nil :: number?
local turn, close_up, at_x, at_y, at_z = 0, 1, nil :: number?, 0, 0
local wait, retake = 0, 0
-- Nothing of the game can be called while a script is being replaced, so the next one lets the player go.
local left_open, leaving = vise.storage.get("store_open") ~= false, false
-- The spot on the minimap. Kept as "number x y", one a line, to clear what a replaced script left.
type Mark = { id: number, x: number, y: number }
local mark, old_marks = nil :: Mark?, {} :: { Mark }
for id, x, y in string.gmatch(tostring(vise.storage.get("map_mark") or ""), "(%d+) (%S+) (%S+)") do
    table.insert(old_marks, { id = tonumber(id) or 0, x = tonumber(x) or 0, y = tonumber(y) or 0 })
end
local screen = { is_open = false, blur = false } :: any

local function there(h: any): boolean
    return vise.native.handle_valid(h) and call("ENTITY::DOES_ENTITY_EXIST", "h->b", h)
end
local function player(): any
    local ped = call("PLAYER::PLAYER_PED_ID", "->h")
    return if there(ped) then ped else nil
end
-- On the minimap only while the player is inside the store.
local function is_there(m: Mark): boolean -- the number may be another mark's after a restart
    local x, y = call("MAP::GET_BLIP_COORDS", "i32->v3", m.id)
    return type(x) == "number" and (x - m.x) ^ 2 + (y - m.y) ^ 2 < 1
end
local function keep_marks()
    local lines = {}
    for _, m in old_marks do table.insert(lines, string.format("%d %.2f %.2f", m.id, m.x, m.y)) end
    if mark then table.insert(lines, string.format("%d %.2f %.2f", mark.id, mark.x, mark.y)) end
    local all = table.concat(lines, "\n")
    if vise.storage.get("map_mark") ~= all then vise.storage.set("map_mark", all) end
end
local function clear_old() -- the game may not take one away at once: again until it is gone
    for i = #old_marks, 1, -1 do
        local m = old_marks[i]
        if is_there(m) then
            local b = buffer.create(4)
            buffer.writei32(b, 0, m.id)
            call("MAP::REMOVE_BLIP", "buf->", b)
        else
            table.remove(old_marks, i)
        end
    end
end
local function unmark()
    if mark then table.insert(old_marks, mark) end
    mark = nil
    clear_old()
    keep_marks()
end
local marked, no_mark = nil :: any, false
-- Our own picture on it, where this VISE can do that. Else the game's pin.
local icon, icon_tries = nil :: number?, 0
local function style(): number
    if not icon and icon_tries < 5 then
        icon_tries += 1
        local good, GameUI = pcall(require, "game_ui")
        if good and type(GameUI) == "table" and type(GameUI.map) == "table" and GameUI.map.sprite and GameUI.map.style then
            local pin = vise.joaat("BLIP_STYLE_WAYPOINT")
            local sprite, why = GameUI.map.sprite("vice_wraps_icon", { image = "lib/vice_wraps_icon.png", shape = "rounded", fit = "cover", rim = 0 })
            if sprite then icon, why = GameUI.map.style("vice_wraps_spot", { parent = pin, sprite = sprite, sprite_color = 0xFFFFFF }) end
            if not icon and icon_tries == 5 then vise.log("[vicewraps] plain pin on the minimap: " .. tostring(why)) end
        else
            icon_tries = 5
        end
    end
    return icon or vise.joaat("BLIP_STYLE_WAYPOINT")
end
local function show_mark(ped: any)
    if #old_marks > 0 then
        clear_old()
        keep_marks()
    end
    local s = if near and call("INTERIOR::GET_INTERIOR_FROM_ENTITY", "h->i32", ped) ~= 0 then near else nil
    if s and not icon and icon_tries < 5 then
        style()
        if not icon and icon_tries < 5 then return end -- the picture needs a moment
    end
    if s == marked and (s == nil or (mark and is_there(mark))) then return end
    unmark()
    marked = s
    if not s then return end
    local id = call("MAP::BLIP_ADD_FOR_COORDS", "u32,v3->i32", style(), s.px, s.py, s.pz)
    if type(id) ~= "number" or id == 0 then return end
    mark = { id = id, x = s.px, y = s.py }
    keep_marks()
end
local function drop_cam()
    if not cam then return end
    call("CAMERA::RENDER_SCRIPT_CAMS", "b,b,i32,b,b,i32->", false, false, 0, true, false, 0)
    call("CAMERA::SET_CAM_ACTIVE", "i32,b->", cam, false)
    call("CAMERA::DESTROY_CAM", "i32,b->", cam, false)
    cam = nil
end

-- The camera in front of the gun, the panel's side left free. It follows slowly, so the player's breathing doesn't shake it.
local function film(dt: number)
    local ped = player()
    if not ped or not near then return end
    local object = call("WEAPON::GET_CURRENT_PED_WEAPON_ENTITY_INDEX", "h,i32->h", ped, 0)
    local x, y, z
    if there(object) then
        x, y, z = call("ENTITY::GET_ENTITY_COORDS", "h,b->v3", object, true)
    else
        x, y, z = call("ENTITY::GET_ENTITY_COORDS", "h,b->v3", ped, true)
        z += 0.15
    end
    if at_x == nil or (x - at_x) ^ 2 + (y - at_y) ^ 2 + (z - at_z) ^ 2 > 2.25 then
        at_x, at_y, at_z = x, y, z
    else
        local k = math.min(1, dt * 4)
        at_x, at_y, at_z = at_x + (x - at_x) * k, at_y + (y - at_y) * k, at_z + (z - at_z) * k
    end
    local stick = (tonumber(vise.input.pad_axis("RX")) or 0)
    local push = (tonumber(vise.input.pad_axis("RY")) or 0)
    if vise.input.is_down("D") then stick = 1 elseif vise.input.is_down("A") then stick = -1 end
    if vise.input.is_down("W") then push = 1 elseif vise.input.is_down("S") then push = -1 end
    if math.abs(stick) > 0.15 then turn = math.clamp(turn + stick * dt * 1.6, -1.3, 1.3) end
    if math.abs(push) > 0.15 then close_up = math.clamp(close_up - push * dt * 0.6, 0.55, 1.5) end
    local away = near.facing + math.pi + turn -- the way from the gun to the camera
    local ax, ay = -math.sin(away), math.cos(away)
    local cx, cy, cz = at_x + ax * close_up, at_y + ay * close_up, at_z + 0.1
    local side = close_up * 0.15 -- looks past the gun, which puts it right of the middle, clear of the list
    local tx, ty = at_x + ay * side, at_y - ax * side
    if not cam then
        for _ = 1, 2 do -- the first one may be refused
            local c = call("CAMERA::CREATE_CAMERA_WITH_PARAMS", "u32,v3,v3,f32,b,i32->i32",
                vise.joaat("DEFAULT_SCRIPTED_CAMERA"), cx, cy, cz, 0, 0, 0, 45, false, 2)
            if type(c) == "number" and c > 0 then cam = c; break end
        end
        if not cam then return end
        pcall(call, "CAMERA::SET_CAM_NEAR_CLIP", "i32,f32->", cam, 0.05)
        call("CAMERA::SET_CAM_ACTIVE", "i32,b->", cam, true)
        call("CAMERA::RENDER_SCRIPT_CAMS", "b,b,i32,b,b,i32->", true, false, 0, true, false, 0)
    end
    call("CAMERA::SET_CAM_COORD", "i32,v3,b->", cam, cx, cy, cz, false)
    call("CAMERA::POINT_CAM_AT_COORD", "i32,v3->", cam, tx, ty, at_z)
    call("GRAPHICS::DRAW_LIGHT_WITH_RANGE", "v3,i32,i32,i32,f32,f32->", cx, cy, cz + 0.4, 255, 246, 235, 8, 150)
end

local function stand(on: boolean)
    local ped = player()
    if not ped then return end
    call("ENTITY::FREEZE_ENTITY_POSITION", "h,b->", ped, on)
    if on and near then call("ENTITY::SET_ENTITY_HEADING", "h,f32->", ped, (near.facing + math.pi) % (2 * math.pi)) end
end

-- The list of the tab: for guns what the player owns, else what the mod offers.
function screen.fill(self: any)
    local tab = mod.tabs[self.tab]
    self.rows = tab.rows()
    self.at = math.clamp(tab.now() or 1, 1, math.max(#self.rows, 1))
    self.due = nil
end
function screen._opened(self: any)
    self.is_open = true
    vise.storage.set("store_open", true)
    self.tab, self.note, self.note_left = 1, "", 0
    turn, close_up, at_x = 0, 1, nil
    stand(true)
    self:fill()
    if #self.rows > 0 then self.due = 0 end
end
function screen._closed(self: any)
    self.is_open = false
    pcall(mod.undo)
    if leaving then return end
    pcall(drop_cam)
    pcall(stand, false)
    vise.storage.set("store_open", false)
    local ped = player()
    if ped then pcall(call, "WEAPON::SET_CURRENT_PED_WEAPON", "h,u32,b,i32,b,b,i32->", ped, EMPTY_HAND, true, 0, false, false, 0) end
end
function screen.update(self: any, dt: number): boolean
    if not player() or not near then return false end
    local press = UI.input.pressed
    if press("back") then return false end
    if press("tab_left") or press("tab_right") or press("left") or press("right") then
        local by = if press("tab_left") or press("left") then -1 else 1
        self.tab = (self.tab - 1 + by) % #mod.tabs + 1
        self:fill()
    end
    local n = #self.rows
    if n > 0 and (press("up") or press("down")) then
        self.at = (self.at - 1 + (if press("up") then -1 else 1)) % n + 1
        self.due = if self.tab == 1 then 0.35 elseif self.tab == 4 then 0.15 else 0.06 -- a gun takes longer to take out than a wrap to change
    end
    if self.due then
        self.due -= dt
        if self.due <= 0 then
            self.due = nil
            mod.tabs[self.tab].try(self.at)
        end
    end
    if press("accept") and n > 0 then
        if self.due then self.due = nil; mod.tabs[self.tab].try(self.at) end
        if self.tab == 1 then
            self.tab = 2
            self:fill()
        else
            self.note, self.note_left = if mod.keep() then "Saved on your gun" else "Take out a gun first", 2.5
        end
    end
    self.note_left -= dt
    retake -= dt
    if retake <= 0 then -- the store puts guns away
        retake = 0.4
        mod.hold()
    end
    film(dt)
    return true
end
function screen.draw(self: any, top: boolean)
    local Draw = UI.draw
    local x, y, w, row = 70, 112, 560, 52
    local h = 190 + SHOWN * row
    Draw.rect(x, y, w, h, { DARK[1], DARK[2], DARK[3], 0.82 })
    Draw.rect(x, y, w, 6, PINK)
    UI.text("VICE WRAPS", x + 28, y + 26, { size = 46, face = "condensed", color = WHITE })
    UI.text(mod.gun(), x + w - 28, y + 40, { size = 24, color = GREY, align = "right", max_width = 270 })
    local tx = x + 28
    for i, tab in mod.tabs do
        local on = i == self.tab
        UI.text(tab.name, tx, y + 92, { size = 28, face = "condensed", color = if on then PINK else GREY })
        local long = Draw.measure(tab.name, 28, "condensed")
        if on then Draw.rect(tx, y + 128, long, 3, PINK) end
        tx += long + 38
    end
    local n, first = #self.rows, math.clamp(self.at - SHOWN // 2, 1, math.max(1, #self.rows - SHOWN + 1))
    if n == 0 then
        UI.text("You have no guns with you", x + 28, y + 160, { size = 26, color = GREY })
    end
    local kept = mod.tabs[self.tab].kept()
    for i = first, math.min(n, first + SHOWN - 1) do
        local ry = y + 146 + (i - first) * row
        if i == self.at then UI.parts.highlight(x + 12, ry, w - 24, row - 4) end
        local ink, mark = WHITE, PINK
        if i == self.at then ink, mark = DARK, DARK end
        UI.text(self.rows[i], x + 28, ry + 9, { size = 26, color = ink, max_width = 400 })
        if i == kept then UI.text("ON", x + w - 34, ry + 9, { size = 24, face = "bold", color = mark, align = "right" }) end
    end
    if n > 0 then UI.text(self.at .. " / " .. n, x + w - 28, y + h - 38, { size = 22, color = GREY, align = "right" }) end
    if self.note_left > 0 then UI.text(self.note, x + 28, y + h - 40, { size = 24, face = "bold", color = PINK }) end
    if top then
        UI.hints({ { "tab_right", "Next" }, { "accept", "Select" }, { "back", "Exit" } })
    end
end

function Store.is_open(): boolean return screen.is_open end
function Store.start(m: any) mod = m end
function Store.close(replaced: boolean?)
    leaving = replaced == true
    if screen.is_open then UI.unfocus(screen) end
    pcall(Prompt.remove_all)
    if not leaving then pcall(unmark) end
    prompt = nil
end

function Store.tick(dt: number)
    if left_open then
        if not player() then return end
        left_open = false
        call("CAMERA::RENDER_SCRIPT_CAMS", "b,b,i32,b,b,i32->", false, false, 0, true, false, 0)
        stand(false)
        vise.storage.set("store_open", false)
    end
    UI.tick(dt)
    if screen.is_open then return end
    wait -= dt
    if wait <= 0 then
        wait = 0.5
        local ped = player()
        if not ped then return end
        local x, y, z = call("ENTITY::GET_ENTITY_COORDS", "h,b->v3", ped, true)
        near = nil
        for _, s in Store.SPOTS do
            if (s.x - x) ^ 2 + (s.y - y) ^ 2 + (s.z - z) ^ 2 < 400 then near = s end
        end
        if not no_mark then
            local fine, why = pcall(show_mark, ped)
            if not fine then
                no_mark = true
                vise.log("[vicewraps] no spot on the minimap: " .. tostring(why))
            end
        end
        -- The game forgets a button that was made while the store was still loading, and still says it is there. So it is made
        -- only close by, and once more when the player steps up to it.
        local away = if near then math.sqrt((near.x - x) ^ 2 + (near.y - y) ^ 2 + (near.z - z) ^ 2) else 100
        age += 0.5
        if away > 2 then stepped_up = false end
        if prompt and (away > 5 or not Prompt.exists(prompt) or (away < 1.3 and not stepped_up and age > 2)) then
            Prompt.remove(prompt)
            prompt = nil
        end
        if near and away < 4 and not prompt then
            local id, why = Prompt.at(near.px, near.py, near.pz, "VICE WRAPS")
            prompt, age = id, 0
            if why then vise.log("[vicewraps] prompt: " .. tostring(why)) end
        end
        if away < 1.3 then stepped_up = true end
    end
    if prompt and near and Prompt.pressed(prompt) then
        Prompt.remove(prompt)
        prompt, wait = nil, 1
        UI.focus(screen)
    end
end
return Store
