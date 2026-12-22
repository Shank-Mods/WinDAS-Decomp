# Compiler and linker flags (Track A, part 2)

Source: `original/windas/windas.exe.bak`. Statistics come from `python -I matching/tools/flags_check.py`,
which reports per-TU counts using the TU map in `tu_map.md`. Excerpts come from
`python -I matching/tools/disasm.py <va> <n>`. The counts cover the 52 user TUs, 0x401000-0x44674a:
1137 functions, about 72k instructions.

## Bottom line

This is a **"Release" configuration with optimisation turned off**: release MFC DLL, release CRT DLL,
NDEBUG, C++ EH, and **/Od**. Every user TU looks the same, so there is no sign of per-file overrides.
/Od makes byte matching much easier. There is no register allocation, scheduling or inlining to
reproduce, so what is left is source shape (statement order, temporaries, types) and link layout.

Compiler: `cl.exe` 12.00 build **8966**, per the Rich header (`Utc12_CPP 8966 x54`). This build is usually
called VC6 SP5. UNSURE: check `cl` with no arguments on the install you get, which should print
"Version 12.00.8966".

## Most likely command lines (try in this order)

1. VC6 AppWizard Release settings, with "Optimizations: Disable (Debug)":
   ```
   cl /nologo /MD /W3 /GX /Od /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /FD /c
   (StdAfx.cpp: same with /Yc"stdafx.h")
   link /nologo /subsystem:windows /incremental:no /machine:I386 /out:windas.exe  <objs in tu_map order>  <HASP lib>
   ```
2. As 1 plus `/Zi /Fd"Release/"` (program database). The code bytes do not change, so the result is the same;
   the linker was not given /DEBUG because the exe has no debug directory.
3. Debug settings moved onto the release libraries:
   `cl /nologo /MD /W3 /Gm /GX /Zi /Od /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /FD /c`.
   This means the AppWizard Debug line with /MDd -> /MD, _DEBUG -> NDEBUG, and **/GZ removed**. /GZ is
   clearly absent (see below). Use this line if 1 leaves small differences in EH state numbering or
   temporaries. It should not, because /Gm, /Zi and /W3 do not change code.

Do **not** use /O1, /O2, /Ox, /Ob1, /Ob2, /Oi, /Oy, /Gy, /GF, /Gf, /GZ, /GR, /J, /Gr or /Gz.

## Flag-by-flag evidence

| flag | verdict | confidence | evidence |
|---|---|---|---|
| **/Od** (no optimisation) | yes | sure | `this` is spilled to the stack and reloaded before every use in 954 of 1127 framed functions; the rest take no `this`. 1141 store-then-immediate-reload pairs. No register-allocated locals: esi/edi show up only around `rep movsd` struct copies (60) and in try/catch saves. No function keeps `this` in esi (0 × `mov esi, ecx`). Loops use the /Od shape `jmp cond` / `inc` / `cond:`. Examples below (A, B). |
| /Ob0 (no inlining) | yes (implied by /Od) | sure | Header inlines are called, not inlined. CString `operator LPCTSTR` is a 16-byte COMDAT at 0x404940 (`mov eax,[ecx]` with /Od frame) called from dozens of sites. CString `operator==` at 0x406de0 calls `_mbscmp`. `CProgressCtrl::SetPos` is at 0x40b840. With /Ob1 these would be inlined and their COMDATs would vanish. |
| /Oy- (frame pointers) | yes | sure | 1120 of the 1137 user functions start `push ebp; mov ebp, esp`. The 17 exceptions are Ghidra-split try/catch tails such as 0x40452c (the other 20 frameless functions counted by flags_check.py are in the HASP library). |
| /Oi- (no intrinsics) | yes | sure | CRT string functions are always called: strcpy 164 call sites via thunk 0x449c6e, strcat 59, strlen 34, memcpy 18, strcmp 13, strncpy 49 (through the IAT), sprintf 51. No inline `rep movsb` / `repne scasb` sequences. `rep movsd` appears only for struct assignment, e.g. SetReg 0x40cd89 copying 9 dwords (excerpt C). |
| **/GX** (= /EHsc, C++ EH) | yes | sure | 306 functions have the EH prolog `push -1; push __ehhandler$...; mov eax, fs:[0]; push eax; mov fs:[0], esp` (e.g. 0x405edb, excerpt D). `__CxxFrameHandler` is imported, there are 17 inline catch blocks, and `.text$x` holds unwind funclets and FuncInfo tables. |
| /GZ (runtime stack checks) | no | sure | 0 `mov eax, 0xCCCCCCCC; rep stosd` local fills, 0 `cmp esi, esp` / `__chkesp` after calls. /GZ is on by default in VC6 Debug, so it was taken out (or this is the Release config). |
| /Gy (function-level linking) | no | sure | User functions are packed back to back with no alignment (e.g. 0x404950, 0x40497b, 0x40499f, 0x4049b0). Only inline and compiler-generated functions are 16-aligned with 0xCC fill, because those are always COMDATs. With /Gy every function would be a 16-aligned COMDAT. |
| /Gd (cdecl default) | yes | sure | Free functions return with `ret` and callers clean up, e.g. 0x401042 `push eax; call 0x401156; add esp, 4`. Static `CreateObject` (0x41cb00) uses plain `ret`. Members are `thiscall` (`ret N`). The few non-member `ret N` routines are MFC `PASCAL` (stdcall) inlines such as `CObject::operator delete` 0x406d40 (`ret 4`). |
| /Zp8 (default packing) | probably | likely | Struct padding is natural, e.g. `L_ChsBlock` has 2 pad bytes before a 4-aligned member at 0x012 and 0x1ea (layouts/data.h), so not /Zp1 or /Zp2. No struct member is a `double` (every `fld qword` reads a global or `.rdata` constant), so /Zp4 and /Zp8 give the same result here. Keep the default. |
| /J (unsigned char) | no | sure | 200 `movsx r32, byte ptr` vs 38 `movzx` (the movzx ones read BYTE buffers). Plain `char` locals are sign-extended: 0x401809 `mov [ebp-0x1e0], dl` then 0x40180f `movsx eax, byte ptr [ebp-0x1e0]`. |
| /GF, /Gf (string pooling) | no | sure | Literals sit in writable `.data`, not `.rdata`, and identical literals are not merged: "ASTRO SG  ERROR" appears separately at 0x45914c, 0x45915c, 0x45916c, ... |
| /GR (RTTI) | no | sure | The only `.?AV` type descriptor is `type_info` itself, from the CRT. The class vtables have no RTTI locator (docs/map.md). |
| /MD | yes | sure | Imports MSVCRT.dll (44 functions), with CRT startup from msvcrt.lib (`crtexe.obj`, `_initterm`, `__getmainargs`). Not msvcrtd. |
| _AFXDLL | yes | sure | MFC42.DLL imports 313 by ordinal, and mfcs42.lib `appmodul.obj` is present (0x44a020: `_WinMain@16`, `AfxInitialize(FALSE, 0x600)`). It is the release DLL, not MFC42D. |
| _MBCS | yes | sure | CString compare inlines call `_mbscmp` (0x406de0); MFC's `_tcscmp` maps to `_mbscmp` only under _MBCS. The DLL is MFC42.DLL, not MFC42U.DLL. `_setmbcp` comes from AfxInitialize. |
| NDEBUG (not _DEBUG) | yes | sure | Release MFC/CRT DLLs, no THIS_FILE / `__FILE__` strings, no ASSERT/TRACE strings. |
| /QIfist | no | sure | Float-to-int goes through `call __ftol` (thunk 0x449c40), e.g. 0x40116c `fld [eax+0x24]; fmul [0x44f6a8]; call 0x449c40`. |
| /Op, /fp | n/a | - | VC6 has no /fp. /Op cannot be seen under /Od because every FP value is spilled anyway. |
| /G3 /G4 /G5 /G6 /GB | not determinable | - | Scheduling and instruction-selection flags have no visible effect under /Od. Use the default (/GB). |
| /Ge, /Gs | default (/Gs4096) | likely | `_chkstk` (0x449db0) is called only by the 3 functions with frames over 4 KB (0x41cf98, 0x42b8f2, 0x4302e2), with `mov eax, N; call _chkstk`. |
| /Zi, /Gm, /W3, /FD | not determinable | - | They do not change code. PCH use is consistent with the Rich header, where StdAfx.obj is one of the 54 C++ objects. |
| /Yu"stdafx.h" | probably | likely | AppWizard default. The object count suggests StdAfx.cpp is present. |

### Linker

| option | verdict | evidence |
|---|---|---|
| /subsystem:windows, /machine:I386 | yes | PE header |
| /DEBUG | no | no debug directory |
| /INCREMENTAL | no | no incremental-link jump thunks (ILT); calls go straight to function bodies; functions are tightly packed |
| /FIXED (no relocations) | yes | no `.reloc` section (VC6 default for an EXE) |
| /OPT:REF | not determinable | All 160 COMDATs are referenced. The 233 unreferenced non-COMDAT functions are kept because nothing can strip them without /Gy. Either setting gives the same image. |
| library order | user objs, HASP lib, then default libs | HASP code follows the user objects; import thunks run TRANSDLL, QDMGEN32, MFC42, MSVCRT; CRT/MFC static objects come last (see tu_map.md) |
| linker version | 6.00 | PE optional header. The Rich header does not record the linker's own build. |

## Do different TUs use different flags?

No differences found. `flags_check.py` shows the same /Od fingerprint in all 52 TUs: EBP frames everywhere,
this-spill in every member function, store/reload pairs, no `leave`, no 0xCCCCCCCC, CRT calls not inlined.
That includes the ClassWizard wrapper files (msflexgrid.cpp, font.cpp, picture.cpp) and AppWizard's own files.

The only differently compiled code is the **HASP library** at 0x44674b-0x4494ab. It saves ebx/esi/edi in
every function whether used or not and exits through `leave` (e.g. 0x4467a4 ... 0x4467ec `pop edi; pop esi;
pop ebx; leave; ret`), and it contains hand-written asm (0x44674b pushes every register). It is not VC6 output.
Link it as a prebuilt library (Aladdin's), do not rebuild it.

## Excerpts

A. /Od: byte local stored, then reloaded; 16-bit loop counter kept in memory (`CNibbleCodec` 0x4050eb):
```
004050eb: push ebp / mov ebp, esp / sub esp, 0x118
004050f4: mov [ebp-0x118], ecx            ; this spilled
00405100: mov word ptr [ebp-0x108], 0     ; for (short i = 0; ...
00405109: jmp 0x40511d
0040510b: mov cx, [ebp-0x108] / add cx, 1 / mov [ebp-0x108], cx
0040511d: movsx edx, word ptr [ebp-0x108] / movsx eax, word ptr [ebp+0xc] / cmp edx, eax / jge ...
0040512f: mov dl, [ecx] / mov [ebp-0x110], dl / mov al, [ebp-0x110] / mov [ebp-0x114], al   ; dead copies kept
0040514c: movsx edx, byte ptr [ebp-0x114] / shl edx, 4                                    ; char is signed
```
B. /Od + /Ob0: inline member kept as a COMDAT with a full frame (0x404940, CString::operator LPCTSTR):
```
00404940: push ebp / mov ebp, esp / push ecx / mov [ebp-4], ecx / mov eax, [ebp-4] / mov eax, [eax] / mov esp, ebp / pop ebp / ret
```
C. Struct by-value copy as `rep movsd` (SetReg 0x40cd89; no memcpy call, no intrinsic involved):
```
0040cd8f: mov [ebp-4], ecx / mov eax, [ebp+8] / imul eax, eax, 0x24 / mov ecx, [ebp-4] / mov edi, [ecx+0x448]
0040cda1: add edi, eax / mov ecx, 9 / lea esi, [ebp+0xc] / rep movsd / pop edi / pop esi / mov esp, ebp / pop ebp / ret 0x28
```
D. /GX EH prolog with /Od state numbering (CConfigDlg ctor 0x405edb):
```
00405edb: push ebp / mov ebp, esp / push -1 / push 0x44a38e / mov eax, fs:[0] / push eax / mov fs:[0], esp
00405ef3: sub esp, 0x4c / mov [ebp-0x40], ecx / ... call CDialog::CDialog / mov dword ptr [ebp-4], 0
00405f17: call 0x406e80 (inline CComboBox ctor COMDAT) / mov byte ptr [ebp-4], 1 / ...
```
E. cdecl call with caller cleanup (AstroSg 0x401042): `push eax / call 0x401156 / add esp, 4`.

## Open questions

- Exact cl build vs. service pack: confirm that 12.00.8966 is the build you install.
- /Zp4 vs /Zp8 cannot be told apart from this binary (no double members); use the default.
- /G5 vs /G6 vs /GB cannot be seen at /Od. If a matching attempt shows small instruction-choice differences
  (unlikely at /Od), try /G6, the other VC6-era common choice.
