# Matching source: data / model-selection TUs (second batch after pilot.md)

Same method, compiler (MSVC 14.44 x86 + MFC14, pilot flags) and scoring as `pilot.md`.
Build: `tools/pilot_build_data.ps1` (a copy of `pilot_build.ps1`; its default `-Tu` lists the
TUs below). Compare: `python -I tools/pilot_compare.py src/<TU>.cpp`.

| TU | file | class | functions written | compiled |
|---|---|---|---|---|
| #2  | `src/Chassis.cpp` / `.h` | CMdlSelCya (+ CNibbleCodec decl) | 5 (+2 COMDAT) | ok |
| #3  | `src/ChsData.cpp` / `.h` | CChsData | 9 (+1) | ok |
| #6  | `src/ComType.cpp` / `.h` | CMdlSelCmm | 5 (+1) | ok |
| #10 | `src/Customer.cpp` / `.h` | CMdlSelCus | 5 (+1) | ok |
| #22 | `src/Help.cpp` / `.h` | CHelpTextFile | 4 (+6) | ok |
| #26 | `src/MdlData.cpp` / `.h` | CMdlData | 8 (+ SelectTiming inline in .h, +1) | ok |
| #29 | `src/MiconVer.cpp` / `.h` | CMdlSelMai | 5 (+1) | ok |
| #31 | `src/ModelSelDb.cpp` / `.h` | CModelDb | 5 (+1) | ok |
| #32 | `src/ModelSelDisp.cpp` / `.h` | CModelDisplayTable | 4 (+1) | ok |
| #35 | `src/PassKey.cpp` / `.h` | CServiceKey | 3 (+1) | ok |
| #41 | `src/Release.cpp` / `.h` | CReleaseFile | 7 (+6) | ok |
| #46 | `src/StdData.cpp` / `.h` | CStdData | 12 (+1) | ok |

Not done (budget): Service.cpp, Message.cpp.

## Results

72 hand-written functions, all compile and are compared (13 byte-exact MATCH).

| metric | min | median | max |
|---|---|---|---|
| bytes % | 5.8 | 52.9 | 100.0 |
| **shape %** | 58.5 | **98.0** | 100.0 |

10 functions have shape < 90%. Each was read in `--diff` and all remaining differences are
compiler-version (CV) patterns: pilot.md #1, #8, #9, #14, #16 plus the new #18-#25 below. No
source difference is left open.

`CMdlData::SelectTiming` 0x420190 is an ordinary function at the end of MdlData.cpp (settled in
session 6; it is byte-identical there).

## New CV patterns (numbered after pilot.md #1-#17)

18. 16-bit immediate stores (`mov word [m],imm`, including 0 and 0xffff) are emitted by MSVC14 as
    `mov r,imm` / `or r,-1` / `xor r,r` and then a register store.
19. 8-byte struct assignment: the load/store interleave differs.
20. try/catch: the catch funclet's layout and the return continuation differ (MSVC14 adds
    `mov eax,<cont>; ret` and different return-inside-try paths). Ghidra splits the VC6 catch
    funclet and its epilogue into separate `FUN_` entries; they get no tag of their own.
21. MFC14 `CFile::GetLength` returns ULONGLONG: one extra store of edx (and warning C4244).
22. `movsx eax,ax` (VC6) vs `cwde` (MSVC14).
23. A `short` argument: VC6 pushes it with a 16-bit load `mov ax,[m]; push eax`, MSVC14 uses `movsx`.
24. (UNSURE) VC6 folds `p[n-1]` into `n*K` with a `-K` displacement; MSVC14 emits `sub 1; imul`.
25. Float constant 0.0 stores: VC6 emits `mov dword [m],0`, MSVC14 (SSE2 default) emits
    `xorps xmm0,xmm0; movss [m],xmm0`.

## Notes

- **CNibbleCodec** belongs to Codec.cpp (TU #4, not mine). Chassis.h declares the members used
  (ctor, virtual dtor, `Encode(char*, short)` 0x4050eb, `Decode(char*, short)` 0x4051cc) inside
  `#if !defined(AFX_CODEC_H__WINDAS__INCLUDED_)`, so Codec.h wins once it exists. Nothing was
  added to stdafx.h.
- **PassKey FindKeyFile** 0x42a16b: Ghidra split the body at 0x42a2d3 (not in
  `mlib.SPLIT_TAILS`). I did not edit mlib.py; a scratch wrapper compared against the
  concatenation 0x42a16b+0x42a2d3. A plain `pilot_compare.py` run shows ~49.5% shape for this
  function. Suggest adding 0x42a2d3 to SPLIT_TAILS.
- ComType / Customer / MiconVer are the Chassis lookup class with different file names, record
  sizes and strings. Their scores are identical to Chassis.
- Behaviour reproduced from the original (marked in the source, already in src/core unless
  noted): Open without `&e` in Help::GetCount, Release::Read and all ModelSelDb functions
  (the "Not Found" text is never shown); the lookup Write functions encode the caller's table in
  place; "SHASSIS File Read Err!" typo; GetLastInfo always returns -1; release records use a
  0x33 stride but 0x34-byte reads; ChsData::Load calls SetDefaults, StdData::Load does not;
  CheckExpertFile formats the serv.exp error but never shows it; BuildTable 0x4258eb leaks its
  MODEL_REC buffer when Read fails; CMdlData::Clear's `strcpy(mpuMode.szTail,"PREP")` writes 5
  bytes into char[4]; CMdlData::Write's "====UMT_NO====" tag sends one stale byte;
  SelectTiming has no index range check and uses an uninitialised record for other ids.

### Per-function table

#### TU #46 StdData.cpp (CStdData, 0x43f9f0-0x43febf)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x43f9f0 | 43 | CStdData::CStdData | ok | 89.6 | 100 | DIFF |  | - |
| 0x43fa1b | 36 | CStdData::~CStdData | ok | 100.0 | 100 | MATCH |  | - |
| 0x43fa3f | 28 | CStdData::SetBlockCount | ok | 87.5 | 100 | DIFF |  | - |
| 0x43fa5b | 23 | CStdData::GetBlockCount | ok | 71.9 | 100 | DIFF |  | - |
| 0x43fa72 | 17 | CStdData::GetData | ok | 53.1 | 100 | DIFF |  | - |
| 0x43fa83 | 22 | CStdData::GetBusName | ok | 68.8 | 100 | DIFF |  | - |
| 0x43fa99 | 38 | CStdData::SetBusName | ok | 79.2 | 100 | DIFF |  | - |
| 0x43fabf | 190 | CStdData::SaveFile | ok | 51.9 | 98.1 | DIFF | EH unwind/import form (#14 CFile ctor/Open) | CV |
| 0x43fb7d | 150 | CStdData::Write | ok | 38.1 | 95.7 | DIFF | CFile::Write vtable offset (#14); imul folding (#9) | CV |
| 0x43fc13 | 187 | CStdData::Load | ok | 52.4 | 98.1 | DIFF | same as SaveFile | CV |
| 0x43fcce | 112 | CStdData::Read | ok | 17.2 | 94.7 | DIFF | CFile::Read vtable offset (#14) | CV |
| 0x43fd3e | 334 | CStdData::SetDefaults | ok | 12.9 | 87.1 | DIFF | 8-byte struct assignment order (#19); constant-index imul/shl (#8); xor zero stores (#16); slot order (#1) | CV |
| 0x43fe90 | 46 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #3 ChsData.cpp (CChsData, 0x404950-0x4050bf)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x404950 | 43 | CChsData::CChsData | ok | 89.6 | 100 | DIFF |  | - |
| 0x40497b | 36 | CChsData::~CChsData | ok | 100.0 | 100 | MATCH |  | - |
| 0x40499f | 17 | CChsData::GetData | ok | 53.1 | 100 | DIFF |  | - |
| 0x4049b0 | 1208 | CChsData::SetDefaults | ok | 6.9 | 83.6 | DIFF | constant-index imul/shl (#8, ~150 stores); 16-bit immediates via register (#18); xor zero (#16); imul memory operand (#9); slot order (#1) | CV |
| 0x404e68 | 183 | CChsData::Load | ok | 52.6 | 98 | DIFF | import/EH form | CV |
| 0x404f1f | 44 | CChsData::Read | ok | 58.3 | 97.1 | DIFF | CFile::Read offset (#14) | CV |
| 0x404f4b | 178 | CChsData::Save | ok | 50.0 | 98 | DIFF | import/EH form | CV |
| 0x404ffd | 41 | CChsData::Write | ok | 60.4 | 97 | DIFF | CFile::Write offset (#14) | CV |
| 0x405026 | 104 | CChsData::WaitSgSettle | ok | 71.4 | 95.4 | DIFF | slot order (#1); xor zero (#16) | CV |
| 0x405090 | 46 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #2 Chassis.cpp (CMdlSelCya)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x404330 | 23 | CMdlSelCya::CMdlSelCya | ok | 71.9 | 100 | DIFF |  | - |
| 0x404347 | 20 | CMdlSelCya::~CMdlSelCya | ok | 100.0 | 100 | MATCH |  | - |
| 0x40435b | 333 | CMdlSelCya::GetCount | ok | 42.1 | 93.1 | DIFF | catch-block layout and return continuation (#20); xor zero (#16) | CV |
| 0x40453d | 442 | CMdlSelCya::Read | ok | 39.3 | 91.3 | DIFF | catch layout (#20); imul memory operand (#9); 16-bit immediates (#18) | CV |
| 0x40479a | 231 | CMdlSelCya::Write | ok | 39.4 | 88.9 | DIFF | catch layout (#20); 16-bit immediates (#18); xor zero (#16) | CV |
| 0x404910 | 46 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x404940 | 16 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #6 ComType.cpp (CMdlSelCmm)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x405530 | 23 | CMdlSelCmm::CMdlSelCmm | ok | 71.9 | 100 | DIFF |  | - |
| 0x405547 | 20 | CMdlSelCmm::~CMdlSelCmm | ok | 100.0 | 100 | MATCH |  | - |
| 0x40555b | 333 | CMdlSelCmm::GetCount | ok | 42.1 | 93.1 | DIFF | catch-block layout and return continuation (#20); xor zero (#16) | CV |
| 0x40573d | 442 | CMdlSelCmm::Read | ok | 39.3 | 91.3 | DIFF | catch layout (#20); imul memory operand (#9); 16-bit immediates (#18) | CV |
| 0x40599a | 231 | CMdlSelCmm::Write | ok | 39.4 | 88.9 | DIFF | catch layout (#20); 16-bit immediates (#18); xor zero (#16) | CV |
| 0x405b10 | 46 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #10 Customer.cpp (CMdlSelCus)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x40a020 | 23 | CMdlSelCus::CMdlSelCus | ok | 71.9 | 100 | DIFF |  | - |
| 0x40a037 | 20 | CMdlSelCus::~CMdlSelCus | ok | 100.0 | 100 | MATCH |  | - |
| 0x40a04b | 333 | CMdlSelCus::GetCount | ok | 42.1 | 93.1 | DIFF | catch-block layout and return continuation (#20); xor zero (#16) | CV |
| 0x40a22d | 442 | CMdlSelCus::Read | ok | 39.3 | 91.3 | DIFF | catch layout (#20); imul memory operand (#9); 16-bit immediates (#18) | CV |
| 0x40a48a | 231 | CMdlSelCus::Write | ok | 39.4 | 88.9 | DIFF | catch layout (#20); 16-bit immediates (#18); xor zero (#16) | CV |
| 0x40a600 | 46 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #29 MiconVer.cpp (CMdlSelMai)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x422350 | 23 | CMdlSelMai::CMdlSelMai | ok | 71.9 | 100 | DIFF |  | - |
| 0x422367 | 20 | CMdlSelMai::~CMdlSelMai | ok | 100.0 | 100 | MATCH |  | - |
| 0x42237b | 333 | CMdlSelMai::GetCount | ok | 42.1 | 93.1 | DIFF | catch-block layout and return continuation (#20); xor zero (#16) | CV |
| 0x42255d | 442 | CMdlSelMai::Read | ok | 39.3 | 91.3 | DIFF | catch layout (#20); imul memory operand (#9); 16-bit immediates (#18) | CV |
| 0x4227ba | 231 | CMdlSelMai::Write | ok | 39.4 | 88.9 | DIFF | catch layout (#20); 16-bit immediates (#18); xor zero (#16) | CV |
| 0x422930 | 46 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #22 Help.cpp (CHelpTextFile)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x4192f0 | 23 | CHelpTextFile::CHelpTextFile | ok | 71.9 | 100 | DIFF |  | - |
| 0x419307 | 20 | CHelpTextFile::~CHelpTextFile | ok | 100.0 | 100 | MATCH |  | - |
| 0x41931b | 369 | CHelpTextFile::Read | ok | 39.7 | 93.6 | DIFF | catch layout (#20) | CV |
| 0x419513 | 713 | CHelpTextFile::GetCount | ok | 41.2 | 97.5 | DIFF | CFile::GetLength ULONGLONG (#21) | CV |
| 0x4197e0 | 46 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x419810 | 126 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x419890 | 28 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x4198b0 | 43 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x4198e0 | 43 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x419910 | 84 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #31 ModelSelDb.cpp (CModelDb)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x424730 | 23 | CModelDb::CModelDb | ok | 71.9 | 100 | DIFF |  | - |
| 0x424747 | 20 | CModelDb::~CModelDb | ok | 100.0 | 100 | MATCH |  | - |
| 0x42475b | 781 | CModelDb::GetCount | ok | 40.0 | 97.2 | DIFF | #21 GetLength; xor zero (#16) | CV |
| 0x424a68 | 832 | CModelDb::Read | ok | 38.3 | 95.1 | DIFF | #21; #9; #18 | CV |
| 0x424da8 | 2747 | CModelDb::Write | ok | 31.9 | 93.5 | DIFF | #21; #9; #18; #8 | CV |
| 0x425870 | 46 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #32 ModelSelDisp.cpp (CModelDisplayTable)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x4258a0 | 23 | CModelDisplayTable::CModelDisplayTable | ok | 71.9 | 100 | DIFF |  | - |
| 0x4258b7 | 20 | CModelDisplayTable::~CModelDisplayTable | ok | 100.0 | 100 | MATCH |  | - |
| 0x4258cb | 32 | CModelDisplayTable::FreeTable | ok | 100.0 | 100 | MATCH |  | - |
| 0x4258eb | 1610 | CModelDisplayTable::BuildTable | ok | 35.9 | 95.1 | DIFF | imul memory operand (#9); #18; slot order (#1) | CV |
| 0x425f40 | 46 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #41 Release.cpp (CReleaseFile)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x439d50 | 23 | CReleaseFile::CReleaseFile | ok | 71.9 | 100 | DIFF |  | - |
| 0x439d67 | 20 | CReleaseFile::~CReleaseFile | ok | 100.0 | 100 | MATCH |  | - |
| 0x439d7b | 576 | CReleaseFile::Read | ok | 43.1 | 93.7 | DIFF | #21; #9; #18 | CV |
| 0x439fbb | 530 | CReleaseFile::GetCount | ok | 46.2 | 96.2 | DIFF | #21; #16 | CV |
| 0x43a1cd | 969 | CReleaseFile::Write | ok | 43.6 | 90.7 | DIFF | constant-index stores (#8); 16-bit immediates (#18); CTime return-slot copy | CV |
| 0x43a596 | 236 | CReleaseFile::GetLastInfo | ok | 60.4 | 84.8 | DIFF | `cwde` (#22); short arg push (#23); `n-1` folding (#24, UNSURE) | CV |
| 0x43a682 | 1063 | CReleaseFile::CheckExpertFile | ok | 43.4 | 85 | DIFF | constant-index stores (#8); #18 | CV |
| 0x43aab0 | 46 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x43aae0 | 29 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x43ab00 | 27 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x43ab20 | 24 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x43ab40 | 24 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x43ab60 | 24 | (compiler-generated, tag only) | n/a | | | | | - |

#### TU #26 MdlData.cpp (CMdlData, 0x41ea70-0x42050f)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x41ea70 | 43 | CMdlData::CMdlData | ok | 89.6 | 100 | DIFF |  | - |
| 0x41ea9b | 36 | CMdlData::~CMdlData | ok | 100.0 | 100 | MATCH |  | - |
| 0x41eabf | 17 | CMdlData::GetData | ok | 53.1 | 100 | DIFF |  | - |
| 0x41ead0 | 2607 | CMdlData::Clear | ok | 5.8 | 58.5 | DIFF | float 0.0 stores via SSE `xorps/movss` (#25); constant-index nH[k]/nV[k]/nSp*[i][k] stores (#8, ~300); xor zero (#16); slot order (#1). Store order and loop structure match | CV |
| 0x41f4ff | 175 | CMdlData::Load | ok | 49.5 | 98 | DIFF | import/EH form | CV |
| 0x41f5ae | 1368 | CMdlData::Read | ok | 8.5 | 93.1 | DIFF | CFile::Read offset (#14); imul memory operand (#9) | CV |
| 0x41fb06 | 178 | CMdlData::SaveFile | ok | 50.0 | 98 | DIFF | import/EH form | CV |
| 0x41fbb8 | 1496 | CMdlData::Write | ok | 16.4 | 93.6 | DIFF | CFile::Write offset (#14); #9 | CV |
| 0x420190 | 843 | (compiler-generated, tag only) | n/a | | | | | - |
| 0x4204e0 | 46 | (compiler-generated, tag only) | n/a | | | | | - |

#### PassKey (TU #35, CServiceKey; compared with the scratch wrapper, see Notes)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x42a140 | 23 | CServiceKey::CServiceKey | ok | 71.9 | 100 | DIFF |  | - |
| 0x42a157 | 20 | CServiceKey::~CServiceKey | ok | 100.0 | 100 | MATCH |  | - |
| 0x42a16b | 360 | CServiceKey::FindKeyFile | ok | 31.4 | 87 | DIFF | merged with continuation 0x42a2d3 (pc.py --merge); catch layout (#20); #8; #16; #18 | CV |
| 0x42a4b0 | 46 | (compiler-generated, tag only) | n/a | | | | | - |
