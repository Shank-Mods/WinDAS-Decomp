"""String literals of matched functions: compare the text in our .obj with the text at the original's address.
The byte score masks relocations, so a wrong literal does not lower it.   python -I matching/tools/strcheck.py [TU,TU]"""
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib, pilot_compare as pc, score_vc6 as sc
tus = sys.argv[1].split(',') if len(sys.argv) > 1 else sorted(f[:-4] for f in os.listdir(sc.SRC) if f.endswith('.cpp'))
img = mlib.Img(); n = bad = 0
for tu in tus:
    p = os.path.join(sc.OBJ, tu + '.obj')
    if not os.path.exists(p): continue
    co = mlib.Coff(p); by = {s['name']: s for s in co.symbols.values()}
    for addr, _, name, params in pc.parse_cpp(os.path.join(sc.SRC, tu + '.cpp')):
        try: tb, tm = pc.target(addr)
        except (OSError, SystemExit, TypeError): continue
        sym = pc.pick(co, name, params) if name else None
        if not sym: continue
        cb, cm, rels, _ = co.extract(sym)
        if not sc.same(tb, tm, cb, cm): continue
        for off, ty, tgt in rels:
            if not tgt.startswith(('$SG', '??_C')) or off + 4 > len(tb): continue
            s = by[tgt]; d = co.sections[s['section'] - 1]['data']; v = s['value'] + struct.unpack_from('<i', cb, off)[0]
            ours = d[v:d.index(b'\0', v) + 1]; va = struct.unpack_from('<I', tb, off)[0]; n += 1
            if img.b(va, len(ours)) != ours:
                bad += 1; print('%s 0x%x+%x %s: ours %r original(0x%x) %r' % (tu, addr, off, name, ours, va, img.b(va, len(ours) + 8)))
print('%d string references, %d different' % (n, bad))
