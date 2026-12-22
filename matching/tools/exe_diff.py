"""Compare the VC6-linked exe (C:/VC6SP5/link/windas.exe) with the original, section by section.

  python -I matching/tools/exe_diff.py [ours.exe] [--runs N]
Prints equal bytes per section at identical file offsets and the first differing runs.
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib
av = [x for x in sys.argv[1:] if not x.startswith('--')]; N = int(sys.argv[sys.argv.index('--runs') + 1]) if '--runs' in sys.argv else 0
if N: av = [x for x in av if x != str(N)]
A = open(mlib.EXE, 'rb').read(); B = open(av[0] if av else r'C:\VC6SP5\link\windas.exe', 'rb').read()
def sec(b):
    e, = struct.unpack_from('<I', b, 60); n, = struct.unpack_from('<H', b, e + 6); o = e + 24 + struct.unpack_from('<H', b, e + 20)[0]
    return [('headers', 0, 0, 0x1000)] + [(b[o + 40 * i:o + 40 * i + 8].rstrip(b'\0').decode(),) + tuple(struct.unpack_from('<I', b, o + 40 * i + k)[0] for k in (12, 20, 16)) for i in range(n)]
print('size original %d ours %d' % (len(A), len(B))); tot = eq = 0
for (n, va, p, r), (m, va2, p2, r2) in zip(sec(A), sec(B)):
    x, y = A[p:p + r], B[p2:p2 + r2]; k = sum(a == b for a, b in zip(x, y)); tot += r; eq += k
    print('%-9s %7d of %7d bytes equal (%.2f%%)%s' % (n, k, r, 100 * k / r, '' if (va, r) == (va2, r2) else '  LAYOUT %x/%x vs %x/%x' % (va, r, va2, r2)))
    i = c = 0
    while i < min(len(x), len(y)) and c < N:
        if x[i] != y[i]:
            j = i
            while j < min(len(x), len(y)) and x[j:j + 8] != y[j:j + 8]: j += 1
            print('    %08x +%-5d %s | %s' % (0x400000 + va + i, j - i, x[i:i + 16].hex(), y[i:i + 16].hex())); i = j; c += 1
        i += 1
print('TOTAL %d of %d (%.2f%%)%s' % (eq, tot, 100 * eq / tot, '  IDENTICAL' if A == B else ''))
