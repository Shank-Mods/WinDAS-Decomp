"""Shape diff: like fdiff.py but stack slots, registers' slots and jump targets are normalised, so only code shape shows.
  python -I matching/tools/sdiff.py <TU> 0x<addr> [context] [--slots]"""
import os, sys, re, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib, compare, pilot_compare as pc
tu, addr = sys.argv[1], int(sys.argv[2], 16); ctx = int(sys.argv[3]) if len(sys.argv) > 3 else 3
co = mlib.Coff(os.path.join(mlib.M, 'build', 'obj', tu + '.obj'))
t = [x for x in pc.parse_cpp(os.path.join(mlib.M, 'src', tu + '.cpp')) if x[0] == addr][0]
tb, tm = pc.target(addr); cb, cm, rels, _ = co.extract(pc.pick(co, t[2], t[3]))
im = mlib.Img(); names = mlib.load_names()
A = compare.disasm(tb, tm); B = compare.disasm(cb, cm, {o: mlib.undecorate_guess(s) for o, _, s in rels})
def key(x, m):
    s = x[3].split('  ;')[0]; s = s.replace('fs:[0]', 'fs:[Z]'); s = re.sub(r'\[ebp - (0x[0-9a-f]+|\d+)\]', '[L]', s)
    s = re.sub(r'(\[ebp \+ e\w\w(?:\*\d)?) - (0x[0-9a-f]+|\d+)\]', r'\1 L]', s)
    s = re.sub(r'^(j\w+|call) 0x[0-9a-f]+$', r'\1', s)
    return re.sub(r'0x[0-9a-f]+|\b\d+\b', 'R', re.sub(r'(\[e\w\w\*\d) \+ \w+\]', r'\1]', s)) if any(m[x[0]:x[0] + x[1]]) else s
def note(x):
    m = re.match(r'(call|j\w+) 0x([0-9a-f]+)$', x[3])
    s = x[3]
    if m and m.group(1) == 'call':
        v = (int(m.group(2), 16) + addr) & 0xffffffff; s += '  ; %x %s' % (v, names.get(v, ('',))[0])
    m = re.search(r'\b0x(4[5-6][0-9a-f]{4})\b', x[3])
    if m:
        c = im.cstr(int(m.group(1), 16), 60)
        if c: s += '  ; %r' % c
    return s
print('%s target %d cand %d bytes' % (t[2], len(tb), len(cb)))
last = -1
for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, [key(x, tm) for x in A], [key(x, cm) for x in B], autojunk=False).get_opcodes():
    if op == 'equal': continue
    for x in A[max(0, i1 - ctx):i1]: print('   ', '%04x' % x[0], note(x))
    for x in A[i1:i2]: print('  -', '%04x' % x[0], note(x))
    for x in B[j1:j2]: print('  +', '%04x' % x[0], x[3])
    for x in A[i2:i2 + ctx]: print('   ', '%04x' % x[0], note(x))
    print('    ...')
