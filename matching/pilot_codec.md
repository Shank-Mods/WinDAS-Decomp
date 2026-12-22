# Matching source: Codec.cpp (last unassigned TU)

Same method, compiler (MSVC 14.44 x86 + MFC14, pilot flags) and scoring as `pilot.md`.
Build: `tools/pilot_build.ps1 -Tu Codec` (or `tools/build_all.ps1`). Compare:
`python -I tools/pilot_compare.py src/Codec.cpp [obj]`.

## Codec

| TU | file | class | range | functions written | compiled |
|---|---|---|---|---|---|
| #4 | `src/Codec.cpp` / `Codec.h` | CNibbleCodec (vt 0x44f6c0) | 0x4050c0-0x4052df | 4 (+1 COMDAT) | ok |

`CNibbleCodec` was declared by the data-TU agent inside `Chassis.h`. The declaration now lives in
`Codec.h`, and `Chassis.h` includes it (`#include "Codec.h"` replaces the guarded stand-in block). The
member names `Encode` / `Decode` are kept because 8 TUs call them (Chassis, ComType, Customer,
MiconVer, ModelSelDb, ModelSelDisp, ModelSelDlg, PassKey). All of those still compile.

What the code does: `Encode(pBuf, nLen)` and `Decode(pBuf, nLen)` have byte-identical bodies. Each
swaps the two nibbles of the first `nLen` bytes into a 256-byte local buffer, NUL-terminates it at
`[nLen]`, and `strcpy`s the result back over `pBuf`. A nibble swap is its own inverse, so the two names
only record the caller's intent. The class has no data members and the methods never read `this`.
The mdlsel.* text fields are stored this way on disk.

### Per-function table

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x4050c0 | 23 | CNibbleCodec() | ok | 71.9 | 100 | DIFF | `this` slot / padding | - |
| 0x4050d7 | 20 | ~CNibbleCodec | ok | 100 | 100 | **MATCH** | | - |
| 0x4050eb | 225 | Encode | ok | 7.6 | 91.1 | DIFF | frame 0x118 vs 0x114 and slot order (CV #1); loop counter init `mov word [x],0` vs `xor r,r; mov [x],r` (CV #16) | CV |
| 0x4051cc | 225 | Decode | ok | 7.6 | 91.1 | DIFF | same as Encode | CV |
| 0x4052b0 | 46 | scalar deleting dtor | n/a | | | | compiler-generated COMDAT, tag only | |

The byte score is low because MSVC14 packs the three `char` locals and the `short` counter more
tightly (frame 0x114 instead of 0x118). This moves `szWork` from `[ebp-0x104]` to `[ebp-0x114]`, and
with it every displacement in the loop. Shape is 91.1% for that reason alone. The normalized diff
(`--diff=0x4050eb`) has only three hunks: `sub esp`, the zero store, and the `szWork` base
displacement. None of them is a source difference.

### UNSURE items (in the source)

- Class, method and file names are ours. There is no RTTI and no string in this TU.
- `szWork[256]` is sized from the frame (0x100 bytes between `[ebp-0x104]` and `[ebp-0x4]`). With
  `nLen >= 256` the original overflows this buffer as well.
- Inside the loop, the original might have written `chB = chA = *p++;` instead of three statements.
  Under /Od the instruction order is the same either way, as far as is known. Check this with VC6.
