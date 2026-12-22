# Matching-source pilot: ECS stack (TU #5, #13, #14, #15)

Goal: write C++ for WinDAS (MSVC6 SP5 / MFC 4.2, /Od) that compiles to the original bytes once
VC6 is available. This pilot covers 4 of about 54 TUs, so the conventions and tools can be
reused for the rest. We have no VC6 yet, so each TU is checked with MSVC 14.44 x86 + MFC14
(same /Od flags), and the results are scored so that differences caused by the compiler
version can be told apart from source differences.

| TU | file | class | range | functions written | compiled |
|---|---|---|---|---|---|
| #5  | `src/Comm.cpp` / `Comm.h` | CSerialPort | 0x4052e0-0x40552f | 7 (+1 COMDAT) | ok |
| #13 | `src/Ecs.cpp` / `Ecs.h` | CEcsMonitor | 0x40b870-0x40be9f | 10 (+1 COMDAT) | ok |
| #14 | `src/EcsDevice.cpp` / `EcsDevice.h` | CEcsBus | 0x40bea0-0x40d92f | 38 (+1 COMDAT) | ok |
| #15 | `src/EcsFormat.cpp` / `EcsFormat.h` | CEcsPort (+ 3 globals) | 0x40d930-0x40eb0f | 24 (+4 `$E` static-init, +1 COMDAT) | ok |

In total: 79 hand-written functions, all of them compile and are compared. There are also 8
compiler-generated functions (4 scalar deleting dtors, `$E1..$E4`). These have tags but no source.

## Approach

1. Disassemble each TU's range with annotations (`tools/pilot_disasm.py`). Annotations cover
   calls, strings, globals, frame slots, EH states and vtable slots.
2. Rebuild the source from the disassembly, working from these inputs:
   - layouts/ecs.h (member offsets);
   - vtables_ordered.md (virtual order);
   - prototypes.csv (calling convention, arg count);
   - frames/*.txt (local slots and sizes);
   - eh_tables.md (maxState, which constrains how many destructible locals exist and where);
   - data_map.csv (.bss/.data order);
   - the string pool order.
3. Compile with `tools/pilot_build.ps1` (MSVC 14.44 x86, `/Od /Ob0 /Oy- /GX /MD /D_AFXDLL
   /D_MBCS /Zc:wchar_t- /Zc:forScope- /GS- /sdl-` plus the shims in stdafx.h).
4. Compare per function with `tools/pilot_compare.py`. It reports three scores:
   - **bytes %** and **insn %** come from `compare.py` (raw similarity).
   - **shape %** is the similarity of normalized instruction sequences. The normalization:
     - removes padding and `nop`;
     - maps all `[ebp-N]` slots to one token, all branch/call targets to one token, all
       registers to one token, and masks relocated immediates;
     - folds the known MSVC6 to MSVC14 idiom rewrites (`xor r,r; mov r8,[m]` = `movzx`,
       `and ch,0xdf` = `and eax,0xffffdfff`, the cmp after a single-bit `and`).

     A shape of 100% means the same statements, in the same order, with the same operand
     kinds. Whatever is left is either a source difference or a codegen idiom we have not
     folded yet.
5. Read the remaining shape diffs (`--diff=0x<addr>`) and sort each one into **SRC**
   (source must change) or **CV** (compiler version; cannot be fixed with MSVC14).

## Results

| metric | min | median | mean | max |
|---|---|---|---|---|
| bytes % | 6.6 | 62.5 | 57.5 | 100.0 |
| insn % | 13.0 | 63.4 | 62.2 | 100.0 |
| **shape %** | 72.7 | **100.0** | 96.4 | 100.0 |

- 45 of 79 functions have shape 100%. 70 of 79 have shape 90% or more.
- 2 are byte-exact MATCH under MSVC14 (IsLogging, GetType). 8 are NEAR.
- Every remaining shape gap I inspected is CV. The list of known CV patterns is below.
  - No SRC difference is still open.
  - One source fix came out of the pilot: Transact's argA/argB parameters are `int`, not
    `BYTE`. Callers zero-extend before the push (`mov eax,[m]; and eax,0xff`), but for a real
    BYTE parameter they push after an 8-bit load. Making this change raised the shape of
    WriteRegRaw and ReadRegRaw by about 1.5 points each.

Low raw byte scores do not mean the source is wrong. Here is what drives them, from largest
effect to smallest:
- local slot assignment (all `[ebp-x]` displacements shift);
- where `this` is spilled;
- the import-call form (`call [__imp_]` vs the MFC42 thunk `call rel32`);
- int3 padding;
- EH funclets.

### Per-function table

`SRC?` column: **CV** = compiler-version only, judged from the normalized diff. **-** = shape 100%,
so whatever is left is slot, register or encoding difference only (also CV).

#### TU #5 Comm.cpp (CSerialPort)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x4052e0 | 23 | CSerialPort() | ok | 71.9 | 100 | DIFF | `this` slot, padding | - |
| 0x4052f7 | 145 | CSerialPort(int) | ok | 57.5 | 100 | DIFF | slot order, `call [__imp_CreateFileA]` form | - |
| 0x405388 | 33 | ~CSerialPort | ok | 85.3 | 100 | NEAR | import form | - |
| 0x4053a9 | 175 | Configure | ok | 86.9 | 100 | DIFF | slot order | - |
| 0x405458 | 65 | ReadByte | ok | 71.3 | 100 | DIFF | slot order, import form | - |
| 0x405499 | 65 | WriteByte | ok | 76.3 | 100 | DIFF | slot order, import form | - |
| 0x4054da | 34 | Purge | ok | 62.5 | 100 | DIFF | import form | - |

#### TU #13 Ecs.cpp (CEcsMonitor)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x40b870 | 37 | CEcsMonitor(int) | ok | 77.1 | 100 | DIFF | slot | - |
| 0x40b895 | 31 | CEcsMonitor() | ok | 96.9 | 100 | NEAR | | - |
| 0x40b8b4 | 28 | ~CEcsMonitor | ok | 82.8 | 100 | NEAR | | - |
| 0x40b8d0 | 435 | ReadReg | ok | 31.7 | 98.4 | DIFF | struct copy: `mov ecx,N` scheduled before/after the source load (x2) | CV |
| 0x40ba83 | 438 | WriteReg | ok | 31.1 | 98.4 | DIFF | same as ReadReg | CV |
| 0x40bc39 | 321 | ReadRegDirectH | ok | 22.4 | 97.0 | DIFF | struct-copy order (x3) | CV |
| 0x40bd7a | 25 | GetRegPtr | ok | 78.1 | 100 | DIFF | | - |
| 0x40bd93 | 94 | SetFileName(CString) | ok | 67.7 | 94.3 | DIFF | VC6 spills the arg-copy pointer to an extra frame slot (`sub esp,0xc` vs 8) | CV |
| 0x40bdf1 | 106 | LoadFile(CString) | ok | 58.0 | 95.1 | DIFF | same extra arg-copy spill slot | CV |
| 0x40be5b | 19 | GetRegCount | ok | 59.4 | 100 | DIFF | | - |

#### TU #14 EcsDevice.cpp (CEcsBus)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x40bea0 | 270 | CEcsBus(int) | ok | 38.5 | 93.8 | DIFF | VC6 sets vptr after member ctors; `m_nBlockStart[0]` gets an `imul r,r,0` index form | CV |
| 0x40bfae | 252 | CEcsBus() | ok | 28.2 | 84.4 | DIFF | VC6 keeps an EH frame (state for `m_strPath`) although the body only calls calloc; MSVC14 drops it | CV |
| 0x40c0aa | 163 | ~CEcsBus | ok | 34.4 | 88.3 | DIFF | same EH frame in the dtor (free is nothrow for MSVC14) | CV |
| 0x40c14d | 115 | ClearCache | ok | 89.8 | 100 | DIFF | | - |
| 0x40c1c0 | 1143 | WriteRegRaw | ok | 8.9 | 93.4 | DIFF | BYTE fields read as `mov dword; and 0xff` vs `movzx byte`; `imul r,r,0` for `[0]`; `test` dropped | CV |
| 0x40c637 | 1111 | ReadRegRaw | ok | 9.7 | 94.7 | DIFF | same | CV |
| 0x40ca8e | 763 | ReadRegDirect | ok | 7.2 | 90.5 | DIFF | same; also one extra push/pop of a callee-saved register | CV |
| 0x40cd89 | 44 | SetReg | ok | 25.0 | 91.9 | DIFF | struct copy: `rep movsd` vs unrolled `mov` sequence | CV |
| 0x40cdb5 | 47 | GetReg | ok | 25.0 | 92.3 | DIFF | same | CV |
| 0x40cde4 | 30 | GetRegPtr | ok | 31.3 | 72.7 | DIFF | `imul r,[mem],0x24` (MSVC14) vs `mov; imul r,r,0x24`; `add r,[m]` folding | CV |
| 0x40ce02 | 44 | SetGroup | ok | 91.7 | 100 | NEAR | | - |
| 0x40ce2e | 47 | GetGroup | ok | 97.9 | 100 | NEAR | | - |
| 0x40ce5d | 53 | SetBlock | ok | 82.8 | 100 | DIFF | | - |
| 0x40ce92 | 58 | GetBlock | ok | 90.6 | 100 | DIFF | | - |
| 0x40cecc | 30 | GetBlockPtr | ok | 62.5 | 87.0 | DIFF | same imul-memory folding as GetRegPtr | CV |
| 0x40ceea | 44 | SetAux | ok | 25.0 | 91.9 | DIFF | struct copy idiom | CV |
| 0x40cf16 | 47 | GetAux | ok | 25.0 | 92.3 | DIFF | struct copy idiom | CV |
| 0x40cf45 | 30 | GetAuxPtr | ok | 31.3 | 72.7 | DIFF | imul folding | CV |
| 0x40cf63 | 25 | SetRegCount | ok | 78.1 | 100 | DIFF | | - |
| 0x40cf7c | 20 | GetRegCount | ok | 62.5 | 100 | DIFF | | - |
| 0x40cf90 | 25 | SetGroupCount | ok | 78.1 | 100 | DIFF | | - |
| 0x40cfa9 | 20 | GetGroupCount | ok | 62.5 | 100 | DIFF | | - |
| 0x40cfbd | 25 | SetBlockCount | ok | 78.1 | 100 | DIFF | | - |
| 0x40cfd6 | 20 | GetBlockCount | ok | 62.5 | 100 | DIFF | | - |
| 0x40cfea | 25 | SetAuxCount | ok | 78.1 | 100 | DIFF | | - |
| 0x40d003 | 20 | GetAuxCount | ok | 62.5 | 100 | DIFF | | - |
| 0x40d017 | 103 | BuildBlockIndex | ok | 58.9 | 100 | DIFF | slot order | - |
| 0x40d07e | 26 | GetBlockStart | ok | 81.3 | 100 | DIFF | | - |
| 0x40d098 | 516 | LoadTables | ok | 9.2 | 92.8 | DIFF | CFile::Read vtable offset (MFC14 vtable differs: extra `mov r,[r+0x40]`); imul folding | CV |
| 0x40d29c | 521 | SaveTables | ok | 20.4 | 92.8 | DIFF | CFile::Write vtable offset; imul folding | CV |
| 0x40d4a5 | 84 | SetFileName | ok | 65.6 | 100 | DIFF | | - |
| 0x40d4f9 | 281 | SaveFile | ok | 46.1 | 97.6 | DIFF | EH unwind `nop`; CFile ctor/Open import form | CV |
| 0x40d612 | 187 | LoadFile | ok | 52.4 | 98.1 | DIFF | same | CV |
| 0x40d6cd | 197 | ClampToRange | ok | 6.6 | 89.3 | DIFF | imul folding (x4) | CV |
| 0x40d792 | 73 | GetRegName | ok | 80.0 | 100 | DIFF | | - |
| 0x40d7db | 59 | GetRegPtrByCode | ok | 84.4 | 100 | DIFF | | - |
| 0x40d816 | 110 | GetRegMax | ok | 79.5 | 95.0 | DIFF | `rep movsd` setup order; `short` return loaded 16-bit vs movsx | CV |
| 0x40d884 | 110 | GetRegMin | ok | 79.5 | 95.0 | DIFF | same | CV |

#### TU #15 EcsFormat.cpp (CEcsPort)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x40d96f | 151 | CEcsPort(int) | ok | 81.9 | 100 | NEAR | | - |
| 0x40da06 | 66 | CEcsPort() | ok | 82.5 | 100 | DIFF | | - |
| 0x40da48 | 106 | ~CEcsPort | ok | 66.0 | 96.4 | DIFF | VC6 records EH state 0 / -1 around the body; MSVC14 does not | CV |
| 0x40dab2 | 1486 | Transact | ok | 14.1 | 98.6 | DIFF | `short` checksum math is 16-bit in VC6; `mov [x],0` vs `xor r,r; mov [x],r` | CV |
| 0x40e080 | 336 | CheckReply1 | ok | 26.5 | 100 | DIFF | slot order | - |
| 0x40e1d0 | 501 | CheckReply2 | ok | 20.3 | 93.3 | DIFF | `pReply[0]`/`[2]` emitted as `imul r,1,0` / `shl`; 16-bit short; cmp after `and 0xff` | CV |
| 0x40e3c5 | 37 | SendPacket | ok | 68.8 | 100 | DIFF | | - |
| 0x40e3ea | 323 | RecvPacket | ok | 29.0 | 84.9 | DIFF | `buf[0]`/`buf[1]` constant-index forms (`imul r,r,0`, `shl r,0`); `mov [m],0xff` via register | CV |
| 0x40e52d | 326 | SendPacketRaw | ok | 40.0 | 91.2 | DIFF | same constant-index idiom | CV |
| 0x40e673 | 174 | ShortPacketGet | ok | 64.2 | 100 | DIFF | | - |
| 0x40e721 | 31 | ReportError | ok | 96.9 | 100 | NEAR | | - |
| 0x40e740 | 243 | LoadCommands | ok | 15.6 | 89.2 | DIFF | CFile::Read vtable offset; imul folding | CV |
| 0x40e833 | 245 | SaveCommands | ok | 30.9 | 89.3 | DIFF | CFile::Write vtable offset; imul folding | CV |
| 0x40e928 | 34 | GetBuffers | ok | 70.8 | 100 | DIFF | | - |
| 0x40e94a | 44 | SetCommand | ok | 27.1 | 91.9 | DIFF | struct copy idiom | CV |
| 0x40e976 | 47 | GetCommand | ok | 27.1 | 92.3 | DIFF | imul folding; struct copy | CV |
| 0x40e9a5 | 25 | SetCommandCount | ok | 78.1 | 100 | DIFF | | - |
| 0x40e9be | 20 | GetCommandCount | ok | 62.5 | 100 | DIFF | | - |
| 0x40e9d2 | 16 | IsLogging | ok | 100 | 100 | **MATCH** | | - |
| 0x40e9e2 | 21 | SetLogging | ok | 65.6 | 100 | DIFF | | - |
| 0x40e9f7 | 150 | OpenLog | ok | 65.0 | 100 | DIFF | slot order, import form | - |
| 0x40ea8d | 31 | CloseLog | ok | 96.9 | 100 | NEAR | | - |
| 0x40eaac | 21 | SetType | ok | 65.6 | 100 | DIFF | | - |
| 0x40eac1 | 16 | GetType | ok | 100 | 100 | **MATCH** | | - |

Not compared (compiler-generated, tagged in comments only):
- `$E1..$E4` at 0x40d930/0x40d93f/0x40d94e/0x40d960 (from `CFile g_ecsLogFile;`);
- the scalar deleting dtors at 0x405500, 0x40be70, 0x40d900, 0x40eae0.

Raw tables can be regenerated with `python -I matching/tools/pilot_compare.py matching/src/<TU>.cpp --md`.

## Known MSVC6 to MSVC14 codegen differences (CV list)

Only VC6 can fix these. Do not change source to chase them under MSVC14.

| # | VC6 (target) | MSVC14 | folded in shape? |
|---|---|---|---|
| 1 | local slots in an order not yet understood; `this` at the lowest slot | different slot order; `this` at [ebp-4]/[ebp-8] | yes |
| 2 | `xor r,r; mov r8,[m]` to zero-extend | `movzx` | yes |
| 3 | `and ch,0xdf` for `& ~0x2000` | `and eax,0xffffdfff` | yes |
| 4 | `and r,1; cmp r,1`-style tests are kept | cmp dropped after single-bit `and` | yes |
| 5 | MFC42 calls through `call rel32` thunks | `call [__imp_...]` | yes (target token) |
| 6 | no padding between functions | int3 padding, `nop` after an EH dtor call | yes |
| 7 | `short` arithmetic in 16 bits (`add cx,ax`) | promoted to 32 bits (`movsx`) | no |
| 8 | `a[0]` = `[r]`, `a[1]` = `[r+1]` | `imul r,1,0` / `shl r,0` index forms (/Od) | no |
| 9 | `mov r,[m]; imul r,r,K` and `mov r,[m]; add r,r` | `imul r,[m],K` and `add r,[m]` (memory operand) | no |
| 10 | BYTE member read as `mov r32,[m]; and r,0xff` | `movzx r,byte [m]` | partly |
| 11 | struct copy: `mov ecx,N; lea esi; lea edi; rep movsd` in that order | `mov ecx,N` scheduled first / differs | no |
| 12 | ctors/dtors of classes with CString members keep an EH frame even when the body only calls CRT functions | EH frame dropped (calloc/free treated as nothrow) | no |
| 13 | dtor body bracketed by EH state 0 / -1 stores | omitted | no |
| 14 | MFC 4.2 CFile vtable: Read +0x3c, Write +0x40 | MFC14 vtable differs (extra indirect load in the shape) | no |
| 15 | virtual dtor emitted in source order | MSVC14 may emit it at the end of .text$ | n/a (per-symbol compare) |
| 16 | `mov dword [m],0` | `xor r,r; mov [m],r` for some zero stores | no |
| 17 | forwarding a by-value CString to a base: the copy pointer is spilled to its own frame slot | kept in a register | no |

Rows 7 to 17 explain all of the remaining shape loss in the table.

## Conventions for the remaining TUs

Files and layout
- One `<Name>.cpp` + `<Name>.h` per TU in `matching/src/`. Every .cpp starts with `#include
  "stdafx.h"` and then its own header.
- The include chain follows inheritance (Ecs.h -> EcsDevice.h -> EcsFormat.h -> Comm.h).
- Use the AppWizard guard `AFX_<NAME>_H__WINDAS__INCLUDED_` plus `#if _MSC_VER > 1000 #pragma once`.
- `stdafx.h` holds the VC6 AppWizard includes (afxwin/afxext/afxdisp/afxdtctl/afxcmn). It also
  holds every MSVC14-only shim inside `#if _MSC_VER > 1200`, so VC6 sees the same text as
  2002 did.
- VC6/MFC 4.2 idioms only: CString, CFile, BOOL, DWORD, BYTE; `calloc/free/strcpy`; no `std::`,
  no `bool`, no `nullptr`, no `for (int i...)` scoping tricks (VC6 for-scope).
- Keep Japanese text out of comments (VC6 can mis-lex DBCS bytes). Write Shift-JIS strings
  as `"\x82\xb1..."` escapes and put an English translation in the comment above.

Tags and comments
- Put `// Original: 0x<addr> <size>` on the line just above each definition, with functions
  in original address order. Extra notes go after the size, e.g. `(no callers)`.
- Compiler-generated functions (scalar deleting dtors, `$E` init/atexit functions) get a
  comment-only tag at their address position: `// Original: 0x40d900 46 X::`scalar deleting destructor' (...)`.
- Every local carries `// [ebp-0x..]` with its target slot, and frame temporaries are listed
  in a comment. This is the key VC6 input (see "Local order").
- Use `// UNSURE:` for every guess (names, array sizes, odd-looking original logic that we
  reproduce, such as ReadRegDirect comparing against the write triple).
- Member declarations carry `/*0xOFF*/` comments taken from layouts/*.h.

Types and expressions (read from the asm)
- Byte loaded with movsx means `char`. With `and 0xff` or `xor`+8-bit load it means `BYTE`.
  A 16-bit op means `short`.
- A parameter that callers zero-extend before pushing is `int`, even when the value comes
  from a BYTE field.
- A function writing through a hidden pointer and returning it is a struct return by value
  (`ECS_REG GetReg(int)`). `reg = GetReg(i);` produces the temp + `rep movsd` copy, and the
  temp's frame slot is listed in comments.
- A large `push`ed block is a struct passed by value (`SetReg(int, ECS_REG)`).
- A by-value CString parameter: the callee destroys it (EH state 0 at entry) and the caller
  copy-constructs it.

EH reasoning (/GX)
- maxState from eh_tables.md = the number of destructible objects alive at once (CString,
  CFile). POD temporaries add no state.
- A CString declared mid-function (e.g. after a loop) shows up as the first state store after
  its ctor call. Declare it at that point in the source, as ReadReg/WriteReg do.
- In ctors, a member or base with a dtor gets a state once the body calls anything VC6
  considers able to throw. VC6 counts `calloc` (MSVC14 does not; CV #12).

Globals
- Globals are defined in the .cpp of the TU whose address range their initializers ($E
  functions) or first use fall in. Definition order = .bss/.data order (data_map.csv).
- 4-byte holes in .bss show alignment of a following 8-byte object (e.g. CFile after a BOOL).
- A global with a ctor/dtor produces `$E1` (ctor call), `$E2` (atexit registration), and the
  matching destructor thunks. For `CFile g_ecsLogFile;` that is 4 small functions at the TU's
  start.

## Tools (all under matching/tools/, Python with `-I`)

- `pilot_disasm.py <TU-name | 0xaddr...>`: annotated disassembly of a TU range (frame slots,
  strings, globals, call targets with names).
- `pilot_build.ps1 [-Tu Name]`: compiles `src/<TU>.cpp` to `src/obj/<TU>.obj` with the flags
  above, through `tools/msvc/msvc_x86.bat`. The D9035/D9036 warnings (/GX, /Zc:forScope-
  deprecated) are expected.
- `pilot_compare.py src/<TU>.cpp [obj] [--md] [--diff=0x<addr>]`:
  - Reads the `// Original:` tags, finds the obj symbol (simple demangler; overloads matched by
    arity), and runs `compare.py --sym`.
  - Adds the shape score.
  - `--diff=` prints the normalized unified diff (target vs candidate).

## Local order (open question)

Neither "declaration order" nor "first-use order" explains all target frames. Example: in
ReadReg, the CString constructed after the loop sits between `group` and `i`. VC6 /Od may
assign slots from a hash of the symbol table or from name order. Until VC6 is available, every
local is commented with its target slot, and declarations follow first use.

## What to try first once VC6 SP5 is available

1. Build these 4 TUs with VC6 SP5 using the same .cpp files and the `cl /c /MD /GX /Od /D_AFXDLL
   /D_MBCS` flags from flags.md (+ the original `/Yu"stdafx.h"` PCH setup if flags.md lists it).
   Then run `pilot_compare.py` without the shape normalization (bytes %). Expect the CV
   rows 2-17 to go away.
2. Solve local slot order on small functions first:
   - BuildBlockIndex (4 locals) and GetRegMax (4 locals + 1 temp).
   - Permute declaration order, then try renaming locals, to see whether VC6 sorts by
     declaration, by name or by hash.
   - Then apply the rule to ReadReg/WriteReg (the mid-function CString) and to the big
     functions (Transact, WriteRegRaw, ReadRegRaw).
3. Check function order inside the TU. Confirm VC6 emits the virtual dtor in source position
   and the scalar deleting dtor COMDAT where the target has it. If the COMDAT lands elsewhere,
   check `/Gy` in flags.md.
4. Check `short` math (Transact, CheckReply2 checksum): the 16-bit forms should appear with the
   current `short` declarations. If they do not, try `unsigned short`/`WORD`.
5. Check the .bss layout of EcsFormat's globals (`g_bEcsLogging`, hole, `g_ecsLogFile`,
   `g_nEcsType`) and the `$E1..$E4` bodies.
6. Check the guesses marked `// UNSURE:` that affect the frame:
   - array sizes (`szBuf[5]` in LoadTables/SaveTables, `byReply[0x20]` in WriteRegRaw);
   - the member-vs-free split of ReadReg/WriteReg/ReadRegDirectH (decorated names only).
