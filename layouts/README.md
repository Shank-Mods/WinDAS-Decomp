# Original memory layouts

Exact in-memory layouts of the original's classes and structs, as windas.exe (MSVC6, 32-bit) uses them.
These are for a future byte-matching rebuild with Visual C++ 6.0, and they also document the portable rebuild.
They are **not** the portable rebuild's own classes (those use std:: types and may differ).

## Files
One header per area, so agents don't collide: `layouts/<area>.h` (ecs, data, prc, sg, app, dlgpreset, dlgdata, ui).
Each must compile on its own as C++ (both 32- and 64-bit: no real pointers, see below):
`g++ -std=c++17 -fsyntax-only layouts/<area>.h`.

## Format
```cpp
#pragma once
#include "layout_common.h"

// CEcsPort — vtable 0x4506a0, ctor 0x40d96f, size 0x218 (from operator new / calloc arg at <addr>)  [sure]
// Base: CSerialPort (0x000..0x007)
struct L_CEcsPort {
    /*0x000*/ ptr32   vtbl;          // [sure] set in ctor 0x40d96f
    /*0x004*/ u32     hPort;         // [sure] HANDLE from CreateFileA (CSerialPort)
    /*0x008*/ ptr32   cmdTable;      // [sure] calloc(0x40, 0x98)
    /*0x00c*/ u8      unk_00c[0x8];  // [unknown] not seen used
    /*0x014*/ u8      sendBuf[0x100];// [sure] Transact builds packets here
    ...
    /*0x214*/ s32     cmdCount;      // [sure] LoadCommands 0x40e740
};
LAYOUT_SIZE(L_CEcsPort, 0x218);
LAYOUT_OFFSET(L_CEcsPort, cmdCount, 0x214);
```
Rules:
- Name structs `L_<OriginalClassName>`. Use MFC member names where the base is an MFC class (e.g. CDialog base is
  opaque: `u8 base_CDialog[0x60];` with the size from MFC 4.2, and say how you know the size).
- Every field: offset comment, fixed-width type from layout_common.h, name, `[sure|likely|guess|unknown]`, and the
  evidence (function address that reads or writes it). Gaps are `u8 unk_<off>[n]` and are fine.
- Give the total size whenever it can be read from `operator new(n)` / `calloc` / a stack frame, plus LAYOUT_OFFSET
  checks for the important fields.
- Also record: vtable address, ctor/dtor addresses, and the vtable slot list (slot -> function address/name) for
  classes with virtuals.
- Global data: `layouts/globals.h` is owned by the app area (addresses of g_* variables, types, sizes).
