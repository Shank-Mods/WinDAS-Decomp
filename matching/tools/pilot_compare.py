"""Per-function comparison of a matching-source TU against the original (pilot helper).

  python -I matching/tools/pilot_compare.py matching/src/Comm.cpp [matching/src/obj/Comm.obj] [--md] [--diff=0x<addr>]

Reads the `// Original: 0x<addr> <size>` tags in the .cpp, finds the function defined right
after each tag, picks its symbol in the .obj (decorated-name match, overloads by arity) and reports:
  bytes%  : compare.py's byte match under the reloc masks (strict; frame offsets count)
  insn%   : compare.py's instruction similarity (difflib over masked instruction bytes)
  shape%  : instruction similarity after normalising what a compiler version changes but source
            does not: [ebp-N] local slots -> [ebp-L], jump/call targets, relocated immediates,
            trailing int3 padding. A low shape% points at a source difference (statement order,
            branch structure, types); a high shape% with low bytes% means frame layout / codegen.
Tags with no definition before the next tag (compiler-generated COMDATs) are listed as 'n/a'.
"""
import difflib, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone
import mlib

HERE = os.path.dirname(os.path.abspath(__file__))
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
TAG = re.compile(r'//\s*Original:\s*0x([0-9a-fA-F]+)\s+(\d+)')
DEF = re.compile(r'^(?:[A-Za-z_][\w\s\*&]*?\s+[\*&]*)?((?:\w+::)?~?\w+)\s*\(([^)]*)\)\s*(?:const)?\s*(?::.*)?$')


def parse_cpp(path):
    lines = open(path, encoding='latin-1').read().splitlines()
    out = []
    for i, l in enumerate(lines):
        m = TAG.search(l)
        if not m:
            continue
        addr, size = int(m.group(1), 16), int(m.group(2))
        name = params = None
        for l2 in lines[i + 1:i + 6]:
            if TAG.search(l2):
                break
            d = DEF.match(l2.strip())
            if d and not l2.strip().startswith(('//', 'return', 'if', 'for', 'while')):
                name, params = d.group(1), d.group(2).strip()
                break
        out.append((addr, size, name, params))
    return out


def demangle(sym):
    """'?Name@Class@@...' -> ('Class::Name', nparams>0?). Enough for the pilot's plain classes."""
    m = re.match(r'^\?\?([01])(\w+)@@(.*)$', sym)
    if m:
        cls = m.group(2)
        return ('%s::%s%s' % (cls, '~' if m.group(1) == '1' else '', cls), not m.group(3).endswith('XZ'))
    m = re.match(r'^\?(\w+)@(\w+)@@(.*)$', sym)
    if m:
        return ('%s::%s' % (m.group(2), m.group(1)), not m.group(3).endswith('XZ'))
    m = re.match(r'^\?(\w+)@@(.*)$', sym)
    if m:
        return (m.group(1), not m.group(2).endswith('XZ'))
    return (sym.lstrip('_'), None)


def pick(coff, name, params):
    has = bool(params) and params != 'void'
    cands = []
    for s in coff.function_symbols():
        q, p = demangle(s['name'])
        if q == name or (('::' not in name) and q.split('::')[-1] == name):
            cands.append((s['name'], p))
    if len(cands) > 1:
        cands = [c for c in cands if c[1] is None or c[1] == has] or cands
    return cands[0][0] if len(cands) == 1 else None


REG = re.compile(r'\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bx)\b')


def norm(data, mask):
    """Normalised instruction list. Besides slots/targets/relocs it folds known VC6 <-> MSVC 14
    idioms that carry no source information:
      - 'xor r,r ; mov r8,byte ptr [m]' (VC6 zero-extend) == 'movzx r,byte ptr [m]' (MSVC 14)
      - movzx/movsx -> movx, register names -> r (VC6 does 16-bit short arithmetic, MSVC 14 32-bit)
      - 'and r8h, imm8' (VC6 byte-op mask) == 'and r32, imm32'
      - a 'cmp' right after 'and r, single-bit' and before jcc (MSVC 14 drops it)
    """
    out = []
    ins_list = [i for i in md.disasm(bytes(data), 0) if i.mnemonic not in ('int3', 'nop')]
    k = 0
    while k < len(ins_list):
        ins = ins_list[k]
        mn, t = ins.mnemonic, ins.op_str
        if mn == 'xor' and k + 1 < len(ins_list):
            a = t.split(', ')
            nx = ins_list[k + 1]
            if len(a) == 2 and a[0] == a[1] and nx.mnemonic == 'mov' and 'byte ptr' in nx.op_str \
                    and nx.op_str.split(',')[0].strip()[0] == a[0][1]:
                ins, mn, t = nx, 'movzx', nx.op_str
                k += 1
        if any(mask[ins.address:ins.address + ins.size]):
            t = re.sub(r'0x[0-9a-f]+|\b\d+\b', 'R', t)
        t = re.sub(r'\[ebp - (0x[0-9a-f]+|\d+)\]', '[ebp-L]', t)
        if mn == 'and' and re.match(r'^[abcd]h, ', t):
            imm = int(t.split(', ')[1], 0)
            t = 'r, 0x%x' % (0xffffffff & ~((~imm & 0xff) << 8))
        if mn == 'cmp' and out and out[-1].startswith('and ') and k + 1 < len(ins_list) \
                and ins_list[k + 1].mnemonic.startswith('j'):
            k += 1
            continue
        if mn.startswith('j') or mn == 'call':
            t = 'T'
            mn = 'jcc' if mn not in ('jmp', 'call') else mn
        if mn in ('movzx', 'movsx'):
            mn = 'movx'
        t = REG.sub('r', t).replace('word ptr', 'ptr').replace('dword ptr', 'ptr').replace('dptr', 'ptr')
        out.append(mn + ' ' + t)
        k += 1
    return out


def target(addr):
    f = mlib.find_function('0x%x' % addr)
    base = mlib.target_base(f)
    return open(base + '.bin', 'rb').read(), open(base + '.mask', 'rb').read()


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    mdout = '--md' in sys.argv
    cpp = args[0]
    obj = args[1] if len(args) > 1 else os.path.join(os.path.dirname(cpp), 'obj',
                                                     os.path.splitext(os.path.basename(cpp))[0] + '.obj')
    coff = mlib.Coff(obj)
    rows = []
    for addr, size, name, params in parse_cpp(cpp):
        if not name:
            rows.append((addr, size, '(compiler-generated)', 'n/a', '', '', '', ''))
            continue
        sym = pick(coff, name, params)
        if not sym:
            rows.append((addr, size, name, 'no symbol', '', '', '', ''))
            continue
        r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'compare.py'), obj, '0x%x' % addr, '--sym', sym],
                           capture_output=True, text=True, encoding='utf-8', errors='replace')
        bm = re.search(r'bytes\s*:\s*([\d.]+)%', r.stdout)
        im = re.search(r'insns\s*:\s*([\d.]+)%', r.stdout)
        vm = re.search(r'verdict\s*:\s*(\w+)', r.stdout)
        tb, tm = target(addr)
        cb, cm, _, _ = coff.extract(sym)
        a, b = norm(tb, tm), norm(cb, cm)
        shape = difflib.SequenceMatcher(None, a, b, autojunk=False).ratio() * 100
        if ('--diff=0x%x' % addr) in sys.argv:
            print('\n'.join(difflib.unified_diff(a, b, 'target', 'candidate', n=2, lineterm='')))
        rows.append((addr, size, name, 'ok', bm.group(1) if bm else '?', im.group(1) if im else '?',
                     '%.1f' % shape, vm.group(1) if vm else '?'))
    if mdout:
        print('| addr | size | function | compiled | bytes % | insn % | shape % | verdict |')
        print('|---|---|---|---|---|---|---|---|')
        for r in rows:
            print('| 0x%x | %d | %s | %s | %s | %s | %s | %s |' % r)
    else:
        for r in rows:
            print('0x%x %5d %-40s %-10s bytes %6s  insn %6s  shape %6s  %s' % r)


if __name__ == '__main__':
    main()
