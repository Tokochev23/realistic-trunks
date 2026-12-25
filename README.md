# Realistic Trunks

![Realistic Trunks](cover.jpg)

Changes trunk capacity for 178 vehicles based on the cargo space of their real-life counterparts (one stash bag per 100 litres). Vanilla only has five trunk sizes shared across everything, so a '59 Devanity holds two bags just like a Tempesta.

With this mod, the Devanity holds 6 and vans like the Speedo hold 25, which is the max cap in the mod. If a car's calculated number came out lower than vanilla, I kept the vanilla cap.

examples:

| Vehicle | Vanilla | With the mod |
|---|---|---|
| '68 Classique Stallion | 2 | 4 |
| '59 Albany Devanity | 2 | 6 |
| Declasse Granger 3600LX | 6 | 11 |
| Vapid Speedo | 10 | 25 |

Works on stolen cars too

## Back up your save first

The extra bags only fit while the mod is running. Take them out of your vehicles and save before disabling or removing it, or you risk losing anything over the vanilla limit.

## Installing

Requires game build 1.0.2.1 and either [ViceHook](https://github.com/0x000NULL/vicehook/releases) 0.31.0+ or [VISE](https://github.com/letilav0/VISE/releases) (with its ViceHook compatibility layer). Grab whichever file matches your setup from the [latest release](https://github.com/Tokochev23/realistic-trunks/releases/latest):

- `RealisticTrunks.asi` for manual installs or launchers. Put it in the same folder as `ViceHook.dll`. That's the mods folder of your runner (VODKA, LarpCity...), not the game folder.
- **VISE** (with VISE's ViceHook compatibility layer): put `RealisticTrunks.asi` in VISE's `plugins` folder.
- `RealisticTrunks-1.0.2-vicehook.zip` for ViceHook's installer. Drop it on `install.bat`.
- `RealisticTrunks-1.0.2-overshee.zip` for Overshee. Check your Overshee settings and make sure the runner's mods folder is the one containing `ViceHook.dll`.

## Changing the numbers

Run the game once and it generates `RealisticTrunks.ini` next to the `.asi`. Edit any car's number and restart the game:

```ini
; Declasse Granger 3600LX (vanilla 6)
granger3600lx = 11
```

Delete the `.ini` to reset back to the defaults. If you use Overshee, keep a copy of your `.ini` before updating because the zip includes its own.

## All 178 vehicles

"-" means I couldn't confirm the vanilla number. If the game's is higher, you get the game's.

<details>
<summary><b>Coupes</b> (18)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| '90 Annis Elegy | 2 | 2 | `elegy` |
| Ascot Paragon | 2 | 4 | `paragon` |
| Benefactor Schutzen | 2 | 3 | `schutzen` |
| Buckingham Windsor Drop | 4 | 4 | `windsor2` |
| Declasse Akane | 2 | 4 | `akane` |
| '85 Dinka Blista | 4 | 4 | `blista2` |
| '93 Dundreary Arcturus | 2 | 4 | `arcturus` |
| Emperor Vectre | 2 | 3 | `vectre` |
| Fathom FR36 | 2 | 2 | `fr36` |
| '82 Imponte Ruiner | 2 | 3 | `ruiner` |
| '85 Karin Futo | 2 | 2 | `futo` |
| Maibatsu Penumbra | 2 | 3 | `penumbra` |
| '97 Maibatsu Penumbra FF | 2 | 3 | `penumbraff` |
| Obey 8F Drafter | 2 | 5 | `drafter` |
| Ubermacht Apoc | 2 | 4 | `zion2` |
| Ubermacht Cypher | 2 | 4 | `cypher` |
| '32 Vapid Hustler | 2 | 2 | `hustler` |
| '90 Willard Lasso | 2 | 3 | `lasso` |

</details>

<details>
<summary><b>Emergency</b> (6)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| Ambulance (2nd version) | - | 11 | `ambulance2` |
| Brute Police Riot | - | 15 | `riot` |
| Declasse Ambulance | - | 11 | `ambulance` |
| Hauners Brigade | - | 15 | `brigade` |
| '99 Interstate Stockade | 10 | 25 | `stockade` |
| MTL Pumper | 4 | 9 | `firetruk2` |

</details>

<details>
<summary><b>Military</b> (1)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| '92 Mammoth Patriot | 6 | 8 | `patriot3` |

</details>

<details>
<summary><b>Muscle</b> (26)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| '65 Albany Buccaneer | 2 | 4 | `buccaneer` |
| '59 Albany Devanity | 2 | 6 | `devanity` |
| '50 Albany Hermes | 2 | 5 | `hermes` |
| '77 Albany Manana | 2 | 4 | `manana` |
| '69 Bravado Gauntlet Custom | 2 | 2 | `gauntlet5` |
| Bravado Gauntlet Hellfire | 2 | 5 | `gauntlet4` |
| '68 Classique Stallion | 2 | 4 | `stallion` |
| '55 Declasse Bobcat 500 | 6 | 7 | `declasse500` |
| '72 Declasse Picador | 6 | 8 | `picador` |
| '72 Declasse Tulip | 4 | 4 | `tulip` |
| '78 Declasse Tulip M-100 | - | 5 | `tulip2` |
| '74 Declasse Vamos | 2 | 4 | `vamos` |
| Declasse Vigero ZX Convertible | 2 | 2 | `vigero3` |
| '67 Declasse Yosemite | 6 | 9 | `yosemite` |
| '65 Dundreary Chino | 4 | 4 | `chino` |
| '77 Imponte Phoenix | 2 | 3 | `phoenix` |
| '64 Invetero Coquette | 2 | 2 | `coquette2` |
| '72 Schyster Deviant | 2 | 3 | `deviant` |
| '67 Sirius Transgressor | 2 | 3 | `transgressor` |
| Vapid Dominator | 2 | 4 | `dominator` |
| '65 Vapid Dominator | 2 | 2 | `dominatorclassic` |
| Vapid Dominator ASP | 2 | 3 | `dominator7` |
| Vapid Dominator GT | 2 | 3 | `dominator9` |
| '70 Vapid Ganado | 4 | 7 | `ganado` |
| '56 Vapid Slamvan | 6 | 8 | `slamvan` |
| '55 Vapid Stanier | 2 | 4 | `stanier55` |

</details>

<details>
<summary><b>Off-Road</b> (8)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| '77 BF Bandito | - | 2 | `bandito` |
| '73 BF Injection | 2 | 2 | `bfinjection4` |
| Bravado Swamp Blaster | 10 | 14 | `swamp` |
| HVY Wastelander | 10 | 18 | `wastelander` |
| Mer-Can Blast | 4 | 4 | `blast` |
| Mer-Can Outlaw | - | 1 | `outlaw` |
| '67 Vapid Dominator Buggy | - | 2 | `dominatorbuggy` |
| Vapid Marshall | 6 | 6 | `marshall` |

</details>

<details>
<summary><b>Pickups</b> (18)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| Bravado Bison | 6 | 9 | `bison` |
| '95 Bravado Bison | - | 10 | `bison4` |
| Bravado Bison 1800 | 6 | 10 | `bison1800` |
| Bravado Bison 3800 | 6 | 11 | `bison3800` |
| '95 Bravado Bison 900 | 6 | 10 | `bison900` |
| '84 Declasse Bobcat XL | 6 | 12 | `bobcatxl` |
| '86 Declasse Rancher | 6 | 9 | `rancher` |
| '81 Declasse Walton | 6 | 7 | `walton` |
| Declasse Yosemite 1500 | 6 | 10 | `yosemite1500` |
| Karin Contender | 6 | 9 | `contender` |
| '84 Karin Rebel | 6 | 7 | `rebel` |
| Vapid Caracara 4x4 | 6 | 10 | `caracara4x4` |
| Vapid Montagne Pickup | 6 | 6 | `montagnepu` |
| Vapid Reclaimer | 6 | 8 | `reclaimer` |
| '70 Vapid Reclaimer | 6 | 11 | `reclaimerclassic` |
| Vapid Riata | 6 | 7 | `riata` |
| Vapid Sandking XL | 6 | 12 | `sandking_4dr` |
| Vapid Sandking XT | 6 | 12 | `sandkingxt` |

</details>

<details>
<summary><b>SUVs</b> (23)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| Albany Cavalcade XL | 6 | 10 | `cavalcade3` |
| '95 Annis Hellion | 6 | 6 | `hellion` |
| Benefactor Dubsta | 6 | 6 | `dubsta` |
| Benefactor XLS | 6 | 7 | `xls` |
| Bravado Dorado | 6 | 8 | `dorado` |
| Bravado Gresley XT | 6 | 7 | `gresleyxt` |
| Buckingham Jubilee | 6 | 6 | `jubilee` |
| '82 Canis Crawler | 6 | 6 | `crawler` |
| Canis Kamacho | 6 | 7 | `kamacho` |
| Canis Mesa | 6 | 6 | `mesa` |
| Declasse Granger | 6 | 13 | `granger` |
| Declasse Granger 3600LX | 6 | 11 | `granger3600lx` |
| Dundreary Landstalker XL | 6 | 10 | `landstalker2` |
| Gallivanter Baller | 6 | 6 | `baller2` |
| Gallivanter Baller ST-D | 6 | 7 | `baller8` |
| Karin Allander | 6 | 6 | `allander` |
| Pegassi Toros | 6 | 6 | `toros` |
| Pfister Astron | 6 | 6 | `astron` |
| Ubermacht Rebla GTS | 6 | 7 | `reblagts` |
| Vapid Aleutian | 6 | 9 | `aleutian` |
| Vapid Montagne | 6 | 7 | `montagne` |
| Vapid Montagne XL | 6 | 7 | `montagnexl` |
| '70 Vapid Riata | 6 | 6 | `riataclassic` |

</details>

<details>
<summary><b>Sedans</b> (29)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| '85 Albany Emperor | 4 | 6 | `emperor` |
| Albany Primo | 4 | 4 | `primo` |
| Albany V-STR | 4 | 4 | `vstr` |
| BF Greta | 4 | 5 | `greta` |
| Benefactor Schafter S | 4 | 5 | `schafters` |
| Bravado Bogan | 4 | 5 | `bogan` |
| '07 Bravado Buffalo | 4 | 5 | `buffalo` |
| '19 Bravado Buffalo | 4 | 5 | `buffalo6` |
| Coil Raiden | 4 | 6 | `raiden` |
| '80 Declasse Impaler | 4 | 6 | `impaler6` |
| '20 Declasse Impaler | 4 | 5 | `meritlx` |
| '95 Declasse Impaler SZ | 4 | 6 | `impaler5` |
| '71 Declasse Parkland | 4 | 9 | `parkland` |
| Dinka Chavos XS | 4 | 5 | `chavosxs` |
| Dinka Sugoi | 4 | 4 | `sugoi` |
| Karin Asterope GZ | 4 | 5 | `asterope2` |
| '98 Karin Feroci | 4 | 4 | `feroci` |
| Karin Intruder | 4 | 4 | `intruder` |
| Obey Animus | 4 | 5 | `animus` |
| Obey Tailgater S | 4 | 4 | `tailgater2` |
| Ocelot Jugular | 4 | 5 | `jugular` |
| Schyster PMP 700 | 4 | 5 | `pmp700` |
| '85 Schyster Woodland | 4 | 6 | `woodland` |
| '61 Sirius Sungrazer | 2 | 6 | `sungrazer` |
| Vapid Lowline | 4 | 6 | `lowline` |
| '98 Vapid Stanier | 4 | 6 | `stanier` |
| Vapid Stanier G2 | 4 | 6 | `stanierg2` |
| '92 Willard Grouse | 4 | 4 | `grouse` |
| Willard Transient | 4 | 5 | `willard` |

</details>

<details>
<summary><b>Sports</b> (13)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| Benefactor Schafter V12 | 4 | 5 | `schafter3` |
| Bravado Banshee | 2 | 4 | `banshee` |
| '64 Declasse Mamba GT | 2 | 2 | `mambagt` |
| Emperor Sultan | 4 | 4 | `sultan` |
| Grotti Carbonizzare | 2 | 3 | `carbonizzare` |
| Invetero Coquette | 2 | 3 | `coquette` |
| Invetero Coquette D10 | 2 | 4 | `coquette4` |
| '88 Pfister Comet | 2 | 2 | `cometretro` |
| Pfister Comet S2 | 2 | 2 | `comet7` |
| Pfister Growler | 2 | 3 | `growler` |
| Pfister Neon | 4 | 5 | `neon` |
| Reynolds Kit Car | - | 2 | `wymankitcar` |
| '85 Ubermacht Sentinel | 2 | 3 | `sentinelclassic2` |

</details>

<details>
<summary><b>Supercars</b> (9)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| Granforma Zorrusso | 2 | 2 | `zorrusso` |
| '95 Grotti Cheetah | 2 | 2 | `cheetah2` |
| Grotti Itali RSX | 2 | 2 | `italirsx` |
| '96 Pegassi Infernus | 2 | 2 | `infernus2` |
| Pegassi Tempesta | 2 | 2 | `tempesta` |
| Pegassi Vitello | 2 | 2 | `vitello` |
| Piccia Furia | 2 | 2 | `furia` |
| Progen Emerus | 2 | 2 | `emerus` |
| Truffade Thrax | 2 | 2 | `thrax` |

</details>

<details>
<summary><b>Trucks</b> (8)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| Cartright Biff | 4 | 25 | `biff` |
| '97 Interstate Benson | - | 25 | `benson` |
| JoBuilt MB2-10 | - | 25 | `mb210` |
| JoBuilt Rubble | 4 | 25 | `rubble` |
| Maibatsu Iota | 4 | 14 | `iota` |
| Maibatsu Mule | 4 | 25 | `mule` |
| Tipper (Declasse D7700) | - | 25 | `tiptruck` |
| Vapid Guardian TX2 | 6 | 14 | `guardiantx2` |

</details>

<details>
<summary><b>Utility</b> (5)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| Brute Taco Van | - | 25 | `taco` |
| '32 Golfer | - | 1 | `golfcarthotrod` |
| '80 Interstate Yankee | - | 4 | `towtruck` |
| Maibatsu Caddy | - | 1 | `caddy` |
| '82 Maibatsu Caddy | - | 1 | `caddy2` |

</details>

<details>
<summary><b>Vans</b> (14)</summary>

| Vehicle | Vanilla | With the mod | Name in the .ini |
|---|---|---|---|
| Benefactor Spritz | 4 | 10 | `spritz` |
| Bravado Sojourn | 4 | 11 | `minivan` |
| '74 Bravado Youga | 10 | 25 | `youga2` |
| '79 Bravado Youga XL | 10 | 25 | `yougaxl` |
| Brute Boxville | 10 | 25 | `boxville` |
| '98 Declasse Burrito | 10 | 25 | `burrito` |
| Karin Vivanite | 6 | 11 | `vivanite` |
| '78 Osprey Journey | 10 | 10 | `journey` |
| Vapid Rumpo | 10 | 25 | `rumpo` |
| Vapid Shifter | 10 | 25 | `shifter` |
| Vapid Shuttle | 4 | 10 | `shuttle` |
| Vapid Speedo | 10 | 25 | `speedo` |
| '83 Willard Moocher | 10 | 10 | `moocher` |
| '95 Willard Trotter | 4 | 10 | `trotter` |

</details>

## If something breaks

Open an issue with the vehicle name and attach `RealisticTrunks.log` and `ViceHook.log` (or `vise.log` if you use VISE).

## Building

Requires Visual Studio with C++ and the `SDK` folder from the ViceHook release.

```bat
set VICEHOOK_SDK=C:\path\to\vicehook\SDK
build.bat
```

## License

[MIT](LICENSE). Bundles [MinHook](src/minhook/LICENSE.txt) (BSD-2-Clause). Not affiliated with Rockstar Games or Take-Two Interactive.
