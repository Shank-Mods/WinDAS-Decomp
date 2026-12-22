"""Write a COFF object carrying the third-party HASP library from the owner's own windas.exe.

  python -I matching/tools/make_hasp_obj.py <dir/hasp.obj>     writes hasp1.obj and hasp2.obj

The HASP API objects (Aladdin; .text 0x44674b..0x4494ab plus its data section "_TEXT_HA" at 0x461000)
is a vendor library that WinDAS links, not Sony source, so it is carried over byte for byte. Its
absolute addresses are left as they are in the original, so it is only right when everything else
lands at the original addresses. The output is derived from the original exe: never commit it.
"""
import struct, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib
d = open(mlib.EXE, 'rb').read(); B = 0x400000
TXT, END = 0x44674b, 0x4494ac
IMPORTS = {'GetModuleHandleA': '_GetModuleHandleA@4', 'GetProcAddress': '_GetProcAddress@8', 'LoadLibraryA': '_LoadLibraryA@4'}
e, = struct.unpack_from('<I', d, 60); n, = struct.unpack_from('<H', d, e + 6); o = e + 24 + struct.unpack_from('<H', d, e + 20)[0]
for i in range(n):
    if d[o + 40 * i:o + 40 * i + 8] == b'_TEXT_HA': vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 40 * i + 8)
text = bytearray(d[TXT - B:END - B]); rel = []
for at in range(len(text) - 5):   # calls to the import thunks (jmp [IAT] -> hint/name)
    if d[TXT - B + at] != 0xe8: continue
    t = at + 5 + struct.unpack_from('<i', d, TXT - B + at + 1)[0] + TXT - B
    if not 0x1000 <= t < 0x4f000 or d[t:t + 2] != b'\xff\x25': continue
    q = struct.unpack_from('<I', d, struct.unpack_from('<I', d, t + 2)[0] - B)[0]; name = d[q + 2:d.index(b'\0', q + 2)].decode('latin-1')
    if name in IMPORTS: text[at + 1:at + 5] = b'\0' * 4; rel.append((at + 1, 1 + list(IMPORTS).index(name)))
data = d[rp:rp + vs]
SPLIT = 0x4467a4   # two objects: the 88-byte C entry point, then (4-byte aligned, 1 pad byte) the library proper


def coff(sections, symbols, relocs):
    """sections: [(name, bytes, flags)], symbols: [(name, value, section)], relocs of section 1: [(offset, symbol index)]"""
    strs = b''; tab = b''
    for n, v, sec in symbols:
        b = n.encode()
        if len(b) <= 8: f = b.ljust(8, b'\0')
        else: f = struct.pack('<II', 0, 4 + len(strs)); strs += b + b'\0'
        tab += f + struct.pack('<IhHBB', v, sec, 0x20, 2, 0)
    p = 20 + 40 * len(sections); hdr = b''; body = b''; rp = p + sum(len(x[1]) for x in sections)
    for k, (n, b, fl) in enumerate(sections):
        hdr += n + struct.pack('<IIIIIIHHI', 0, 0, len(b), p + len(body), rp if k == 0 and relocs else 0, 0, len(relocs) if k == 0 else 0, 0, fl); body += b
    r = b''.join(struct.pack('<IIH', a, k, 20) for a, k in relocs)
    return struct.pack('<HHIIIHH', 0x14c, len(sections), 0, rp + len(r), len(symbols), 0, 0) + hdr + body + r + tab + struct.pack('<I', 4 + len(strs)) + strs


cut = SPLIT - TXT; out = sys.argv[1][:-4]
open(out + '1.obj', 'wb').write(coff([(b'.text\0\0\0', bytes(text[:cut - 1]), 0x60100020)], [('_hasp', 0, 1), ('_hasp_main', 0, 0)], []))
open(out + '2.obj', 'wb').write(coff([(b'.text\0\0\0', bytes(text[cut:]), 0x60300020), (b'_TEXT_HA', data, 0xC0500040)],
                                    [('_hasp_main', 0, 1)] + [(x, 0, 0) for x in IMPORTS.values()], [(a - cut, k) for a, k in rel]))
print('hasp objs: text %x + %x, data %x' % (cut - 1, len(text) - cut, len(data)))
