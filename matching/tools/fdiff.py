"""Readable full diff of one function: original vs matching/build/obj.
  python -I matching/tools/fdiff.py <TU> 0x<addr> [context]"""
import os, sys, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib, compare, pilot_compare as pc
tu, addr = sys.argv[1], int(sys.argv[2], 16); ctx = int(sys.argv[3]) if len(sys.argv) > 3 else 2
co = mlib.Coff(os.path.join(mlib.M, 'build', 'obj', tu + '.obj'))
t = [x for x in pc.parse_cpp(os.path.join(mlib.M, 'src', tu + '.cpp')) if x[0] == addr][0]
tb, tm = pc.target(addr); cb, cm, rels, _ = co.extract(pc.pick(co, t[2], t[3]))
A = compare.disasm(tb, tm); B = compare.disasm(cb, cm, {o: mlib.undecorate_guess(s) for o, _, s in rels})
print('%s target %d cand %d bytes' % (t[2], len(tb), len(cb)))
for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, [x[2] for x in A], [x[2] for x in B], autojunk=False).get_opcodes():
    if op == 'equal': continue
    for x in A[max(0, i1 - ctx):i1]: print('   ', '%04x' % x[0], x[3])
    for x in A[i1:i2]: print('  -', '%04x' % x[0], x[3])
    for x in B[j1:j2]: print('  +', '%04x' % x[0], x[3])
    for x in A[i2:i2 + ctx]: print('   ', '%04x' % x[0], x[3])
    print('    ...')
