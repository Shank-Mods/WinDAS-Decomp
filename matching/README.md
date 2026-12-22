# Byte-matching preparation

Groundwork for a future byte-matching rebuild of windas.exe with Visual C++ 6.0 (target: cl 12.00.8966,
per the Rich header). Nothing here needs VC6; it gets everything ready so matching can start as soon as a
legitimately sourced VC6 SP5 is available.

| Track | Output |
|---|---|
| A. Translation units & flags | `tu_map.md`, `tu_map.csv` (function -> source file, link order), `flags.md` (compiler-flag hypotheses with evidence) |
| B. Prototypes, frames, data | `prototypes.h`, `frames/` (per-function stack frames), `data_map.csv` + `data_map.md` (every global/string/table) |
| C. Scaffolding | `targets/` (per-function original bytes + reloc masks, or delinked COFF objects), `compare.py`, `objdiff.json`, `matching.csv`, `msgmaps_ordered.md`, `vtables_ordered.md`, `eh_tables.md`, resource round-trip check |

See also `../layouts/` (exact class/struct layouts) and `../NAMES.md`.
