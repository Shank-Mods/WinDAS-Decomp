"""Write per-function matching targets from the original windas.exe.bak.

For every matchable function (mlib.functions(): kinds app / wrapper / mfc-inline) writes
  matching/targets/<addr>_<name>.bin    original bytes of the function's emitted unit
  matching/targets/<addr>_<name>.mask   one byte per .bin byte: 0 = compare, 1 = ignore (relocated)
and matching/targets/index.csv (addr, name, kind, start, end, ghidra_size, tail, masked, files).

Extent ("emitted unit"): from the function start up to the next real function start, with trailing
0xCC padding dropped. This deliberately includes what MSVC 6 emits after a function in the same
.text section: catch-block funclets (Ghidra's Catch_ functions), code Ghidra split off into its own
"function" (mlib.SPLIT_TAILS) and switch jump/index tables. It does NOT include the C++ EH unwind
funclets and __ehhandler stubs: VC6 puts those in .text$x, which the linker merged at the end of
.text (0x44a1a0..), so they are separate pieces (see eh_tables.md). compare.py extracts the same span
from a candidate .obj (function symbol up to the next function symbol in the same section).
The span within the Ghidra function body is 'ghidra_size'; 'tail' = end - start - ghidra_size.

Mask sources (union):
  1. matching/targets/delink/relocs.tsv, the ghidra-delinker-extension's synthesized relocation
     table (if present; produced by tools/ghidra/run_delink.ps1).
  2. A capstone scan: rel32 call/jmp operands whose target is outside the span (REL32 relocations
     in the .obj), and imm32/disp32 operands whose value is an address inside the image (DIR32).
  3. Aligned dwords in the tail that point into the span or the image (jump tables: DIR32).
The original has no base relocations (/FIXED), so these are the only ways to find absolute addresses.

Usage:
  python -I matching/tools/make_targets.py               all functions
  python -I matching/tools/make_targets.py 0x40dab2 ...  only these
  python -I matching/tools/make_targets.py --delink-list <file> [--by-tu]
        write a list file for tools/ghidra/run_delink.ps1 (per function, or per TU from tu_map.csv)
"""
import csv, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib
import capstone
from capstone import x86 as cx

STOP_KINDS = ('app', 'wrapper', 'mfc-inline', 'hasp', 'crt', 'thunk', 'other')


def load_delink_relocs():
    p = os.path.join(mlib.TARGETS, 'delink', 'relocs.tsv')
    rel = {}
    if os.path.exists(p):
        with open(p, encoding='utf-8') as f:
            next(f)
            for line in f:
                a, kind, w, tgt, add, sym = (line.rstrip('\n').split('\t') + [''] * 6)[:6]
                try:
                    rel[int(a, 16)] = (kind, int(w), tgt, sym)
                except ValueError:
                    pass
    return rel


def extents(im):
    allf = mlib.functions(include_all=True)
    starts = sorted(f['addr'] for f in allf if f['kind'] in STOP_KINDS and im.sec(f['addr']) == '.text')
    text_end = im.secs['.text'][1]
    out = {}
    import bisect
    for f in allf:
        if f['kind'] not in ('app', 'wrapper', 'mfc-inline'):
            continue
        i = bisect.bisect_right(starts, f['addr'])
        end = starts[i] if i < len(starts) else text_end
        end = max(end, f['addr'] + 1)
        data = im.b(f['addr'], end - f['addr'])
        k = len(data)
        while k > f['size'] and data[k - 1] == 0xCC:
            k -= 1
        out[f['addr']] = (f, f['addr'], f['addr'] + k)
    return out


def scan(im, start, end, code_end, md):
    """Return {offset: (width, why)} of bytes to mask, from a linear disassembly of [start, code_end)
    and a dword scan of [code_end, end)."""
    data = im.b(start, end - start)
    m = {}
    lo, hi = im.base, im.base + im.size
    pos = 0
    limit = code_end - start
    while pos < limit:
        got = False
        for ins in md.disasm(data[pos:limit], start + pos):
            got = True
            off = ins.address - start
            if ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_CALL):
                if ins.size >= 5 and ins.bytes[0] in (0xE8, 0xE9) or (ins.bytes[0] == 0x0F and 0x80 <= ins.bytes[1] <= 0x8F):
                    tgt = ins.operands[0].imm if ins.operands and ins.operands[0].type == cx.X86_OP_IMM else None
                    if tgt is not None and not (start <= tgt < end):
                        m[off + ins.size - 4] = (4, 'rel32')
            if ins.disp_size == 4 and lo <= (ins.disp & 0xFFFFFFFF) < hi:
                m[off + ins.disp_offset] = (4, 'disp32')
            if ins.imm_size == 4 and not ins.group(capstone.CS_GRP_JUMP) and not ins.group(capstone.CS_GRP_CALL):
                for op in ins.operands:
                    if op.type == cx.X86_OP_IMM and lo <= (op.imm & 0xFFFFFFFF) < hi:
                        m[off + ins.imm_offset] = (4, 'imm32')
            pos = off + ins.size
        if not got:
            pos += 1  # undecodable byte (data inside code): skip it
    # tail: dwords that are addresses (jump tables). Tables are 4-aligned in MSVC output.
    o = (code_end - start)
    o += (4 - (start + o) % 4) % 4
    while o + 4 <= len(data):
        v = int.from_bytes(data[o:o + 4], 'little')
        if lo <= v < hi:
            m[o] = (4, 'table')
            o += 4
        else:
            o += 1
            o += (4 - (start + o) % 4) % 4
    return m


def code_end_of(im, f, start, end, md):
    """End of the Ghidra body (code proper); jump tables come after it."""
    return min(end, start + max(f['size'], 1))


def write_target(im, md, rel, f, start, end):
    base = mlib.target_base(f)
    data = im.b(start, end - start)
    mask = bytearray(len(data))
    ce = code_end_of(im, f, start, end, md)
    # EH funclets and the __ehhandler stub live between body end and the tables: disassemble them too.
    # Heuristic: keep disassembling the tail as code until the first aligned dword that is a pointer
    # into this span (a jump table start).
    m = scan(im, start, end, end_of_code_guess(im, start, ce, end), md)
    srcs = set()
    for off, (w, why) in m.items():
        for k in range(off, min(off + w, len(data))):
            mask[k] = 1
        srcs.add('capstone')
    for a in range(start, end):
        r = rel.get(a)
        if r and r[0] == 'RelativePC':
            # PC-relative references inside the span are resolved by the compiler (no relocation)
            try:
                if start <= int(r[2].split(':')[-1], 16) < end:
                    continue
            except ValueError:
                pass
        if r:
            for k in range(a - start, min(a - start + r[1], len(data))):
                mask[k] = 1
            srcs.add('delink')
    os.makedirs(mlib.TARGETS, exist_ok=True)
    open(base + '.bin', 'wb').write(data)
    open(base + '.mask', 'wb').write(bytes(mask))
    return dict(addr='%08x' % f['addr'], name=f['name'], kind=f['kind'], start='%08x' % start, end='%08x' % end,
                ghidra_size=f['size'], tail=(end - start) - f['size'], masked=sum(mask),
                sources='+'.join(sorted(srcs)), file=os.path.basename(base))


def end_of_code_guess(im, start, ce, end):
    """Find where the trailing data (jump tables) starts: the first 4-aligned dword at or after ce
    that points into [start, end). Returns end if there's none."""
    o = ce + (4 - ce % 4) % 4
    while o + 4 <= end:
        v = im.u32(o)
        if start <= v < end:
            return o
        o += 4
    return end


def delink_list(path, by_tu):
    fs = mlib.functions()
    with open(path, 'w', encoding='utf-8') as f:
        if by_tu:
            tu = mlib.load_tu_map()
            if not tu:
                raise SystemExit('matching/tu_map.csv not found or has no addr/tu columns')
            groups = {}
            # every function Track A assigned to the TU (bodies, EH/catch funclets, COMDAT inlines),
            # not just the matchable ones, so the TU object is complete; library pseudo-TUs skipped
            for a, t in sorted(tu.items()):
                if t and not t.startswith('['):
                    groups.setdefault(t, []).append(a)
            # matchable functions as explicit ranges (body + catch blocks + jump tables, as in the targets)
            ext = extents(mlib.Img())
            for t, addrs in groups.items():
                toks = ['%08x-%08x' % (ext[a][1], ext[a][2]) if a in ext else '%08x' % a for a in addrs]
                f.write('@%s\t%s\n' % (mlib.safe(os.path.splitext(os.path.basename(t))[0]), ','.join(toks)))
            print('wrote %d TU groups' % len(groups))
        else:
            for x in fs:
                f.write('%08x\t%s\n' % (x['addr'], os.path.basename(mlib.target_base(x))))
            print('wrote %d functions' % len(fs))


def main():
    args = sys.argv[1:]
    if args and args[0] == '--delink-list':
        return delink_list(args[1], '--by-tu' in args)
    im = mlib.Img()
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    rel = load_delink_relocs()
    ext = extents(im)
    want = None
    if args:
        want = {int(a.replace('0x', ''), 16) for a in args}
    rows = []
    for a, (f, s, e) in sorted(ext.items()):
        if want and a not in want:
            continue
        rows.append(write_target(im, md, rel, f, s, e))
    if not want:
        with open(os.path.join(mlib.TARGETS, 'index.csv'), 'w', newline='', encoding='utf-8') as fh:
            w = csv.DictWriter(fh, fieldnames=list(rows[0].keys()))
            w.writeheader()
            w.writerows(rows)
    print('targets: %d written, %d bytes, %d masked; delink relocs %s' % (
        len(rows), sum(int(r['end'], 16) - int(r['start'], 16) for r in rows), sum(r['masked'] for r in rows),
        'used' if rel else 'NOT found (capstone only)'))


if __name__ == '__main__':
    main()
