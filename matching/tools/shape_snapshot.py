"""Snapshot per-function shape scores of every matching TU (integration helper).

  python -I matching/tools/shape_snapshot.py <out.tsv> [objdir]          write a snapshot
  python -I matching/tools/shape_snapshot.py --diff <before.tsv> <after.tsv>   list drops

Runs pilot_compare.py on every matching/src/*.cpp against <objdir>/<TU>.obj (default
matching/src/obj, i.e. the pilot_build*.ps1 output) and writes one row per tagged function:
TU, addr, function, status, bytes%, insn%, shape%. Used to check that the header consolidation
(integration.md section 5) does not lower any function's shape.
"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'src')
ROW = re.compile(r'^0x([0-9a-f]+)\s+(\d+)\s+(\S.*?)\s{2,}(ok|n/a|no symbol)\s+bytes\s+(\S*)\s+insn\s+(\S*)\s+shape\s+(\S*)')


def one(tu, objdir):
    obj = os.path.join(objdir, tu + '.obj')
    if not os.path.exists(obj):
        return [(tu, '-', '-', 'no obj', '', '', '')]
    r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'pilot_compare.py'),
                        os.path.join(SRC, tu + '.cpp'), obj],
                       capture_output=True, text=True, encoding='utf-8', errors='replace')
    out = []
    for l in r.stdout.splitlines():
        m = ROW.match(l)
        if m:
            out.append((tu, '0x' + m.group(1), m.group(3).strip(), m.group(4), m.group(5), m.group(6), m.group(7)))
    if not out:
        out.append((tu, '-', '-', 'compare failed', '', '', r.stderr.strip().splitlines()[-1:] and r.stderr.strip().splitlines()[-1] or ''))
    return out


def snapshot(path, objdir):
    tus = sorted(os.path.splitext(f)[0] for f in os.listdir(SRC) if f.endswith('.cpp') and not f.startswith('stub_'))
    with ThreadPoolExecutor(8) as ex:
        res = list(ex.map(lambda t: one(t, objdir), tus))
    with open(path, 'w', encoding='utf-8') as f:
        f.write('tu\taddr\tfunction\tstatus\tbytes\tinsn\tshape\n')
        for rows in res:
            for r in rows:
                f.write('\t'.join(r) + '\n')
    n = sum(len(r) for r in res)
    print('%d rows from %d TUs -> %s' % (n, len(tus), path))


def load(path):
    d = {}
    for l in open(path, encoding='utf-8').read().splitlines()[1:]:
        p = l.split('\t')
        d[(p[0], p[1], p[2])] = p
    return d


def diff(a, b):
    A, B = load(a), load(b)
    drops = ups = same = 0
    for k, pa in sorted(A.items()):
        pb = B.get(k)
        if pb is None:
            print('MISSING  %s %s %s' % k)
            continue
        try:
            sa, sb = float(pa[6]), float(pb[6])
        except ValueError:
            if pa[3] != pb[3]:
                print('STATUS   %s %s %s: %s -> %s' % (k + (pa[3], pb[3])))
            continue
        if sb < sa - 0.05:
            drops += 1
            print('DROP     %s %s %-40s shape %5.1f -> %5.1f  bytes %s -> %s' % (k[0], k[1], k[2], sa, sb, pa[4], pb[4]))
        elif sb > sa + 0.05:
            ups += 1
            print('UP       %s %s %-40s shape %5.1f -> %5.1f' % (k[0], k[1], k[2], sa, sb))
        else:
            same += 1
    for k in sorted(set(B) - set(A)):
        print('NEW      %s %s %s' % k)
    print('same %d, up %d, drop %d' % (same, ups, drops))


if __name__ == '__main__':
    if sys.argv[1] == '--diff':
        diff(sys.argv[2], sys.argv[3])
    else:
        snapshot(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else os.path.join(SRC, 'obj'))
