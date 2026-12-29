# Vice Wraps: Free Gun Wraps You Change Live

**Version 1.0 | By [Yosemiteclam1] | Story mode only | Needs VODKA and VISE**

Put a new look on your guns without a trip to the gun store. Vice Wraps gives you 46 designs made from patterns in the game's own files. Pick one in the menu and watch it change on the gun in your hand.

---

## Features

- **46 designs:** flowers, camo, animal print, skulls, flames, plaid, stars and stripes and more.
- **Not the gun store's wraps.** I compared the designs with the game's own gun wraps and took out the ones that were the same.
- **Changes live.** Flip through the designs while you hold the gun. No restart, no loading.
- **Free.** Nothing to buy and nothing to unlock.
- **Each gun has its own design.** Your pistol can have one and your shotgun another.
- **Only the guns you pick.** A gun you buy, spawn or pick up stays stock until you choose a design for it, even if it's the same model.
- **Remembers your picks** after a restart.
- **Lists 55 guns by name:** pistols, revolvers, SMGs, rifles, shotguns, snipers and more.
- **Doesn't change what you own.** Take the wrap off and the gun's own look is back.

---

## Requirements

- GTA VI build **1.0.2.1** running on **VODKA** (made and tested with 0.9.2)
- **VISE** (made and tested with 1.1.0)
- Windows 10 or 11
- **Story mode only.** Do not use it online.

---

## Installation

1. **Close the game completely.**
2. Download **Vice Wraps 1.0.zip** from **Releases** and extract it. Not the "Source code" files.
3. Press **Windows + R**, paste this and press Enter:

   `%LOCALAPPDATA%\VODKA`

4. Drag the **scripts** and **plugins** folders from the download into that window. If Windows asks to merge folders, say yes.
5. Check that the files ended up here:

```
VODKA
├── plugins
│   └── vice_wraps.asi
└── scripts
    └── vice_wraps.luau
```

6. Start the game and load story mode.

---

## How to use it

1. Take out a gun.
2. Press **Insert** or **F4** to open the VISE menu, then go to **Lua mods > Vice Wraps**.
3. Pick a design.

| Option | What it does |
|---|---|
| Gun | Shows which gun you're changing |
| Wrap | Goes to the next design |
| Previous Wrap | Goes back one design |
| Take Wrap Off | Brings back the gun's own look |
| Any design in the list | Puts that design on the gun right away |

The second page, **Vice Wraps: All Guns**, lists every gun and its design. Pick one you own to take it out.

---

## The designs

Hibiscus, Palm Shadows, Pool Flamingo, Lionfish, Octopus, Leopard Flowers, Football Helmets, Postage Stamps, Roosters, Aliens, Neon Leaves, Angry Veggies, Chrome Skulls, Patriot Skulls, Praying Hands, Flames, Molten Camo, Burning Skulls, Black Barbed Wire, Warped Checkers, Orange Shards, Green Slash, Patriot Splash, Bold Stars, Midnight Stars, Pink Digital Camo, Snow Digital Camo, Rose Camo, Cheetah, Red Plaid, Buffalo Check, Pink Argyle, Dollar Signs, Gold Monogram, White Monogram, Royal Baroque, Golden Tigers, Liquid Waves, Pixel Rain, Purple Swirl, Bubblegum Marble, Retro Arches, Paper Shapes, Soft Paint, Cartoon Eyes, Chrome Chaos

---

## The guns

AdB FRA, AdB M350, AdB PD-90, Arras Bullhead, Arras Flasher, BZI Vatra, Deever Tech DSG, Deever Tech GLR40, Duke 1922, Duke 556, Duke Mustang .357, Fairview FF-50, Fairview FF-SR, Fairview Kalinga .50, Fortune & Son Gorse 425, Fortune & Son Laird 350, Fortune & Son Moreland 850, Girardi AZ1200, Girardi ES18, Girardi ES9, Girardi Super400, Girardi Verro, Goodwin Comshot 12, Goodwin LMG 6, Hauners H-AT, Hawk & Little .38, Hawk & Little Mediator, Hawk & Little Morgan, Hillinger Boomer, Hillinger Heathen, Hillinger M306, Hillinger M306 TMR, Klose K17, Klose K17 MCD, Kozlov Hind, Kozlov KVGA-12, Kozlov KZ-59, Mason & Keen Longshot, Mason & Keen Shortstraw, Schlamm DRX, Schlamm DW-9, Scorpio Akulus, Scorpio Nipper .38, Shrewsbury Drifter, Shrewsbury Hobo, Shrewsbury SM-69, Shrewsbury SMS-01, Vom Feuer VF-G1, Vom Feuer VF5, Vom Feuer VF5C, Wortham W-10, Wortham W-14, Wortham W-22, Wortham WCR1, Zhang Wu Type 9

I haven't tried every gun on this list. If a design doesn't show on one of them, tell me which.

---

## Good to know

- **Up to 12 guns** can show their own design at the same time. If you use more, the one you left away the longest gets its design back when you take it out again.
- **From the ninth gun on,** designs can look a little softer.
- **You may see a design on someone else's gun.** Your designs are painted over some of the game's own wraps. If somebody nearby has the same wrap, or you look at it in the gun store, it can show your design.
- **A design can take a moment to appear** the first time you take a gun out.
- **Works next to CamRoll.** You can use both.

---

## Troubleshooting

**Vice Wraps isn't in the menu**
Check that `vice_wraps.luau` is in the **scripts** folder, then restart the game.

**The gun gets a plain camo instead of the design I picked**
Check that `vice_wraps.asi` is in the **plugins** folder, then restart the game. Plugins only load when the game starts.

**It still doesn't work**
Leave a comment with your VODKA and VISE versions, the gun and what happened. These two logs help a lot:
- `%LOCALAPPDATA%\VODKA\vise.log`
- `%LOCALAPPDATA%\VODKA\scripts\vice-wraps.log`

---

## How to remove it

Close the game, then delete `vice_wraps.asi` from **plugins** and `vice_wraps.luau` from **scripts**. The guns you own were never changed.

---

## The source

- `scripts/vice_wraps.luau`: the menu, and which design each gun has.
- `plugin/`: the plugin that paints the designs. Run `plugin/build.cmd` to build it. Needs Windows and Visual Studio 2022 with C++.
- `tests/`: tries the plugin without starting the game.

---

## License

Vice Wraps is free under the MIT License. It uses code based on [VISE](https://github.com/letilav0/VISE) (MIT), Mesa (MIT) and zlib's puff (zlib license). Their notices are in THIRD-PARTY-NOTICES.txt.

The designs themselves belong to the game and aren't in the download. The mod reads them from your own copy.
