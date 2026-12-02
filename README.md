# Need for Speed: Hot Pursuit 2 — 64-bit (`aarch64`) / TrimUI Brick & PortMaster Port

An unofficial native **64-bit ARM (`aarch64`)** port of the PlayStation 2 version of **Need for Speed: Hot Pursuit 2** (2002) for **TrimUI Brick (Spruce OS)** and other 64-bit Linux handhelds, forked from [manuelpllull/NFSHP2-R36S](https://github.com/manuelpllull/NFSHP2-R36S) (which builds on the PS2 decompilation and New 3DS port by [Octoblimp](https://github.com/Octoblimp) & contributors).

It is the PS2 game itself, not an emulator or a remake: the code was reverse-engineered function-by-function from the retail PS2 disc and reimplemented in C. It runs from your own disc's assets. Every PS2 release is supported: **USA (`SLUS-20362`)**, **Europe (`SLES-50731` v1.00 / v2.00)**, **Asia (`SLPM-65181`)**, and **Korea (`SLPM-67527`)** (see [docs/releases.md](docs/releases.md)).

> **No game files are included in this repository or its releases.** You must supply your own legally obtained PlayStation 2 disc image (`.iso`).

---

## Why This `aarch64` Fork Exists

Upstream `NFSHP2-R36S` ships a 32-bit `armhf` binary because the PS2 engine overlays C structs directly onto raw disc chunks with 32-bit pointer layouts. Devices like the **TrimUI Brick running Spruce OS** are strictly 64-bit `aarch64` (64-bit PowerVR Rogue GE8300 GLES/EGL drivers only, `DEVICE_HAS_ARMHF=N`) and cannot run 32-bit `armhf` GLES binaries.

This fork completes the 64-bit disc-struct conversion (`uint32_t` pointer slots via `p32_of`/`p32_ptr`, 8-byte `bNode32` lists, unconditional layout assertions, 64-bit `fopen64`/`open64` `sdmc:/` path wrapping, 64-bit slot pool sizing, and `mali` SDL2 window fallback) so the port runs natively on 64-bit `aarch64` handhelds while keeping all game allocations below 4 GB via `lowheap.c`.

---

## Tested Hardware & Systems

- **TrimUI Brick (Allwinner A133P, PowerVR Rogue GE8300, 1024×768 4:3, stickless)** running **Spruce OS** (`aarch64`, PortMaster) — **tested & working**.
- **Any 64-bit `aarch64` PortMaster handheld** with SDL2 and OpenGL ES 2.0 / 3.0 (glibc ≥ 2.27).
- **32-bit `armhf` handhelds** (R36S, RK3326, Allwinner H700, etc.) and **New Nintendo 3DS** remain supported from the same codebase.

---

## Installation Guide (TrimUI Brick / Spruce OS & 64-bit PortMaster)

### Prerequisites
- A **TrimUI Brick** running **Spruce OS** (with PortMaster installed) or another `aarch64` PortMaster device.
- Your own PlayStation 2 **Need for Speed: Hot Pursuit 2** `.iso` image (USA `SLUS-20362`, Europe `SLES-50731` v1.00/v2.00, Asia `SLPM-65181`, or Korea `SLPM-67527`).
- At least **3 GB** of free space on your SD card (or **6 GB** temporarily if extracting the `.iso` directly on the device).

### Step 1 — Install the Port Package
1. Download **`nfshp2-aarch64.zip`** from the [Releases](../../releases) page.
2. Extract it directly into your SD card's Ports folder:
   - **TrimUI Brick (Spruce OS):** `/Roms/PORTS/`
   - **Other PortMaster CFWs:** `/roms/ports/` or `/ports/`
3. Verify you have:
   ```text
   Roms/PORTS/
   ├── NFSHP2.sh
   └── nfshp2/
       ├── nfshp2.aarch64
       ├── nfshp2.cfg
       ├── port.json
       ├── cover.jpg
       ├── screenshot.jpg
       ├── tools/
       └── gamedata/
   ```
   *(Optional boxart for Spruce OS: convert `nfshp2/cover.jpg` to PNG and place it at `Roms/PORTS/Imgs/NFSHP2.png`, or open the PortMaster app on the Brick to refresh port images.)*

### Step 2 — Add Your Own Game Assets (Choose Method A or Method B)

#### Method A: Automatic On-Device Extraction from `.iso` (Easiest)
1. Copy your PS2 `.iso` file into:
   ```text
   Roms/PORTS/nfshp2/gamedata/your_disc.iso
   ```
2. Launch **NFSHP2** from your **Ports** menu.
3. On first launch, the included native `aarch64` unpacker (`tools/nfshp2-unpack` + `nfshp2_install.py`) automatically extracts `ZDIR.BIN`/`ZZDATA.BIN`, decompresses all 30 tracks, and builds the 25 sound banks into `gamedata/NFSHP2/` (progress is logged to `nfshp2/patchlog.txt`).
4. Once the game boots to the language/title screen, you can safely delete the `.iso` file from `gamedata/` to reclaim ~3 GB.

#### Method B: Pre-Extract on PC (Fastest — ~25 seconds)
If you'd rather not copy the `.iso` to the SD card or wait for on-device extraction:
1. Clone this repository (Python 3.8+ required), and extract `ZDIR.BIN` and `ZZDATA.BIN` from the disc's `NFSHP2/` folder into `PS2 Files/Full Game/` (keep `PAL.TAG` if your disc has it).
2. Run from the repository root:
   ```bash
   python3 tools/zdir_extract.py --retail --decompress
   python3 tools/audio_pack.py extracted-retail/SOUND extracted-retail/SOUND
   python3 tools/make_card.py card
   ```
   *(Or on Linux with the `nfshp2-unpack` binary, run `python3 r36s/installer/nfshp2_install.py /path/to/disc.iso ./gamedata`.)*
3. Copy the resulting **`NFSHP2/`** folder onto your SD card at:
   ```text
   Roms/PORTS/nfshp2/gamedata/NFSHP2/
   ```
   Confirm `Roms/PORTS/nfshp2/gamedata/NFSHP2/GLOBAL/GLOBALB.BUN` exists.
4. Launch **NFSHP2** from **Ports** — it boots straight into the game!

---

## Features

- **Full PS2 Experience:** Hot Pursuit and World Racing modes, Quick Race, You're The Cop, Championship, Ultimate Racer, the career events, police chases with helicopter pursuit, replays, the complete EA TRAX jukebox, every licensed car and track, and the original PS2 cheat codes.
- **Native Single-Screen 640×480 Framing:** Fills the TrimUI Brick's 1024×768 4:3 display cleanly with original PS2 camera FOV, HUD layouts, and dynamic minimap/tachometer anchoring across 4:3, 3:2, and 16:9 screens.
- **High-Performance GLES Renderer:** Citro3D/Citro2D graphics commands translated to OpenGL ES 2.0 / 3.0 with a background GL worker thread (`glthread`), persistent VBO caching, opaque instancing, and shader caching (`nfshp2_programs.bin`).
- **Stickless Handheld Friendly (TrimUI Brick):** D-pad works out of the box for both menu navigation and steering in races, with instant `Select + R1` D-pad/stick swap, `Select + L1` FPS overlay, and `Select + Start` (hold 1s) clean exit.

---

## Troubleshooting (TrimUI Brick / Spruce OS)

- **Logs:** Every launch writes `Roms/PORTS/nfshp2/log.txt`. If a crash occurs, a stack trace is also saved to `Roms/PORTS/nfshp2/gamedata/nfshp2_stderr.txt`.
- **Performance / Graphics Presets:** In-game **Options → Display** lets you switch **Graphics** (`Full` / `Fast` / `Fastest`) and **Smoke** (`Full` / `Less` / `Least`).
- **Face Button Layout:** If A/B or X/Y feel swapped, toggle **Options → Controller → Face buttons** (`Standard` vs `Swap A/B & X/Y`) or check Spruce OS's Ports Controller Mode (`X360` recommended).
- **GL Thread Fallback:** If you ever encounter a GPU driver hiccup, uncomment `NFSHP2_GLTHREAD=0` in `Roms/PORTS/nfshp2/nfshp2.cfg`.

---

## Controls

### In a Race

| Handheld Button | Racer Action | You're The Cop Action |
| --- | --- | --- |
| Left Analog Stick / D-Pad Left & Right | Steer | Steer |
| B (Bottom button) | Accelerate | Accelerate |
| Y (Left button) | Brake & Reverse | Brake & Reverse |
| A (Right button) | Horn | Change Target |
| X (Top button) | Change Camera | Change Camera |
| L1 | Look Back | Call Roadblock |
| R1 | Handbrake | Call Helicopter |
| L2 | Shift Down (Manual) / Zone Freeze (Auto) | Nitro |
| R2 | Shift Up (Manual) / Zone Preview (Auto) | Shift Up |
| Right Analog Stick Up / Down | Accelerate / Brake | Accelerate / Brake |
| D-Pad Up | Change HUD Mode | Change HUD Mode |
| Start | Pause | Pause |

### In-Game Shortcuts

| Combination | Action |
| --- | --- |
| **Select + Start** *(hold 1 sec)* | Clean exit to frontend / PortMaster |
| **Select + L1** *(or L3 / R3)* | Toggle FPS & Performance Monitor Overlay |
| **Select + R1** | Toggle D-Pad and Left Analog Stick Swap |
| **Select + R2** | Cycle Graphics Preset (0 = Full, 1 = Fast, 2 = Fastest) |

### In the Menus

- **D-Pad / Left Stick:** Navigate options
- **B (Bottom):** Select / Confirm
- **Y (Left):** Back / Cancel (or **A / Right** depending on device mapping)
- **X (Top):** View Help / Controller diagram

---

## Settings (`nfshp2.cfg`)

You can customize the port by creating or editing `ports/nfshp2/nfshp2.cfg` with one `KEY=value` per line:

| Option | Values | Default | Description |
| --- | --- | --- | --- |
| `NFSHP2_SHOW_FPS` | `0` or `1` | `0` | Enable FPS & hardware performance overlay at launch |
| `NFSHP2_QUALITY` | `0`, `1`, `2` | `0` | Graphics preset (`0` = Full, `1` = Fast, `2` = Fastest with 75% render scale) |
| `NFSHP2_ASPECT` | `0` or `1` | `1` | `1` stretches view to screen edges; `0` forces pillarboxed 4:3 PS2 ratio |
| `NFSHP2_DPAD_STICK` | `0` or `1` | `0` | Launch with D-Pad and Left Analog Stick steering swapped |
| `NFSHP2_GLYPHS` | `ps2`, `xbox`, `nintendo` | `nintendo` | Button prompt glyph style on screen |
| `NFSHP2_REGION` | `NTSC` | unset | Turns the language choice off: English, with no language screen at start and no Languages item in Options. Every release has the choice by default |
| `NFSHP2_RENDER_SCALE` | `0.25` to `1.0` | `1.0` | Render target scale factor (e.g. `0.75` for 75% internal resolution) |

---

## Cheat Codes

Enter these 8-button sequences on the Main Menu to unlock bonus cars, tracks, and picture modes:

### Picture Modes & Bonus Events

| Unlock | Key Sequence (Nintendo Handheld Layout) |
| --- | --- |
| Motion Blur Mode | L2, L1, R1, Y, R1, R1, R1, L1 |
| Black & White Mode | R1, L1, D-Pad Left, B, D-Pad Left, D-Pad Left, D-Pad Left, L1 |
| Heavy Fog Mode | B, Y, D-Pad Right, R2, D-Pad Right, D-Pad Right, D-Pad Right, Y |
| R/C Car Mode | D-Pad Right, B, L1, R1, L1, L1, L1, B |
| Video Mode | L1, R1, D-Pad Right, Y, D-Pad Right, D-Pad Right, D-Pad Right, R1 |
| Chrome Cars | L2, R2, D-Pad Left, Y, D-Pad Left, D-Pad Left, D-Pad Left, R2 |
| Championship Bonus Event | L1, Y, R2, R2, R2, R1, L1, Y |
| Ultimate Racer Bonus Event | D-Pad Right, Y, D-Pad Left, D-Pad Left, D-Pad Left, R2, D-Pad Right, Y |

### Cars

| Unlock | Key Sequence |
| --- | --- |
| McLaren F1 | B, L1, B, L1, R1, D-Pad Left, R1, D-Pad Left |
| McLaren F1 LM | Y, L1, Y, L1, B, D-Pad Right, B, D-Pad Right |
| Mercedes CLK-GTR | R2, R1, R2, R1, D-Pad Left, B, D-Pad Left, B |
| Chevrolet Corvette Z06 | D-Pad Left, R2, D-Pad Left, R2, L1, R1, L1, R1 |
| Ferrari F50 | L1, B, L1, B, D-Pad Right, L2, D-Pad Right, L2 |
| Lamborghini Diablo 6.0 VT | D-Pad Right, R2, D-Pad Right, R2, R1, L1, R1, L1 |
| Lamborghini Murcielago | R1, L2, R1, L2, L1, D-Pad Right, L1, D-Pad Right |
| Porsche Carrera GT | D-Pad Left, D-Pad Right, D-Pad Left, D-Pad Right, R1, R2, R1, R2 |
| Aston Martin V12 Vanquish | R2, D-Pad Right, R2, D-Pad Right, B, D-Pad Left, B, D-Pad Left |
| BMW Z8 | Y, D-Pad Right, Y, D-Pad Right, R2, B, R2, B |
| Ferrari 360 Spider | R2, Y, R2, Y, B, L2, B, L2 |
| Ferrari 550 Barchetta | L1, Y, L1, Y, D-Pad Right, R1, D-Pad Right, R1 |
| HSV Coupe GTS | L1, L2, L1, L2, R1, B, R1, B |
| Ford TS50 | D-Pad Right, D-Pad Left, D-Pad Right, D-Pad Left, R2, Y, R2, Y |
| Lotus Elise | B, R2, B, R2, D-Pad Left, Y, D-Pad Left, Y |
| Mercedes CL55 AMG | L1, D-Pad Right, L1, D-Pad Right, L2, Y, L2, Y |

---

## Building from Source

### R36S, TrimUI Brick & Linux Handhelds (`aarch64` / `armhf`)

The build is automated inside Docker:

```bash
# 1. Build the Debian 10 cross-compilation image (once)
docker build -t nfshp2-r36s-build -f r36s/Dockerfile r36s

# 2. Build 64-bit ARM binary (TrimUI Brick / Spruce OS / 64-bit PortMaster)
ARCH=aarch64 sh r36s/build.sh

# 3. Build static aarch64 unpacker for on-device .iso extraction
ARCH=aarch64 sh r36s/installer/unpack/build.sh

# 4. Package into a game-data-free PortMaster zip
ARCH=aarch64 sh r36s/package.sh
```

The resulting package is output to `r36s/build/portmaster/nfshp2-aarch64.zip`.

For 32-bit `armhf` devices (R36S / RK3326 / H700), build using `r36s/Dockerfile.armhf` and omit `ARCH=aarch64`:

```bash
sh r36s/build.sh
sh r36s/installer/unpack/build.sh
sh r36s/package.sh
```

### New Nintendo 3DS

Requires devkitPro with `DEVKITARM`:

```powershell
& .\tools\build_cia.ps1
```

Generates `3DS Files/NFSHP2-3DS.3dsx` and `NFSHP2-3DS.cia`.

---

## Project Structure

- `r36s/` -- R36S / Linux handheld compatibility layer (`r36s/compat`), GL worker thread, PortMaster launcher (`NFSHP2.sh`), ISO installer, and Dockerfiles.
- `3DS Files/` -- Source code of the reverse-engineered game engine in C.
- `tools/` -- Extraction and conversion tools (`zdir_extract.py`, `audio_pack.py`, `make_card.py`).
- `docs/` -- Architecture documentation, R36S optimization backlog, and reverse-engineered file format specs.
- `HANDOFF.md` -- Detailed session-by-session engineering changelog.

---

## Credits & Acknowledgements

- **Electronic Arts & EA Black Box:** Original creators of Need for Speed: Hot Pursuit 2.
- **Octoblimp & Contributors:** Complete PS2 game decompilation and New Nintendo 3DS port.
- **Manuel Peña Llull ([@manuelpllull](https://github.com/manuelpllull)):** R36S / Linux handheld port, GLES rendering layer, GL threading, single-screen framing, PortMaster integration, and engine audio fixes.
- **AI Pairing:** Developed in collaboration with Claude Opus 5.5 and Antigravity (Google DeepMind).

---

## License

This project is licensed under the **GNU General Public License v3.0** (`LICENSE`).  
*Need for Speed* and *Need for Speed: Hot Pursuit 2* are registered trademarks of Electronic Arts Inc. This fan-made open-source port is not affiliated with, authorized, or endorsed by Electronic Arts. No copyrighted assets or proprietary binaries are included.
