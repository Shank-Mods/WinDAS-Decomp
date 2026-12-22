"""Shared helpers for Track C matching tools (targets, compare, status).

- Img:            the original windas.exe.bak, mapped (read only; never written).
- functions():    the function list with names, sizes and a library/app classification.
- Coff:           a minimal COFF .obj reader (sections, symbols, relocations), enough for
                  MSVC 6 / MSVC 14 x86 objects and the delinker's output.

Run everything with `python -I`. The original exe is untrusted input: it is only parsed.
"""
import csv, os, re, struct

R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
M = os.path.join(R, 'matching')
EXE = os.path.join(R, 'original', 'windas', 'windas.exe.bak')   # an untouched backup wins over windas.exe
if not os.path.exists(EXE): EXE = EXE[:-4]
FUNCS_CSV = os.path.join(R, 'decomp', 'functions.csv')
NAMES_TSV = os.path.join(R, 'ghidra', 'names.tsv')
TU_MAP = os.path.join(M, 'tu_map.csv')
TARGETS = os.path.join(M, 'targets')

# --------------------------------------------------------------------------- image

class Img:
    def __init__(self, path=EXE):
        import pefile
        self.pe = pefile.PE(path, fast_load=False)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.mem = self.pe.get_memory_mapped_image()
        self.size = len(self.mem)
        self.secs = {}
        for s in self.pe.sections:
            n = s.Name.rstrip(b'\0').decode('latin-1')
            self.secs[n] = (self.base + s.VirtualAddress, self.base + s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData))
        # base relocations: set of VAs holding a 32-bit absolute address (HIGHLOW)
        self.relocs = set()
        if hasattr(self.pe, 'DIRECTORY_ENTRY_BASERELOC'):
            for blk in self.pe.DIRECTORY_ENTRY_BASERELOC:
                for e in blk.entries:
                    if e.type == 3:
                        self.relocs.add(self.base + e.rva)

    def b(self, va, n):
        o = va - self.base
        return bytes(self.mem[o:o + n])

    def u32(self, va):
        return struct.unpack('<I', self.b(va, 4))[0]

    def sec(self, va):
        for n, (a, e) in self.secs.items():
            if a <= va < e:
                return n
        return None

    def in_image(self, va):
        return self.base <= va < self.base + self.size

    def cstr(self, va, maxn=400):
        d = self.b(va, maxn)
        i = d.find(b'\0')
        return d[:i] if i >= 0 else None

# --------------------------------------------------------------------------- functions

# Library / not-compiled-by-us ranges in .text (docs/names_session5.md "Library code").
HASP_RANGE = (0x4467a4, 0x449c74)      # Aladdin HASP envelope + API, statically linked .obj
CRT_RANGE = (0x449c74, 0x44a100)       # CRT/MFC startup helpers, atexit, eh vector iterators, _chkstk, WinMain
# Ghidra split some SEH cleanup tails into their own "functions"; they belong to the function before them.
SPLIT_TAILS = {0x40452c, 0x404787, 0x4048f3, 0x40572c, 0x405987, 0x405af3, 0x40a21c, 0x40a477,
               0x40a5e3, 0x42254c, 0x4227a7, 0x422913, 0x419500, 0x4219bc, 0x421d95, 0x4222c4,
               0x42a2d3}  # 0x42a2d3: FindKeyFile (0x42a16b) second loop, split by Ghidra
# MFC classes whose small inline members were emitted out of line into app TUs (afx*.inl).
MFC_CLASSES = {'CWnd', 'CTime', 'CObject', 'CString', 'CScrollBar', 'CListBox', 'CComboBox',
               'CProgressCtrl', 'CFont', 'CMenu', 'CGdiObject', 'CFileException', 'CDocument',
               'CButton', 'CToolBar', 'CStatic', 'CRect', 'CFormView', 'CFileDialog', 'CException',
               'CEdit', 'CDialog', 'CCommonDialog', 'CArchive', 'CRichEditView', 'CMiniDockFrameWnd',
               'CCmdTarget', 'CFrameWnd', 'CView', 'CWinApp', 'CPoint', 'CSize', 'CDC'}
# ClassWizard-generated ActiveX wrappers (compiled from app sources, mostly unused methods).
WRAPPER_CLASSES = {'CMSFlexGrid', 'COleFont', 'CPicture'}
WRAPPER_RANGES = [(0x4190e8, 0x4192c3), (0x428372, 0x42a16b), (0x42a6e0, 0x42a783)]


def load_names():
    names = {}
    if os.path.exists(NAMES_TSV):
        for line in open(NAMES_TSV, encoding='utf-8'):
            p = line.rstrip('\n').split('\t')
            if len(p) >= 2 and p[0]:
                names[int(p[0], 16)] = (p[1], p[2] if len(p) > 2 else '')
    return names


def load_tu_map():
    """addr -> tu (source file) from Track A's tu_map.csv, if it exists. Column names are guessed
    flexibly: an address column (addr/address/va/start) and a tu/file/source column."""
    m = {}
    if not os.path.exists(TU_MAP):
        return m
    with open(TU_MAP, encoding='utf-8', newline='') as f:
        rd = csv.DictReader(f)
        cols = [c.lower() for c in (rd.fieldnames or [])]
        acol = next((c for c in rd.fieldnames if c.lower() in ('addr', 'address', 'va', 'start', 'func_addr', 'function_addr')), None)
        tcol = next((c for c in rd.fieldnames if c.lower() in ('tu', 'file', 'source', 'src', 'obj', 'tu_name')), None)
        if not acol or not tcol:
            return m
        for r in rd:
            try:
                m[int(r[acol].replace('0x', ''), 16)] = r[tcol]
            except (ValueError, AttributeError):
                pass
    return m


def safe(name):
    return re.sub(r'[^A-Za-z0-9_]', '_', name.replace('::', '__').replace('~', 'dtor_'))[:80]


def functions(include_all=False):
    """Return a list of dicts: addr, name (best: names.tsv qualified name, else Ghidra's), size,
    cls, kind. kind is one of:
       app        app code compiled from WinDAS sources (the matching target)
       wrapper    ClassWizard ActiveX wrapper (app source, but generated)
       mfc-inline MFC header inline emitted out of line (comes free if flags match)
       hasp / crt / split-tail / thunk / external / eh-funclet   (not matched)
    include_all=False returns only app/wrapper/mfc-inline."""
    names = load_names()
    out = []
    for r in csv.DictReader(open(FUNCS_CSV, encoding='utf-8')):
        a = int(r['address'], 16)
        nm = names.get(a, (r['name'], ''))[0]
        conf = names.get(a, ('', ''))[1]
        cls = nm.split('::')[0] if '::' in nm else ''
        if r['thunk'] == 'true':
            kind = 'thunk'
        elif r['external'] == 'true':
            kind = 'external'
        elif re.match(r'(Catch|Unwind)', r['name']):
            kind = 'eh-funclet'
        elif HASP_RANGE[0] <= a < HASP_RANGE[1]:
            kind = 'hasp'
        elif CRT_RANGE[0] <= a < CRT_RANGE[1] or r['name'] == 'entry':
            kind = 'crt'
        elif a in SPLIT_TAILS:
            kind = 'split-tail'
        elif cls in MFC_CLASSES:
            kind = 'mfc-inline'
        elif cls in WRAPPER_CLASSES or any(lo <= a < hi for lo, hi in WRAPPER_RANGES):
            kind = 'wrapper'
        elif r['block'] != '.text':
            kind = 'other'
        else:
            kind = 'app'
        d = dict(addr=a, name=nm, conf=conf, size=int(r['size']), cls=cls, kind=kind, ghidra=r['name'])
        if include_all or kind in ('app', 'wrapper', 'mfc-inline'):
            out.append(d)
    out.sort(key=lambda d: d['addr'])
    return out


def target_base(f):
    return os.path.join(TARGETS, '%08x_%s' % (f['addr'], safe(f['name'])))


def find_function(spec, include_all=True):
    """spec: hex address (0x40.. or 40..), or a (qualified) name / Ghidra name / substring."""
    fs = functions(include_all=include_all)
    s = spec.lower().replace('0x', '')
    if re.fullmatch(r'[0-9a-f]{6,8}', s):
        a = int(s, 16)
        for f in fs:
            if f['addr'] == a:
                return f
    for key in ('name', 'ghidra'):
        hits = [f for f in fs if f[key] == spec]
        if len(hits) == 1:
            return hits[0]
    hits = [f for f in fs if spec in f['name']]
    if len(hits) == 1:
        return hits[0]
    if hits:
        raise SystemExit('ambiguous: ' + ', '.join('%08x %s' % (f['addr'], f['name']) for f in hits[:10]))
    raise SystemExit('function not found: ' + spec)

# --------------------------------------------------------------------------- COFF

IMAGE_REL_I386 = {0x0000: 'ABSOLUTE', 0x0006: 'DIR32', 0x0007: 'DIR32NB', 0x000A: 'SECTION',
                  0x000B: 'SECREL', 0x0014: 'REL32', 0x000C: 'TOKEN', 0x000D: 'SECREL7'}
REL_WIDTH = {0x0006: 4, 0x0007: 4, 0x0014: 4, 0x000A: 2, 0x000B: 4, 0x000C: 4, 0x000D: 1}


class Coff:
    """Minimal COFF object reader. Supports regular and /bigobj headers."""

    def __init__(self, path):
        self.path = path
        d = self.d = open(path, 'rb').read()
        sig = struct.unpack_from('<HH', d, 0)
        if sig == (0, 0xFFFF):  # bigobj
            (self.machine,) = struct.unpack_from('<H', d, 6)
            nsec, = struct.unpack_from('<I', d, 44)
            self.symptr, self.nsyms = struct.unpack_from('<II', d, 48)
            shoff = 56
            self.symsize = 20
        else:
            self.machine, nsec, _, self.symptr, self.nsyms, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
            shoff = 20 + opt
            self.symsize = 18
        self.strtab_off = self.symptr + self.nsyms * self.symsize
        self.sections = []
        for i in range(nsec):
            o = shoff + 40 * i
            name = d[o:o + 8].rstrip(b'\0').decode('latin-1')
            vsize, vaddr, rsize, rptr, relptr, lnptr, nrel, nln, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
            if name.startswith('/'):
                name = self._str(int(name[1:]))
            nrel_real = nrel
            if ch & 0x01000000 and nrel == 0xFFFF:  # IMAGE_SCN_LNK_NRELOC_OVFL
                nrel_real = struct.unpack_from('<I', d, relptr)[0]
            relocs = []
            for k in range(nrel_real):
                ro = relptr + 10 * k
                va, si, ty = struct.unpack_from('<IIH', d, ro)
                relocs.append((va, si, ty))
            if ch & 0x01000000 and nrel == 0xFFFF:
                relocs = relocs[1:]
            data = d[rptr:rptr + rsize] if rptr else b'\0' * rsize
            self.sections.append(dict(index=i + 1, name=name, size=rsize, data=data, relocs=relocs,
                                      chars=ch, comdat=None))
        self.symbols = {}  # index -> dict
        i = 0
        while i < self.nsyms:
            o = self.symptr + i * self.symsize
            raw = d[o:o + 8]
            if raw[:4] == b'\0\0\0\0':
                name = self._str(struct.unpack_from('<I', raw, 4)[0])
            else:
                name = raw.rstrip(b'\0').decode('latin-1')
            if self.symsize == 20:
                value, secn, typ, scl, naux = struct.unpack_from('<IiHBB', d, o + 8)
            else:
                value, secn, typ, scl, naux = struct.unpack_from('<IhHBB', d, o + 8)
            sym = dict(index=i, name=name, value=value, section=secn, type=typ, storage=scl, naux=naux)
            self.symbols[i] = sym
            if scl == 3 and naux and secn > 0 and value == 0 and name == self.sections[secn - 1]['name']:
                ao = o + self.symsize
                ln, nr, nl, chk, num, sel = struct.unpack_from('<IHHIHB', d, ao)
                self.sections[secn - 1]['comdat'] = sel or None
            i += 1 + naux

    def _str(self, off):
        e = self.d.find(b'\0', self.strtab_off + off)
        return self.d[self.strtab_off + off:e].decode('latin-1')

    def function_symbols(self):
        """Symbols that look like functions (type 0x20) or any external/static symbol in a code section."""
        out = []
        skip = ('.', '$', '??_C@', '__unwindfunclet$', '__ehhandler$', '__catch$', '__tryend$', 'LAB_',
                '__tryblocktable$', '__unwindtable$', '__ehfuncinfo$', '__catchsym$',
                'Catch_', 'Catch@')  # delinked objs: Ghidra's catch-block pseudo-functions stay inside the parent
        skip_names = {'FUN_%08x' % a for a in SPLIT_TAILS}
        for s in self.symbols.values():
            if s['section'] > 0 and (s['storage'] == 2 or (s['storage'] == 3 and s['type'] == 0x20)) \
                    and not s['name'].startswith(skip) and s['name'] not in skip_names:
                sec = self.sections[s['section'] - 1]
                if sec['chars'] & 0x20:  # IMAGE_SCN_CNT_CODE
                    out.append(s)
        return out

    def extract(self, symname):
        """Return (bytes, mask, relocs, sym) for a function symbol. The function's extent is from its
        value to the next symbol in the same section (or section end). mask[i]=1 means 'ignore'."""
        cands = [s for s in self.function_symbols() if s['name'] == symname]
        if not cands:
            # loose match: undecorated substring
            cands = [s for s in self.function_symbols() if symname in s['name'] or symname in undecorate_guess(s['name'])]
        if not cands:
            raise KeyError(symname)
        if len(cands) > 1:
            exact = [s for s in cands if undecorate_guess(s['name']) == symname]
            if len(exact) == 1:
                cands = exact
            else:
                raise KeyError('ambiguous: ' + ', '.join(s['name'] for s in cands[:8]))
        s = cands[0]
        sec = self.sections[s['section'] - 1]
        starts = sorted(x['value'] for x in self.function_symbols() if x['section'] == s['section'] and x['value'] > s['value'])
        end = starts[0] if starts else sec['size']
        data = sec['data'][s['value']:end]
        mask = bytearray(len(data))
        rels = []
        for va, si, ty in sec['relocs']:
            if s['value'] <= va < end:
                w = REL_WIDTH.get(ty, 4)
                off = va - s['value']
                for k in range(off, min(off + w, len(data))):
                    mask[k] = 1
                tgt = self.symbols.get(si, {}).get('name', '?%d' % si)
                rels.append((off, IMAGE_REL_I386.get(ty, hex(ty)), tgt))
        return data, bytes(mask), rels, s


def undecorate_guess(name):
    """Cheap undecoration for matching names: ?Foo@CBar@@QAEXXZ -> CBar::Foo, _foo -> foo."""
    if name.startswith('??'):
        m = re.match(r'\?\?([0-9A-Z_])([^@]*)@', name)
        if m:
            op, cl = m.group(1), m.group(2)
            if op == '0':
                return cl + '::' + cl
            if op == '1':
                return cl + '::~' + cl
            return cl + '::operator' + op
        return name
    if name.startswith('?'):
        m = re.match(r'\?([^@]+)@([^@]*)@', name)
        if m:
            fn, cl = m.group(1), m.group(2)
            return (cl + '::' + fn) if cl else fn
        return name
    if name.startswith('_') or name.startswith('@'):
        return name[1:].split('@')[0]
    return name
