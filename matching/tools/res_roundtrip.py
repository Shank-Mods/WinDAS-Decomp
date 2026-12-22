"""Resource round trip for the matching build.

  python -I matching/tools/res_roundtrip.py extract            write matching/original.res
  python -I matching/tools/res_roundtrip.py compare <file.res> compare a compiled .res with the original .rsrc

extract: every resource of windas.exe.bak's .rsrc (type/name/lang/bytes, original order) as a binary
Win32 .res file that VC6's link.exe accepts directly (cvtres runs implicitly), i.e. the fallback when
the .rc doesn't recompile byte-identically. Memory flags are not stored in a PE, so the .res uses
rc's defaults (0x1030 for most types, 0x1010 for icons/cursors, 0x0030 for group icon/cursor); the
linker ignores them.

compare: resource by resource (type, name, language), reports missing/extra resources and, for
differing data, the size and the first differing offset. Exit code 0 only if identical.
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib

RT = {1: 'CURSOR', 2: 'BITMAP', 3: 'ICON', 4: 'MENU', 5: 'DIALOG', 6: 'STRING', 7: 'FONTDIR', 8: 'FONT',
      9: 'ACCELERATOR', 10: 'RCDATA', 11: 'MESSAGETABLE', 12: 'GROUP_CURSOR', 14: 'GROUP_ICON',
      16: 'VERSION', 17: 'DLGINCLUDE', 19: 'PLUGPLAY', 20: 'VXD', 21: 'ANICURSOR', 22: 'ANIICON',
      23: 'HTML', 24: 'MANIFEST', 240: 'DLGINIT', 241: 'TOOLBAR'}
OUT = os.path.join(mlib.M, 'original.res')


def tname(t):
    return RT.get(t, t) if isinstance(t, int) else t


def pe_resources(path=mlib.EXE):
    import pefile
    pe = pefile.PE(path)
    out = []
    for te in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        t = te.id if te.id is not None else str(te.name)
        for ne in te.directory.entries:
            n = ne.id if ne.id is not None else str(ne.name)
            for le in ne.directory.entries:
                d = le.data.struct
                out.append((d.OffsetToData, (t, n, le.id, pe.get_data(d.OffsetToData, d.Size))))
    # data order = the order of the original .res file (cvtres keeps it), not directory order
    return [r for _, r in sorted(out, key=lambda x: x[0])]


def _id(v):
    if isinstance(v, int):
        return struct.pack('<HH', 0xFFFF, v)
    return v.encode('utf-16-le') + b'\0\0'


def write_res(res, path):
    blob = bytearray(struct.pack('<II', 0, 32) + _id(0) + _id(0) + struct.pack('<IHHII', 0, 0, 0, 0, 0))
    for t, n, lang, data in res:
        hdr = _id(t) + _id(n)
        if len(hdr) % 4:
            hdr += b'\0' * (4 - len(hdr) % 4)
        flags = 0x1010 if t in (1, 3) else 0x0030 if t in (12, 14) else 0x1030
        hdr += struct.pack('<IHHII', 0, flags, lang, 0, 0)
        blob += struct.pack('<II', len(data), 8 + len(hdr)) + hdr + data
        while len(blob) % 4:
            blob += b'\0'
    open(path, 'wb').write(blob)


def read_res(path):
    d = open(path, 'rb').read()
    out = []
    o = 0
    while o + 8 <= len(d):
        size, hsize = struct.unpack_from('<II', d, o)
        p = o + 8

        def rid(p):
            if struct.unpack_from('<H', d, p)[0] == 0xFFFF:
                return struct.unpack_from('<H', d, p + 2)[0], p + 4
            e = p
            while d[e:e + 2] != b'\0\0':
                e += 2
            return d[p:e].decode('utf-16-le').upper(), e + 2
        t, p = rid(p)
        n, p = rid(p)
        p = (p + 3) & ~3
        _, flags, lang, _, _ = struct.unpack_from('<IHHII', d, p)
        data = d[o + hsize:o + hsize + size]
        if not (t == 0 and n == 0 and size == 0):
            out.append((t, n, lang, data))
        o = (o + hsize + size + 3) & ~3
    return out


def compare(path):
    a = {(t, n, l): d for t, n, l, d in pe_resources()}
    b = {(t if isinstance(t, int) else t.upper(), n if isinstance(n, int) else n.upper(), l): d
         for t, n, l, d in read_res(path)}
    keys = sorted(set(a) | set(b), key=lambda k: (str(k[0]).zfill(5), str(k[1]).zfill(5), k[2]))
    same = diff = 0
    for k in keys:
        lab = '%-12s %-14s lang %04x' % (tname(k[0]), k[1], k[2])
        if k not in b:
            print('MISSING in .res : ' + lab + ' (%d bytes)' % len(a[k]))
            diff += 1
        elif k not in a:
            print('EXTRA in .res   : ' + lab + ' (%d bytes)' % len(b[k]))
            diff += 1
        elif a[k] == b[k]:
            same += 1
        else:
            x, y = a[k], b[k]
            i = next((i for i in range(min(len(x), len(y))) if x[i] != y[i]), min(len(x), len(y)))
            print('DIFFERS         : %s  orig %d bytes, .res %d bytes, first diff at +0x%x (orig %s / res %s)' % (
                lab, len(x), len(y), i, x[i:i + 8].hex(), y[i:i + 8].hex()))
            diff += 1
    print('%d identical, %d different/missing/extra (of %d original resources)' % (same, diff, len(a)))
    return 0 if diff == 0 else 1


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'compare':
        sys.exit(compare(sys.argv[2]))
    res = pe_resources()
    write_res(res, OUT)
    back = read_res(OUT)
    assert back == [(t if isinstance(t, int) else t.upper(), n if isinstance(n, int) else n.upper(), l, d)
                    for t, n, l, d in res], 'round trip of original.res failed'
    print('wrote %s: %d resources, %d bytes (re-read OK)' % (OUT, len(res), os.path.getsize(OUT)))


if __name__ == '__main__':
    main()
