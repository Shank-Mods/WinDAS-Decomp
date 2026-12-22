"""Per-function codegen/data-reference features for Track A (TU map + flags).

python -I matching/tools/tu_features.py <out.json>
Writes a JSON list: addr, size, name, prologue kind, this-spill, regs used, data refs, call targets.
"""
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(__file__))
from tu_common import Img, load_functions
import capstone
from capstone import x86

def analyze(im, fs):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    out = []
    for f in fs:
        a, n = f['addr'], f['size']
        if im.sec(a) not in ('.text',) or n <= 0:
            continue
        ins = list(md.disasm(bytes(im.b(a, n)), a))
        feat = dict(addr=a, size=n, name=f['name'])
        mn = [i.mnemonic + ' ' + i.op_str for i in ins[:8]]
        feat['head'] = mn[:6]
        pk = 'none'
        if len(ins) >= 2 and ins[0].mnemonic == 'push' and ins[0].op_str == 'ebp' and ins[1].op_str == 'ebp, esp':
            pk = 'ebp'
            if len(ins) >= 4 and ins[2].mnemonic == 'push' and ins[2].op_str == '0xffffffff':
                pk = 'ebp_eh'
        feat['prologue'] = pk
        feat['this_spill'] = any(i.mnemonic == 'mov' and i.op_str.startswith('dword ptr [ebp - ') and i.op_str.endswith('], ecx') for i in ins[:12])
        regs = collections.Counter()
        drefs, calls, imms = [], [], []
        for i in ins:
            for r in ('esi', 'edi', 'ebx'):
                if r in i.op_str:
                    regs[r] += 1
            for op in i.operands:
                v = None
                if op.type == x86.X86_OP_IMM:
                    v = op.imm & 0xffffffff
                elif op.type == x86.X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0:
                    v = op.mem.disp & 0xffffffff
                elif op.type == x86.X86_OP_MEM and op.mem.disp:
                    v = op.mem.disp & 0xffffffff
                if v is None:
                    continue
                s = im.sec(v)
                if i.mnemonic == 'call' and s == '.text':
                    calls.append(v)
                elif s in ('.rdata', '.data', '_TEXT_HA') or (s == '.text' and i.mnemonic in ('push', 'mov', 'lea')):
                    drefs.append(v)
        feat['regs'] = dict(regs)
        feat['drefs'] = sorted(set(drefs))
        feat['calls'] = sorted(set(calls))
        feat['ninsn'] = len(ins)
        feat['mnem'] = dict(collections.Counter(i.mnemonic for i in ins))
        out.append(feat)
    return out

if __name__ == '__main__':
    im = Img(); fs = load_functions()
    res = analyze(im, fs)
    json.dump(res, open(sys.argv[1], 'w'))
    print(len(res))
