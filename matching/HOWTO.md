# How to byte-match one function (Track C scaffolding)

The comparison tools run without VC6. The VC6 compiler (cl 12.00.8966, VC6 SP5, see `flags.md`) is
now set up, see below. Run Python as `python -I` from the repo root `R`. Never modify or run
`original/windas/windas.exe.bak`.

## Building with VC6 SP5 (works since 2026-12-22)

The toolchain is `C:\VC6SP5` (VC98 + MSDev98/Bin of the installed VC6, SP5 files on top). The SP5 GUI setup
fails on this Windows 10 machine, so its compiler part was applied by hand: `C:\SP5\vc98\*` over VC98, and
`os\system\msvcep.dll` copied to `VC98\Bin\C2.DLL` (the .inf maps it: `msvcep.dll<c2.dll>`).
Versions: cl.exe 12.00.**8804**, c1xx 8964, c2 **8966**. The 8966 in the Rich header is the back end (c2),
so `cl` itself never prints 8966.

```
python -I matching/tools/build_vc6.py            # all TUs -> matching/build/obj (about 2 s)
python -I matching/tools/score_vc6.py --write    # strict score + reloc check, updates matching.csv
python -I matching/tools/score_vc6.py --list near   # or diff, bad, untagged
```

## VC6 matching rules (session 6, all verified with the SP5 compiler)

Loop: edit `matching/src/<TU>.cpp`, then
```
python -I matching/tools/build_vc6.py --tu <TU> --tag <you>   # private staging folder, <1 s
python -I matching/tools/score_vc6.py --tu <TU>               # what does not match yet
python -I matching/tools/fdiff.py <TU> 0x<addr> 2             # readable diff: - original, + ours
python -I matching/tools/slots.py <TU> 0x<addr>               # locals: our slot vs original slot
python -I matching/tools/autoslot.py --tu <TU>                # renames locals so the slots match (run LAST)
```
1. **Locals are laid out by a hash of their NAME**, not by declaration order (rule in slots.py). Fix the
   code shape first (length and instructions), then let autoslot.py do the slots, then tidy odd names with
   `slots.py --names <lo> <hi>` (readable names only; keep the bucket).
2. Same bucket: the last declared local is first. Outer scope, then nested scopes, then `$T` temporaries.
   A `for (int i...)` variable belongs to the enclosing scope in VC6. Two loops in one function that share
   a slot share one variable; different slots mean different variables or different scopes.
3. An unreferenced local still gets a slot under /Od (tested), so a frame that is too small can mean a leftover
   unused local, an extra temporary, or a larger array/struct than the fields that are written.
4. `cmp a,b / jg` against our `cmp / jl` is operand order: write `b < a` instead of `a > b`, or swap the branches.
5. Each `switch` stores its value in its own temporary, and the order of the case tests/bodies is source order.
6. A `jmp` straight to the loop increment or switch exit is `continue;` / `if {...; break; }`; an else chain jumps to its own end first.
7. `if (c) continue;` is a short jump over a `jmp`; one long conditional jump means the body is wrapped in `if (!c) {...}`.
8. For a `short x`, `x = x + 2` uses 32-bit `add eax`; `x += 2` uses 16-bit `add ax`.
9. Locals declared directly under `case` labels share the switch body scope. Same-bucket locals can be swapped by declaration order.
10. Scratch registers rotate eax, ecx, edx: a shift by one from some point on means an earlier statement used one (e.g. an empty `if (*f()) {}`).
11. `return;` at the end of a try block emits its own destructor calls. `call [IAT]` needs __declspec(dllimport). `x / -1` is `cdq; and edx,0; ... neg`.

## What exists

| Path | What it is | Regenerate with |
|---|---|---|
| `targets/<addr>_<name>.bin` / `.mask` | original bytes of each function's emitted unit / ignore mask (1 = relocation or absolute address) | `tools/make_targets.py` |
| `targets/index.csv` | span (start/end), Ghidra body size, tail bytes, masked count per function | same |
| `targets/delink/obj/<addr>_<name>.obj` | the original function, delinked into a relocatable COFF object (ghidra-delinker-extension) | `tools/ghidra/run_delink.ps1` |
| `targets/delink_tu/obj/<TU>.obj` | the same per translation unit (tu_map.csv), for objdiff | `run_delink.ps1` with a `--by-tu` list |
| `targets/delink/relocs.tsv` | every relocation the delinker synthesized in .text/.rdata/.data (25,648) | `run_delink.ps1` |
| `matching.csv` | one row per function to match: addr, name, size, class, tu, rebuilt_portable, match_status, notes | `tools/update_status.py` |
| `objdiff.json` | objdiff project: one unit per TU, target = delinked TU obj, base = `build/obj/<TU>.obj` | `tools/make_objdiff.py` |
| `msgmaps_ordered.md` | all 23 AFX_MSGMAPs, 152 entries, in original order, with macro/message/code/id/sig/handler | `tools/order_facts.py` |
| `vtables_ordered.md` | all 61 vtables slot by slot | same |
| `eh_tables.md` | all 306 C++ EH FuncInfos: maxState, unwind map + action funclets, try blocks + catch types | same |
| `original.res` | the original .rsrc as a binary .res (60 resources) that VC6's link.exe accepts directly | `tools/res_roundtrip.py` |

`targets/` is gitignored (derived from the original; long paths). Rebuild it with:
```
python -I matching/tools/make_targets.py --delink-list %TEMP%\funcs.txt
powershell -File matching\tools\ghidra\run_delink.ps1 -List %TEMP%\funcs.txt -Out <R>\matching\targets\delink
python -I matching/tools/make_targets.py --delink-list %TEMP%\tus.txt --by-tu
powershell -File matching\tools\ghidra\run_delink.ps1 -List %TEMP%\tus.txt -Out <R>\matching\targets\delink_tu
python -I matching/tools/make_targets.py        # .bin/.mask; uses delink/relocs.tsv if it is there
```
`make_targets.py` works without the delinker as well (capstone-only masks). `run_delink.ps1` copies
`ghidra/project` to %TEMP% and deletes the copy afterwards, so the repo's project is never touched.

## Matching one function, end to end

1. **Pick** a row in `matching.csv` (`match_status` todo). Small leaf functions in a TU you are
   already working in are the easiest. `tu` tells you which source file it belongs to, and
   `tu_map.csv` gives its position in that file. Functions must appear in the TU in address order,
   because VC6 emits functions in source order.
2. **Gather facts**: the raw decompile `decomp/raw/<addr>_*.c`; the portable rebuild under `src/`
   (grep `Original: 0x<addr>`) for meaning; `prototypes.h` (exact signature and calling
   convention); `frames/<addr>_*.txt` (stack-frame layout: local order and sizes decide the
   `[ebp-x]` offsets); `../layouts/*.h` (member offsets); `data_map.csv` (globals and strings).
   For a class: its vtable in `vtables_ordered.md` (declare virtuals in that order) and, for
   dialogs, its message map in `msgmaps_ordered.md` (keep entries in that order). If the function
   has EH, check `eh_tables.md`: maxState = number of destructible objects or try states, and the
   unwind map order = construction order.
3. **Write** the function in `matching/src_match/<TU>.cpp` (VC6-compatible C++, MFC 4.2 headers).
   Write it as a programmer in 2002 would have, not as a modern rewrite.
4. **Compile** with the VC6 flags from `flags.md` (currently `/nologo /MD /W3 /GX /Od /D WIN32 /D NDEBUG
   /D _WINDOWS /D _AFXDLL /D _MBCS /c`), output to `matching/build/obj/<TU>.obj`.
5. **Compare**:
   ```
   python -I matching/tools/compare.py matching/build/obj/<TU>.obj 0x<addr>
   ```
   This prints byte match %, instruction similarity, the first differing instruction with
   side-by-side disassembly (target left, candidate right, `>>` marks the difference; candidate
   relocations are annotated with their symbol), and a verdict MATCH / NEAR / DIFF (exit 0 only for
   MATCH). `--all` lists every difference, `--list` shows the .obj's function symbols, and `--sym`
   picks the candidate symbol when the undecorated name is ambiguous (overloads, or a name that
   differs from names.tsv).
6. **Iterate** on source shape until the verdict is MATCH: statement order, temporaries, signed or
   unsigned types, `if`/`switch` shape, local declaration order (frame offsets).
7. **Record** the result:
   `python -I matching/tools/update_status.py --check matching/build/obj/<TU>.obj 0x<addr>`
   runs compare and sets `match_status` (MATCH -> matched, NEAR -> near, DIFF -> wip). You can also
   set it directly with `--set 0x<addr> matched "note"`. `--summary` prints progress by bytes.

### What compare.py compares

- **Target span** = function start up to the next function, with trailing int3 padding dropped. It
  includes catch blocks, code Ghidra split off as a separate "function" (`mlib.SPLIT_TAILS`) and
  switch jump/index tables. It excludes the C++ EH unwind funclets and the `__ehhandler` stubs:
  VC6 emits those into `.text$x`, which the linker placed at 0x44a1a0 and later. They are checked
  through `eh_tables.md`.
- **Candidate span** = the function's symbol up to the next function symbol in the same section.
  EH helper symbols (`__ehhandler$`, `__unwindfunclet$`, `$L` labels) and delinker pseudo-symbols
  (`Catch_`, `LAB_`) are skipped, so the span lines up with the target's.
- **Masks**: a byte is ignored if it is covered by a relocation in the candidate .obj, or by the
  target mask. The target mask combines delinker relocations (PC-relative ones inside the span
  dropped) with a capstone scan: rel32 calls/jumps leaving the span, imm32/disp32 values that are
  image addresses, and jump-table entries. The original has no base relocations (/FIXED), so these
  are the only sources. The masks were cross-checked against the delinked objects: 1121 of 1122
  per-function objects and every per-TU function that could be resolved by name (1113, the rest
  are only naming mismatches) give MATCH against their own .bin. That is the expected self-consistency.
- **Tested** with MSVC 14.44 (`tools/msvc/msvc_x86.bat`): a /O2 member function with a switch jump
  table, built into a fake target with `compare.py <obj> --make-target <out>`, gives 100% / MATCH.
  Changing one constant (`^= 7` -> `^= 9`) gives NEAR and points at the `xor esi, 7` / `xor esi, 9`
  line. An /Od /GX function with two destructible locals matches itself. Changing `n*2` to `n*4`
  is pinpointed (`shl edx,1` / `shl edx,2`) even though the code length changes.

## objdiff

objdiff (open source, github.com/encounter/objdiff) shows a live, symbol-aware diff of two COFF
objects. To install it, download `objdiff-windows-x86_64.exe` from the GitHub releases page (one
self-contained exe, nothing to install). It is not downloaded here.

1. Run objdiff, then File > Project > open `matching/` (it reads `objdiff.json`).
2. Each unit is a TU: target = `targets/delink_tu/obj/<TU>.obj` (the original), base =
   `build/obj/<TU>.obj` (your compile). `build_base` is false: compile with VC6 yourself (step 4).
   objdiff reloads on `watch_patterns` changes.
3. Symbol names differ: the delinked objects use Ghidra names (`CSerialPort::WriteByte`, plus
   `_<addr>` for 6 same-name overloads and `_ord<N>` for overloaded MFC42 imports), while VC6
   objects use decorated names (`?WriteByte@CSerialPort@@QAEHE@Z`). Pair them by hand in objdiff
   (click the target symbol, then "map to" the base symbol; objdiff keeps the mapping in the unit's
   `symbol_mappings`). Alternatively, once `prototypes.h` gives decorated names, rename the functions
   in the temp Ghidra copy inside `DelinkWindas.java` before exporting, and objdiff pairs them
   automatically.
4. Use `compare.py` as the authoritative verdict: its target span follows the original layout
   exactly. A few delinked objects lay out non-contiguous Ghidra bodies differently, for example
   0x42a2d3 FindServiceKeyFile2, whose catch block Ghidra carved out.

## Delinker notes

- The extension is ghidra-delinker-extension v0.9.3 for Ghidra 12.2, unzipped into
  `%USERPROFILE%\tools\ghidra-settings\ghidra\ghidra_12.2_PUBLIC\Extensions\ghidra-delinker-extension`.
  Headless use needs no GUI plugin activation: the script schedules the "Relocation table
  synthesizer" analyzer itself and then calls the "COFF relocatable object" exporter.
- `DelinkWindas.java` gives overloaded MFC42 imports a unique name with the ordinal
  (`CString::CString_ord537`), because otherwise the exporter rejects them as duplicate symbols.
  It does the same for same-name program functions (`_<addr>`).
- List format: `<addr>\t<outname>` per function, or `@<obj>\t<addr|start-end>,...` per group. The
  `--by-tu` list uses `start-end` spans for matchable functions, so jump tables are included.

## Linking (done: byte-identical since 2026-12-22)

    python -I matching/tools/build_vc6.py --tag _link
    copy C:\VC6SP5\work_link\obj\_stdafx_link.obj matching\build\obj\_stdafx.obj
    python -I matching/tools/link_vc6.py          (prints both SHA-256 hashes and IDENTICAL)
    python -I matching/tools/exe_diff.py          (per-section differences, if any)

- **The linker's result depends on Windows.** link.exe sorts the import table with qsort from MSVCRT.dll, and ties come out
  differently with Windows 10's version. link_vc6.py makes `link_p.exe`, a private copy that loads the SP5 CD's 6.00.8797
  MSVCRT as MSVCR6.dll. Nothing in Windows or Program Files changes.
- **Global order in an object file:** uninitialised globals come out in reverse declaration order, `= 0`/`= NULL` ones in
  declaration order. Address order in .bss therefore tells you the declaration order.
- **Rich header:** counts objects per tool, so it shows which linker made each import library, and that the source called
  `itoa` (an OLDNAMES alias object) rather than `_itoa`.
- **The function score masks call targets.** Only the exe comparison proves them.

### Earlier plan (kept for reference)


- Link order = `tu_map.csv` `tu_index` order. The HASP library object(s) (0x4467a4..0x449c74) and
  the CRT/MFC startup objects come after the user TUs. See `tu_map.md`.
- Resources: `src/ui/windas.rc` compiles with rc.exe (MSVC 14.44) to the same data as the original
  for 48 of 60 resources. Only the RT_ICON numbering differs: rc numbers icon images in .rc order,
  and the original's order was the Japanese icons first (IDI_ICON149, IDI_ICON151), then
  IDR_MAINFRAME, then IDR_WINDASTYPE. With the four ICON statements reordered that way (tested on a
  copy), all 60 resources are identical (type/name/language/bytes). This needs a fix in
  `tools/make_rc.py` (owned by the UI agent). Until then, or if VC6's rc behaves differently, link
  `matching/original.res` directly (`python -I matching/tools/res_roundtrip.py compare <x.res>` checks
  any .res). Whether the .rsrc *section layout* matches also depends on VC6's cvtres; check that
  once VC6 is available.
- `msgmaps_ordered.md`, `vtables_ordered.md` and `eh_tables.md` are the .rdata layouts that the
  source must reproduce: entry/slot/state order is fixed by declaration order in the source.
