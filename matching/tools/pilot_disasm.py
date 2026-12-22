"""Annotated disassembly of the original, for writing matching source (pilot helper).

  python -I matching/tools/pilot_disasm.py <TU name, e.g. EcsFormat.cpp>   # every body function of the TU
  python -I matching/tools/pilot_disasm.py 0x40dab2                       # one function (tu_map span)

Annotates call/jmp targets with names.tsv / tu_map names and IAT imports, and absolute operands
with data_map.csv entries (strings are shown quoted). Reads the original read-only.
"""
import csv, os, re, sys
sys.path.insert(0, os.path.dirname(__file__))
import capstone
from mlib import Img, load_names, M

sys.stdout.reconfigure(encoding='utf-8', errors='replace')
im = Img()
names = load_names()
dmap = {}
with open(os.path.join(M, 'data_map.csv'), encoding='utf-8-sig', newline='') as f:
    for r in csv.DictReader(f):
        try:
            dmap[int(r['addr'], 16)] = r
        except ValueError:
            pass
tu = []
with open(os.path.join(M, 'tu_map.csv'), encoding='utf-8-sig', newline='') as f:
    for r in csv.DictReader(f):
        tu.append((int(r['function_addr'], 16), int(r['size']), r['name'], r['tu_name'], r['kind']))
tu.sort()
tunames = {a: n for a, s, n, t, k in tu}


def label(va):
    if va in names:
        return names[va][0]
    if va in tunames:
        return tunames[va]
    if va in dmap:
        r = dmap[va]
        if r['kind'] == 'string':
            return 'str %r' % r['value']
        return '%s %s' % (r['name'] or r['kind'], r['value'][:60])
    # import thunk: jmp [IAT]
    try:
        b = im.b(va, 6)
        if b[:2] == b'\xff\x25':
            iat = int.from_bytes(b[2:6], 'little')
            if iat in dmap:
                return 'thunk ' + (dmap[iat]['value'] or dmap[iat]['name'])
    except Exception:
        pass
    return None


md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def dis(start, end, title):
    print('=== %08x..%08x %s' % (start, end, title))
    for i in md.disasm(im.b(start, end - start), start):
        notes = []
        for m in re.findall(r'0x[0-9a-f]{6,8}', i.op_str):
            v = int(m, 16)
            if im.in_image(v):
                l = label(v)
                if l:
                    notes.append(l)
        print('  %08x: %-28s %s' % (i.address, i.mnemonic + ' ' + i.op_str, ('; ' + ' | '.join(notes)) if notes else ''))


def main():
    arg = sys.argv[1]
    if arg.lower().endswith('.cpp'):
        fs = [x for x in tu if x[3].lower() == arg.lower() and x[4] != 'eh_funclet']
    else:
        a = int(arg, 16)
        fs = [x for x in tu if x[0] == a]
    for idx, (a, s, n, t, k) in enumerate(fs):
        # span = up to next tu_map function (includes jump tables / catch blocks)
        nxt = [x[0] for x in tu if x[0] > a]
        end = min(nxt) if nxt else a + s
        dis(a, end, '%s [%s, %s]' % (n, t, k))


if __name__ == '__main__':
    main()
