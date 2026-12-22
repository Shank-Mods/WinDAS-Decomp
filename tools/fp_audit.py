"""List every function of WinDAS's own code that does floating-point work, with its x87 op sequence.

A function is listed if its disassembly contains any x87 instruction (mnemonic starting with 'f',
excluding non-FPU ones), or calls _ftol / sqrt / sprintf / sscanf / atof / fprintf / _controlfp
or MFC CString::Format (thunk 0x449578; listed only when it also passes or loads a double).
Memory operands that point into the image are resolved to their float/double value.
Rebuilt counterparts are found by the `// Original: 0x<addr>` tags under src/ (and matching/src).

Usage:
  python -I tools/fp_audit.py                # summary table: addr name n_x87 calls rebuilt-locations
  python -I tools/fp_audit.py --ops          # plus the full op sequence of each function
  python -I tools/fp_audit.py --ops 0x43955f # one function (or several)

Reads original/windas/windas.exe.bak (untrusted input; never modified).
"""
import sys, os, re, struct, csv
import pefile, capstone

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, 'original', 'windas', 'windas.exe.bak')
LO, HI = 0x401000, 0x44674a

NON_FPU = {'fxsave', 'fxrstor'}
FP_CALLS = {'_ftol', 'sqrt', 'sprintf', 'sscanf', 'atof', 'fprintf', '_controlfp'}
THUNKS = {0x449c40: '_ftol', 0x449c46: 'sqrt', 0x449578: 'CString::Format'}


def load():
    pe = pefile.PE(EXE)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = pe.get_memory_mapped_image()
    iat = {}
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        for i in d.imports:
            iat[i.address] = i.name.decode() if i.name else 'ord%d' % i.ordinal
    funcs = []
    with open(os.path.join(ROOT, 'decomp', 'functions.csv')) as f:
        for r in csv.DictReader(f):
            a = int(r['address'], 16)
            if LO <= a < HI:
                funcs.append((a, r['name'], int(r['size'])))
    funcs.sort()
    return base, img, iat, funcs


def tags():
    out = {}
    for top in ('src', os.path.join('matching', 'src')):
        for dp, _, fns in os.walk(os.path.join(ROOT, top)):
            for fn in fns:
                if not fn.endswith(('.cpp', '.h', '.hpp', '.c')):
                    continue
                p = os.path.join(dp, fn)
                with open(p, encoding='utf-8', errors='replace') as f:
                    for n, line in enumerate(f, 1):
                        for m in re.finditer(r'Original:\s*0x([0-9a-fA-F]+)', line):
                            out.setdefault(int(m.group(1), 16), []).append(
                                '%s:%d' % (os.path.relpath(p, ROOT).replace('\\', '/'), n))
    return out


def const_note(ins, base, img):
    """Resolve an absolute memory operand to its float/double/int value."""
    m = re.search(r'(byte|word|dword|qword|tbyte) ptr \[(0x[0-9a-f]+)\]', ins.op_str)
    if not m:
        return ''
    a = int(m.group(2), 16)
    off = a - base
    if not (0 <= off < len(img) - 10):
        return ''
    w = m.group(1)
    fpu = ins.mnemonic.startswith('f')
    if w == 'qword':
        return '  ; =%r (double)' % struct.unpack_from('<d', img, off)[0]
    if w == 'dword' and fpu and not ins.mnemonic.startswith('fi'):
        return '  ; =%r (float)' % struct.unpack_from('<f', img, off)[0]
    if w == 'dword' and fpu:
        return '  ; =%d (int32)' % struct.unpack_from('<i', img, off)[0]
    if w == 'word' and fpu:
        return '  ; =%d (int16)' % struct.unpack_from('<h', img, off)[0]
    return ''


def cstr(img, base, a):
    off = a - base
    if not (0 <= off < len(img)):
        return None
    e = img.find(b'\0', off, off + 200)
    if e <= off:
        return None
    b = img[off:e]
    if all(32 <= c < 127 or c in (9, 10, 13) for c in b) and b'%' in b:
        return b.decode()
    return None


def scan(base, img, iat, a, size):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    code = img[a - base:a - base + size]
    ops, calls, nx87 = [], [], 0
    fmts = []  # format strings pushed since the last call
    for ins in md.disasm(code, a):
        mn = ins.mnemonic
        if mn in ('push', 'mov', 'lea') and re.search(r'0x4[0-9a-f]{5}\b', ins.op_str):
            for m in re.finditer(r'0x(4[0-9a-f]{5})\b', ins.op_str):
                fs = cstr(img, base, int(m.group(1), 16))
                if fs:
                    fmts.append(fs)
        callee = None
        if mn == 'call':
            m = re.match(r'dword ptr \[(0x[0-9a-f]+)\]$', ins.op_str)
            if m and int(m.group(1), 16) in iat:
                callee = iat[int(m.group(1), 16)]
            elif re.match(r'0x[0-9a-f]+$', ins.op_str) and int(ins.op_str, 16) in THUNKS:
                callee = THUNKS[int(ins.op_str, 16)]
        is_fpu = mn.startswith('f') and mn not in NON_FPU
        if is_fpu:
            nx87 += 1
        if is_fpu or callee in FP_CALLS or callee == 'CString::Format' or mn in ('jp', 'jnp') or \
                (mn in ('test', 'sahf') and ops and ops[-1][1].startswith('fnstsw')):
            ops.append((ins.address, '%s %s' % (mn, ins.op_str) + const_note(ins, base, img)
                        + ('  ; -> %s' % callee if callee else '')
                        + ('  fmt=%r' % fmts[-1] if callee in ('sprintf', 'sscanf', 'fprintf', 'CString::Format') and fmts else '')))
        elif mn.startswith('j') and ops and ops[-1][0] >= ins.address - 12 and \
                any(k in ops[-1][1] for k in ('test ', 'sahf', 'fnstsw')):
            ops.append((ins.address, '%s %s  ; (branch on FPU compare)' % (mn, ins.op_str)))
        if callee:
            calls.append(callee)
        if mn == 'call':
            fmts = []
    return nx87, calls, ops


def main():
    args = sys.argv[1:]
    show_ops = '--ops' in args
    want = {int(x, 16) for x in args if x.startswith('0x')}
    base, img, iat, funcs = load()
    tg = tags()
    rows = []
    for a, name, size in funcs:
        if want and a not in want:
            continue
        nx87, calls, ops = scan(base, img, iat, a, size)
        fpcalls = [c for c in calls if c in FP_CALLS]
        fmt = calls.count('CString::Format')
        if nx87 == 0 and not fpcalls:
            continue  # Format alone with no x87 cannot pass a double
        rows.append((a, name, nx87, fpcalls, fmt, ops))
    for a, name, nx87, fpcalls, fmt, ops in rows:
        cs = {}
        for c in fpcalls + ['CString::Format'] * fmt:
            cs[c] = cs.get(c, 0) + 1
        where = ', '.join(tg.get(a, [])) or '(not rebuilt)'
        print('0x%06x  %-40s x87=%-3d calls=%-40s %s' % (
            a, name, nx87, ','.join('%s*%d' % kv for kv in sorted(cs.items())) or '-', where))
        if show_ops:
            for ia, s in ops:
                print('      %06x  %s' % (ia, s))
            print()
    print('# %d functions' % len(rows))


if __name__ == '__main__':
    main()
