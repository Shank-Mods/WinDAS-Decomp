"""Compare one function compiled into a COFF .obj against its original bytes.

  python -I matching/tools/compare.py <candidate.obj> <function> [options]

<function> is an original address (0x40dab2) or name (CEcsPort::Transact); the target is
matching/targets/<addr>_<name>.bin/.mask (written on the fly by make_targets.py if missing).
The candidate symbol is found in the .obj by its undecorated name; override with --sym.

Options:
  --sym NAME            candidate symbol (decorated or undecorated) in the .obj
  --target-bin FILE     compare against this .bin (+ FILE minus .bin plus .mask, if present)
  --make-target OUT     don't compare: extract the symbol from the .obj and write OUT.bin/OUT.mask
                        (used to self-test the tool; the mask comes from the .obj's relocations)
  --context N           instructions of context around the first difference (default 4)
  --all                 list every differing instruction, not just the first
  --list                list the function symbols in the .obj and exit

Bytes covered by a relocation in the candidate .obj, or by the target's mask (relocations / absolute
addresses in the original), are compared as "don't care". Output: match percentage (bytes and
instructions), the first differing instruction with side-by-side disassembly, and a verdict:
  MATCH  same length and every unmasked byte equal
  NEAR   >= 90% of instructions equal
  DIFF   otherwise
Exit code 0 only for MATCH.
"""
import argparse, difflib, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib
import capstone


def load_target(args):
    if args.target_bin:
        b = open(args.target_bin, 'rb').read()
        mp = args.target_bin[:-4] + '.mask' if args.target_bin.endswith('.bin') else args.target_bin + '.mask'
        m = open(mp, 'rb').read() if os.path.exists(mp) else bytes(len(b))
        return b, m, None, os.path.basename(args.target_bin)
    f = mlib.find_function(args.function)
    base = mlib.target_base(f)
    if not os.path.exists(base + '.bin'):
        subprocess.run([sys.executable, '-I', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'make_targets.py'),
                        '0x%x' % f['addr']], check=True, stdout=subprocess.DEVNULL)
    return open(base + '.bin', 'rb').read(), open(base + '.mask', 'rb').read(), f, os.path.basename(base)


def pick_symbol(coff, f, spec):
    if spec:
        return spec
    funcs = coff.function_symbols()
    if f is None:
        if len(funcs) == 1:
            return funcs[0]['name']
        raise SystemExit('several functions in the .obj; pass --sym (see --list)')
    want = [f['name'], f['ghidra']]
    for w in want:
        hits = [s['name'] for s in funcs if mlib.undecorate_guess(s['name']) == w or s['name'] == w]
        if len(hits) == 1:
            return hits[0]
    short = f['name'].split('::')[-1]
    hits = [s['name'] for s in funcs if mlib.undecorate_guess(s['name']).split('::')[-1] == short]
    if len(hits) == 1:
        return hits[0]
    if len(funcs) == 1:
        return funcs[0]['name']
    raise SystemExit('cannot pick the candidate symbol for %s; pass --sym (see --list)' % f['name'])


def disasm(data, mask, relmap=None):
    """Linear disassembly -> list of (offset, size, key, text). key is the instruction bytes with
    masked bytes replaced by '??' (what is compared); undecodable bytes become 'db' entries."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    pos = 0
    while pos < len(data):
        got = False
        for ins in md.disasm(data[pos:], pos):
            got = True
            o, n = ins.address, ins.size
            key = ' '.join('??' if mask[k] else '%02x' % data[k] for k in range(o, o + n))
            txt = '%s %s' % (ins.mnemonic, ins.op_str)
            if relmap:
                r = [relmap[k] for k in range(o, o + n) if k in relmap]
                if r:
                    txt += '  ; ' + ', '.join(r)
            out.append((o, n, key, txt))
            pos = o + n
        if not got:
            key = '??' if mask[pos] else '%02x' % data[pos]
            out.append((pos, 1, key, 'db 0x%02x' % data[pos]))
            pos += 1
    return out


def side_by_side(ta, ca, i1, i2, j1, j2, ctx, w=52):
    lines = []
    a0, a1 = max(0, i1 - ctx), min(len(ta), i2 + ctx)
    b0, b1 = max(0, j1 - ctx), min(len(ca), j2 + ctx)
    # align the context: same number of rows before the difference
    pre = min(i1 - a0, j1 - b0)
    a0, b0 = i1 - pre, j1 - pre
    rows = max(a1 - a0, b1 - b0)
    lines.append('   %-*s | %s' % (w + 12, 'TARGET (original)', 'CANDIDATE (.obj)'))
    for r in range(rows):
        ia, jb = a0 + r, b0 + r
        def cell(lst, k, lo, hi):
            if k >= len(lst) or k < 0:
                return ''
            o, n, key, txt = lst[k]
            return '%04x %-*s' % (o, w + 7, txt[:w + 7])
        mark = '>>' if (i1 <= ia < i2 or j1 <= jb < j2) else '  '
        lines.append('%s %-*s | %s' % (mark, w + 12, cell(ta, ia, a0, a1), cell(ca, jb, b0, b1)))
    return '\n'.join(lines)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('obj')
    ap.add_argument('function', nargs='?')
    ap.add_argument('--sym')
    ap.add_argument('--target-bin')
    ap.add_argument('--make-target')
    ap.add_argument('--context', type=int, default=4)
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--list', action='store_true')
    args = ap.parse_args()

    coff = mlib.Coff(args.obj)
    if args.list:
        for s in coff.function_symbols():
            print('%-60s %s  sec %d +0x%x' % (s['name'], mlib.undecorate_guess(s['name']), s['section'], s['value']))
        return 0

    if args.make_target:
        sym = args.sym or pick_symbol(coff, None, None)
        b, m, rels, _ = coff.extract(sym)
        open(args.make_target + '.bin', 'wb').write(b)
        open(args.make_target + '.mask', 'wb').write(m)
        print('wrote %s.bin/.mask: %d bytes, %d masked (%s)' % (args.make_target, len(b), sum(m), sym))
        return 0

    if not args.function and not args.target_bin:
        ap.error('need a function (address/name) or --target-bin')
    tb, tm, f, tname = load_target(args)
    sym = pick_symbol(coff, f, args.sym)
    cb, cm, rels, s = coff.extract(sym)
    relmap = {}
    for off, ty, tgt in rels:
        relmap[off] = '%s %s' % (ty, mlib.undecorate_guess(tgt))

    n = max(len(tb), len(cb))
    common = min(len(tb), len(cb))
    eqb = 0
    first_byte = None
    for i in range(common):
        if tm[i] or cm[i] or tb[i] == cb[i]:
            eqb += 1
        elif first_byte is None:
            first_byte = i
    if first_byte is None and len(tb) != len(cb):
        first_byte = common
    # instruction-level comparison with a shared mask (target mask | candidate mask, offset-aligned)
    tmask = bytes((tm[i] or (i < len(cm) and cm[i])) for i in range(len(tb)))
    cmask = bytes((cm[i] or (i < len(tm) and tm[i])) for i in range(len(cb)))
    ta = disasm(tb, tmask)
    ca = disasm(cb, cmask, relmap)
    sm = difflib.SequenceMatcher(None, [x[2] for x in ta], [x[2] for x in ca], autojunk=False)
    ratio = sm.ratio()
    ops = [op for op in sm.get_opcodes() if op[0] != 'equal']

    print('target    : %s (%d bytes, %d masked)' % (tname, len(tb), sum(tm)))
    print('candidate : %s in %s (%d bytes, %d reloc bytes)' % (sym, os.path.basename(args.obj), len(cb), sum(cm)))
    print('bytes     : %.2f%% (%d/%d equal under mask)%s' % (100.0 * eqb / n if n else 100, eqb, n,
          '' if len(tb) == len(cb) else '  LENGTH DIFFERS: target %d, candidate %d' % (len(tb), len(cb))))
    print('insns     : %.2f%% similar (%d target, %d candidate)' % (100 * ratio, len(ta), len(ca)))
    exact = first_byte is None and len(tb) == len(cb)
    if exact:
        print('verdict   : MATCH')
        return 0
    if ops:
        for k, (tag, i1, i2, j1, j2) in enumerate(ops if args.all else ops[:1]):
            at = ta[i1][0] if i1 < len(ta) else len(tb)
            print('\n%s difference #%d (%s) at target +0x%x%s:' % ('first' if k == 0 else '', k + 1, tag, at,
                  (' = 0x%08x' % (f['addr'] + at)) if f else ''))
            print(side_by_side(ta, ca, i1, i2, j1, j2, args.context))
    else:
        print('\nfirst differing byte at +0x%x (instructions align; difference is in data/padding)' % first_byte)
    print('\nverdict   : %s' % ('NEAR' if ratio >= 0.9 else 'DIFF'))
    return 1


if __name__ == '__main__':
    sys.exit(main())
