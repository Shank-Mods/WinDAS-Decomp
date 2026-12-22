"""Track A: per-TU codegen statistics used to infer cl flags (see matching/flags.md).

python -I matching/tools/flags_check.py
Counts, per TU of tu_map.py: functions, EBP frames, EH prologs, this-spills (mov [ebp-x],ecx), store->reload pairs
(mov [ebp-x],r ; mov r2,[ebp-x] on the next instruction = no register allocation), esi/edi/ebx use outside
rep-movs / EH saves, calls to the CRT string functions (not inlined), movsx vs movzx byte loads, 0xCCCCCCCC fills,
_chkesp-style calls, 'leave' epilogues.
"""
import sys, os, re, bisect, collections
sys.path.insert(0, os.path.dirname(__file__))
from tu_common import Img, load_functions
import tu_map
import capstone

def main():
    im = Img()
    fs = load_functions()
    starts = [t[0] for t in tu_map.TUS]
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    iat = {}
    for e in im.pe.DIRECTORY_ENTRY_IMPORT:
        for imp in e.imports:
            iat[imp.address] = imp.name.decode() if imp.name else f'ord{imp.ordinal}'
    thunk = {}
    for f in fs:
        if f['size'] == 6 and bytes(im.b(f['addr'], 2)) == b'\xff\x25':
            thunk[f['addr']] = iat.get(im.u32(f['addr'] + 2), '?')
    S = collections.defaultdict(collections.Counter)
    for f in fs:
        a = f['addr']
        if not (0x401000 <= a < 0x4494ac) or f['size'] <= 0 or f['name'].startswith('Catch_'):
            continue
        t = bisect.bisect_right(starts, a) - 1
        ins = list(md.disasm(bytes(im.b(a, f['size'])), a))
        if not ins:
            continue
        c = S[t]
        c['func'] += 1
        c['insn'] += len(ins)
        if len(ins) > 1 and ins[0].op_str == 'ebp' and ins[1].op_str == 'ebp, esp':
            c['ebp_frame'] += 1
        if len(ins) > 3 and ins[2].mnemonic == 'push' and ins[2].op_str in ('-1', '0xffffffff'):
            c['eh_prolog'] += 1
        if any(i.mnemonic == 'mov' and re.match(r'dword ptr \[ebp - (?:0x)?[0-9a-f]+\], ecx$', i.op_str) for i in ins[:16]):
            c['this_spill'] += 1
        for i, j in zip(ins, ins[1:]):
            m = re.match(r'(\w+ ptr \[ebp - (?:0x)?[0-9a-f]+\]), (\w+)$', i.op_str)
            if i.mnemonic == 'mov' and m and j.mnemonic in ('mov', 'movsx', 'movzx') and j.op_str.endswith(', ' + m.group(1)):
                c['store_reload'] += 1
        for i in ins:
            if i.mnemonic == 'movsx' and 'byte ptr' in i.op_str:
                c['movsx_byte'] += 1
            if i.mnemonic == 'movzx' and 'byte ptr' in i.op_str:
                c['movzx_byte'] += 1
            if i.mnemonic == 'leave':
                c['leave'] += 1
            if '0xcccccccc' in i.op_str:
                c['cccc_fill'] += 1
            if i.mnemonic.startswith('rep') or i.mnemonic.startswith('repne'):
                c[i.mnemonic] += 1
            if i.mnemonic == 'call' and i.op_str.startswith('0x'):
                v = int(i.op_str, 16)
                n = thunk.get(v)
                if n in ('strcpy', 'strlen', 'strcmp', 'strcat', 'memcpy', 'memset', 'strncpy', '_mbscmp', 'strncmp'):
                    c['call_' + n] += 1
            if i.mnemonic == 'call' and i.op_str.startswith('dword ptr [0x'):
                v = int(i.op_str[11:-1], 16)
                n = iat.get(v)
                if n in ('strcpy', 'strlen', 'strcmp', 'strcat', 'memcpy', 'malloc', '_mbscmp', 'strncpy', 'sprintf', '_ftol'):
                    c['icall_' + n] += 1
    keys = ['func', 'ebp_frame', 'eh_prolog', 'this_spill', 'store_reload', 'insn', 'movsx_byte', 'movzx_byte',
            'leave', 'cccc_fill', 'rep movsd', 'repne scasb']
    print('tu  ' + ' '.join(f'{k[:11]:>11}' for k in keys) + '  name')
    tot = collections.Counter()
    for t in sorted(S):
        c = S[t]
        tot.update(c)
        print(f'{t+1:3} ' + ' '.join(f'{c[k]:11}' for k in keys) + '  ' + tu_map.TUS[t][1][:40])
    print('all ' + ' '.join(f'{tot[k]:11}' for k in keys))
    print('\nCRT string-function calls (thunk or IAT):', {k: v for k, v in tot.items() if k.startswith(('call_', 'icall_'))})

if __name__ == '__main__':
    main()
