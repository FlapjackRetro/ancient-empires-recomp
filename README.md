# Ancient Empires — static recompilation

A static recompilation of the 1991 DOS game *Ancient Empires* (`AEPROG.EXE`)
into portable C, with a small PC/DOS/VGA runtime and an SDL2 front end, so it
builds and runs natively on **Windows** (and Linux/macOS) without DOSBox.

The game's code is not rewritten: every function in the original 16-bit
executable was lifted instruction by instruction into C, and the machine it
expected (DOS services, BIOS, VGA, PIT timer, PC speaker, keyboard) is
provided by the runtime in `src/recomp/`.

> **You need your own copy of the game.** This repository contains no game
> data and no original code. Copy `AEPROG.EXE`, `AE000.DAT`, `AE001.DAT`
> from your copy of Ancient Empires next to the program, or point at them with
> `--game-dir`. *Ancient Empires* is © 1990–1991 The Learning Company.

## What you need

| | |
|---|---|
| Windows 10 or 11, 64-bit | Linux and macOS build from the same tree; see [Linux and macOS](#linux-and-macos) |
| Visual Studio 2022 with "Desktop development with C++" | MSVC x64 and a Windows SDK. The IDE is not needed; Build Tools is enough |
| CMake 3.16 or newer | the one in VS 2022 works, but it is on `PATH` only inside a **Developer PowerShell** |
| SDL2 | the official development package (nothing to compile) or vcpkg; both below |
| the game files | `AEPROG.EXE`, `AE000.DAT`, `AE001.DAT` from your own copy. `AE.ICO` is not used |
| Python 3.10+ and a pcrecomp checkout | **only** to regenerate `src/recomp/gen/`; the checked-in C builds without them |

## Quick start (Windows)

Run these in a Developer PowerShell (Start menu → "Developer PowerShell for VS
2022"), from the repository root, with the game unpacked somewhere such as
`C:\Games\AncientEmpires`.

**1. Get SDL2.** Download the official development package and unpack it:

```
curl.exe -L -o SDL2-devel.zip https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-devel-2.32.10-VC.zip
Expand-Archive SDL2-devel.zip -DestinationPath C:\SDL2
```

Nothing is compiled: the package has the headers, the x64 and Win32 import
libraries, and `SDL2.dll`.

**2. Configure and build.** Quote the `-D` argument in PowerShell, or CMake
receives only `-DSDL2_DIR` and reports that SDL2 was not found:

```
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DSDL2_DIR=C:\SDL2\SDL2-2.32.10\cmake"
cmake --build build --config Release
```

The result is `build\Release\empires.exe`.

**3. Put SDL2 beside it.** The DLL is loaded at run time, not linked in:

```
copy C:\SDL2\SDL2-2.32.10\lib\x64\SDL2.dll build\Release\
```

**4. Run it**, pointing at the folder that holds the game files:

```
build\Release\empires.exe --game-dir C:\Games\AncientEmpires
```

Or copy `AEPROG.EXE`, `AE000.DAT` and `AE001.DAT` next to `empires.exe` and
start it with no arguments. No DOSBox, no installer, no admin rights: the
program reads and writes its own files in that folder.

## Check the build without a window

Worth doing once before plugging in a display, and after changing anything:

```
mkdir out
build\Release\empires.exe --game-dir C:\Games\AncientEmpires --headless --max-seconds 5 --frame-dir out
```

It exits 0 after five seconds and leaves `out\final.ppm`, a 640x400 PPM of
what was on screen (the title, in the first seconds). The folder has to exist
first — screenshots are written only where you point, not into a folder made
for you. Open it in any image viewer, or convert it with ImageMagick:
`magick out/final.ppm out/final.png`.
`--wav test.wav` captures the mixed audio instead of playing it, which is
useful on a machine with no sound card.

On Windows, run the three in-level File menu replays after building Release:

```powershell
.\tools\test_savequit.ps1 -GameDir ..\Empires
```

Each replay copies the game files into its own directory under
`out/test_savequit/`. It checks the chamber HUD and the confirmation dialog
before verifying that Return to Map Menu shows the map, Start New Game shows
Player Sign-In, or Exit and Save writes both player tables and exits. To run
one case, pass `-Action ReturnToMap`, `StartNewGame`, or `ExitAndSave`.
The default setup uses an existing player. If your sign-in flow differs,
use `-Keys` to supply the setup inputs that reach a chamber before 30 seconds.

Run `python tools/test_artifact.py --game-dir ../Empires` to replay artifact
piece selection in a Release build. The test stages a private copy of the DOS
files under `out/test_artifact/` and uses two File menu callbacks in that copy
to award the twelve pieces and open the puzzle. It checks pickup, movement and
placement against the rendered board. The run directory contains the frames
and log, including when the test fails.

## If it does not build or start

| Symptom | Cause and fix |
|---|---|
| `Could not find a package configuration file provided by "SDL2"` | `-DSDL2_DIR` must point at the `cmake` folder *inside* the SDL2 package, and the whole argument must be quoted in PowerShell |
| `cmake` is not recognised | use a Developer PowerShell, or call `...\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe` directly |
| "Could not start. Put AEPROG.EXE, AE000.DAT and AE001.DAT next to the program…" (and `Cannot load 'AEPROG.EXE'` on the console) | the three game files are not in `--game-dir` (default: the current directory), or have been renamed |
| "SDL2.dll was not found" on launch | step 3 was skipped; copy the DLL beside `empires.exe` |
| the window opens but the picture is wrong | only the VGA driver was lifted (VGA and EGA share it); the CGA, Tandy and Hercules code paths do not exist |

## Building with vcpkg (alternative to steps 1 and 3)

If you already use vcpkg it can supply SDL2 and place the DLL for you, but use
a **standalone** vcpkg: the one bundled inside Visual Studio is read-only and
has no classic mode, so `vcpkg install sdl2:x64-windows` there fails with
"This vcpkg distribution does not have a classic mode instance".

```
git clone https://github.com/microsoft/vcpkg C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat
C:\vcpkg\vcpkg.exe install sdl2:x64-windows
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
```

The vcpkg toolchain normally copies `SDL2.dll` beside the exe during the
build; if it is missing, copy it from
`C:\vcpkg\installed\x64-windows\bin\SDL2.dll`.

## Options

| Option | |
|---|---|
| `--game-dir <dir>` | folder with `AEPROG.EXE`, `AE000.DAT`, `AE001.DAT` (default: the current directory) |
| `--scale <n>` | window scale, default 2 (640x400) |
| `--fullscreen` | start fullscreen; `F11` toggles it later |
| `--adapter vga\|ega\|tandy\|cga` | the video hardware the game detects; VGA and EGA share the lifted driver, CGA and Tandy do not exist in it |
| `--headless` | no window and no audio (testing) |
| `--max-seconds <s>` | quit after s seconds (testing) |
| `--frame-dir <dir>` | write PPM screenshots (testing) |
| `--frame-every <n>` | ...every n changed frames (default 30) |
| `--keys "t=KEY,…"` | scripted keys, e.g. `2=ENTER,6=SPACE`; `t=SHOT` writes a screenshot at t seconds (testing) |
| `--wav <file>` | capture the mixed audio to a WAV (testing) |
| `--trace` | log DOS file access and unhandled services; a build with `-DEMPIRES_TRACE=ON` also records each function entered, and dumps the last 128 on a dispatch miss, at `--max-seconds`, or on a fatal signal (the signal handler is POSIX, so Linux/macOS only) |

## Linux and macOS

Linux, Debian/Ubuntu:

```
sudo apt install build-essential cmake libsdl2-dev
cmake -S . -B build
cmake --build build -j
build/empires --game-dir ~/AncientEmpires
```

macOS, with Homebrew: `brew install cmake sdl2`, then the same two `cmake`
commands. There SDL2 comes from the system prefix, so there is no DLL to copy.

## How it works

| Piece | Where |
|---|---|
| Function discovery | `tools/analyze_empires.py` (pcrecomp) + Ghidra's procedure list (`work/ghidra_functions.json`) + indirect-call targets found by running the game (`work/misses.txt`) |
| Lifter driver | `tools/lift_empires.py` — decodes, finds jump tables, lifts every function with pcrecomp's `lift16`, writes `src/recomp/gen/*.c` |
| Generated code | `src/recomp/gen/` (≈460 functions) — regenerated by the tool; checked in so the project builds without Python |
| CPU/memory model | `src/recomp/cpu.[ch]` (from pcrecomp) |
| DOS / BIOS / PIT / keyboard | `src/recomp/runtime.c` |
| EGA/VGA (planar, latches, write modes 0–3, DAC, CRTC, mode 13h/0Dh/0Eh/text) | `src/recomp/vga.c` |
| Window, input, audio output (PC speaker square wave + OPL2 mixed) | `src/platform_sdl.c` |
| AdLib / Sound Blaster FM (YM3812) on ports 0x388/0x389 | `src/opl.cpp` wrapping [ymfm](https://github.com/aaronsgiles/ymfm) (BSD-3, `third_party/ymfm/`) |

Two things about this particular game worth knowing:

* **The graphics driver is loaded at run time.** `AEPROG.EXE` reserves
  `cs:039C–0AFA` and the game decompresses a driver into it from `AE000.DAT`.
  Static recompilation can't see code that doesn't exist yet, so the loaded
  driver was captured from a running game (`work/overlay_vga.bin`) and lifted as a
  second code set; calls into that range go through `ovl_call()`, which checks
  that the driver in memory is the one that was lifted. VGA and EGA load the same
  driver. CGA/Tandy/Hercules code paths are not covered.
* Ordinary lifted calls push placeholder return addresses. The lifter handles
  the startup return through `cs:[0xE656]` and the game's MSC `setjmp` call
  at `0x4A0B`. That call saves the real return IP `0x4A0E` in the guest
  jump buffer at `DS:8BFE`. The matching `longjmp` restores the guest
  registers and stack, then resumes the active C game loop at the same point.

### Audio

The game detects an AdLib card by timing the YM3812's timers, then plays music
through it; otherwise it falls back to the PC speaker. Both are emulated and mixed:
the speaker from port 0x61 + PIT channel 2, the FM chip with ymfm. The chip timers
run on wall-clock time plus a small per-port-access bonus, because the recompiled
code reaches the timer-detection loop far faster than a real 286 would and would
otherwise conclude there is no card. `--wav out.wav` captures the mixed audio
without a sound device (handy for headless testing).

### Regenerating the C

Only needed when changing the lifter or the function list. It wants Python
3.10+, a pcrecomp checkout, and the game files in `original/` (git-ignored):

```
PCRECOMP_HOME=/path/to/pcrecomp python3 -I tools/lift_empires.py
tools/iterate.sh /path/to/game   # merge dispatch misses -> relift -> rebuild -> smoke run
```

On Windows, `tools\iterate.ps1` is one round of the same loop without a POSIX
shell: it collects `misses.txt` from wherever the game was last run (the
repository root, `out\`, `build\Release\`), merges it into `work/misses.txt`,
re-lifts and rebuilds — about ten seconds. Run the game, quit, run it again;
`-Run -GameDir ..\Empires` plays straight after the rebuild, from `out\`, so
the next round finds that session's misses.

The tool reads `work/functions.json` and `work/misses.txt` and rewrites
`src/recomp/gen/`, which is checked in so that building the project does not
need Python at all.

`pcrecomp` (https://github.com/sp00nznet/pcrecomp, MIT) supplies the x86-16
decoder, lifter and CPU runtime this project is built on.

## Status

Runs from the title and intro through the sign-in flow into gameplay; rough
edges remain. Please report screens that look wrong.

## License

The code in this repository (tools, runtime, platform layer) is MIT-licensed —
see `LICENSE`. pcrecomp is © sp00nz, MIT. The game itself is not included and
remains the property of its copyright holder.
