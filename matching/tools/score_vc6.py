"""Strict whole-program score of matching/build/obj (build_vc6.py output) against the original.

  python -I matching/tools/score_vc6.py [--tu A,B] [--write] [--list near|diff|bad|unpaired] [--tsv out]

MATCH = same length and every unmasked byte equal (compare.py's rule). Relocated fields are masked
there, so matched functions get a second check: every relocation is resolved to the address the
original uses, and one symbol must always mean one address ("reloc conflicts").
Functions without a source tag name (compiler-generated, message maps) are paired by identical
content inside their own TU and counted separately. --write stores the result in matching.csv.
"""
import collections, difflib, os, struct, sys
from concurrent.futures import ProcessPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib, compare, pilot_compare as pc, update_status as us
SRC = os.path.join(mlib.M, 'src'); OBJ = os.path.join(mlib.M, 'build', 'obj')


def same(tb, tm, cb, cm):
    return len(tb) == len(cb) and all(tm[i] or cm[i] or tb[i] == cb[i] for i in range(len(tb)))


def relocs(tu, addr, tb, cb, rels):
    out = []
    for off, ty, tgt in rels:
        if off + 4 > len(tb): continue
        t, = struct.unpack_from('<i', tb, off); c, = struct.unpack_from('<i', cb, off)
        rel = 'REL' in str(ty) or ty == 20
        va = (addr + off + 4 + t - c if rel else t - c) & 0xffffffff
        out.append((tgt, va, addr, off))
    return out


def one(tu):
    obj = os.path.join(OBJ, tu + '.obj'); res = []; rl = []
    if not os.path.exists(obj): return tu, res, rl
    coff = mlib.Coff(obj); used = set(); left = []
    for addr, size, name, params in pc.parse_cpp(os.path.join(SRC, tu + '.cpp')):
        try: tb, tm = pc.target(addr)
        except (OSError, SystemExit, TypeError): res.append((addr, tu, name or '', 'notarget', 0, size)); continue
        sym = pc.pick(coff, name, params) if name else None
        if not sym: left.append((addr, name, tb, tm)); continue
        used.add(sym); cb, cm, rels, _ = coff.extract(sym)
        if same(tb, tm, cb, cm):
            res.append((addr, tu, name, 'matched', 100.0, len(tb))); rl += relocs(tu, addr, tb, cb, rels); continue
        n = max(len(tb), len(cb))
        eq = sum(1 for i in range(min(len(tb), len(cb))) if tm[i] or cm[i] or tb[i] == cb[i])
        a = bytes(tm[i] or (i < len(cm) and cm[i]) for i in range(len(tb)))
        b = bytes(cm[i] or (i < len(tm) and tm[i]) for i in range(len(cb)))
        ratio = difflib.SequenceMatcher(None, [x[2] for x in compare.disasm(tb, a)],
                                        [x[2] for x in compare.disasm(cb, b)], autojunk=False).ratio()
        res.append((addr, tu, name, 'near' if ratio >= .9 else 'wip', 100.0 * eq / n, len(tb)))
    pool = [(s['name'],) + tuple(coff.extract(s['name'])[:3]) for s in coff.function_symbols() if s['name'] not in used]
    for addr, name, tb, tm in left:
        hit = next((p for p in pool if same(tb, tm, p[1], p[2])), None)
        if hit: pool.remove(hit)
        res.append((addr, tu, name or '(generated)', 'paired' if hit else 'unpaired', 100.0 if hit else 0, len(tb)))
    return tu, res, rl


def main():
    tus = sorted(f[:-4] for f in os.listdir(SRC) if f.endswith('.cpp'))
    if '--tu' in sys.argv:  # quick per-TU report, writes nothing
        for tu in sys.argv[sys.argv.index('--tu') + 1].split(','):
            res = one(tu)[1]; c = collections.Counter(r[3] for r in res)
            print(tu, dict(c))
            for r in sorted(res):
                if r[3] not in ('matched', 'paired'): print('  0x%x %-40s %-8s %6.1f%% %5d bytes' % (r[0], r[2], r[3], r[4], r[5]))
        return
    with ProcessPoolExecutor(8) as ex: got = list(ex.map(one, tus))
    best = {}; order = ['matched', 'paired', 'near', 'wip', 'unpaired', 'notarget']; sym = collections.defaultdict(lambda: collections.defaultdict(list))
    for tu, res, rl in got:
        for r in res:
            if r[0] not in best or order.index(r[3]) < order.index(best[r[0]][3]): best[r[0]] = r
        for s, va, a, off in rl:
            loc = not s.startswith('?') and not s.startswith('_') or s.startswith('??_C')
            sym[(tu if loc else '', s)][va].append((a, off))
    allf = us.refresh(); tot = sum(int(r['size']) for r in allf.values())
    print('program: %d functions, %d bytes' % (len(allf), tot))
    cnt = collections.Counter(); by = collections.Counter()
    for a, r in allf.items():
        st = best[a][3] if a in best else 'untagged'; cnt[st] += 1; by[st] += int(r['size'])
    for s in order + ['untagged']: print('  %-9s %5d functions (%5.1f%%) %7d bytes (%5.1f%%)' % (s, cnt[s], 100 * cnt[s] / len(allf), by[s], 100 * by[s] / tot))
    bad = {k: v for k, v in sym.items() if len(v) > 1}
    print('reloc check on matched functions: %d symbols, %d with conflicting addresses' % (len(sym), len(bad)))
    if '--list' in sys.argv:
        w = sys.argv[sys.argv.index('--list') + 1]
        if w == 'bad':
            for (tu, s), v in sorted(bad.items()): print(tu, s, {hex(k): [(hex(a), o) for a, o in x[:3]] for k, x in v.items()})
        else:
            for r in sorted(best.values(), key=lambda r: (r[1], r[0])):
                if r[3] == {'diff': 'wip'}.get(w, w): print('0x%x %-18s %-36s %6.1f%% %5d' % (r[0], r[1], r[2], r[4], r[5]))
            if w == 'untagged':
                for a, r in allf.items():
                    if a not in best: print(r['addr'], r['name'], r['size'], r['tu'])
    if '--write' in sys.argv:
        for a, r in allf.items():
            if a in best and best[a][3] in ('matched', 'paired', 'near', 'wip'):
                r['match_status'] = 'matched' if best[a][3] == 'paired' else best[a][3]
        us.save(allf)


if __name__ == '__main__': main()
