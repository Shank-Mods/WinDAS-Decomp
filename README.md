# WinDAS decompilation

An unofficial, readable C++ reconstruction of Sony **WinDAS** (2002), the Windows service tool for adjusting Sony CRT
monitors and Sony-chassis rebadges over a serial link. It is made for interoperability and for keeping these monitors
serviceable.

**This project is not affiliated with or endorsed by Sony.** WinDAS and its names belong to their owners. Sony's
program, data files, dialogs and icons are not included: the build takes what it needs from your own copy.

## What is here

| Folder | Contents |
|---|---|
| `matching/src` | Source that compiles with Visual C++ 6 SP5 to the same machine code as the original |
| `src/core`, `src/ui` | Portable C++17 rebuild and a modern MFC interface |
| `tests`, `stubs`, `tools` | Tests with a simulated monitor, stand-in DLLs, file-format tools |
| `docs`, `layouts`, `NAMES.md` | Protocol, file formats, structures and the function map |
| `decomp`, `matching/frames` | Raw Ghidra output, kept for reference |

## Status

With the owner's exe present, `matching/src` links to a `windas.exe` with the same SHA-256 as the original
(`ed95aef64492e49ef7e24b596041217bc27cc4da8e1bfbad01fbbc4a562655e9`).

The build takes four things from that exe instead of from source: the Aladdin HASP dongle library, the dongle passwords,
the resources, and the link date. Comments and most names are reconstructions. Guesses are marked `UNSURE`.

The portable rebuild leaves out the dongle check. It has only been tested against a simulated monitor.

> **Warning:** writing wrong values can leave a monitor badly misadjusted. Back up its settings first. Use at your own risk.

## Building

You can read all of the source without WinDAS. To build it, you need your own copy: see **[BUILDING.md](BUILDING.md)**.
