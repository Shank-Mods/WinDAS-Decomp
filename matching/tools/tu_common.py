"""Shared loader for Track A tools: PE image, function list (decomp/functions.csv + raw names)."""
import csv, os, re, pefile

R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
EXE = os.path.join(R, 'original', 'windas', 'windas.exe.bak')

class Img:
    def __init__(self, path=EXE):
        self.pe = pefile.PE(path, fast_load=False)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.mem = self.pe.get_memory_mapped_image()
        self.secs = {}
        for s in self.pe.sections:
            n = s.Name.rstrip(b'\0').decode()
            self.secs[n] = (self.base + s.VirtualAddress, self.base + s.VirtualAddress + s.Misc_VirtualSize)
    def b(self, va, n):
        o = va - self.base
        return self.mem[o:o + n]
    def u32(self, va):
        return int.from_bytes(self.b(va, 4), 'little')
    def sec(self, va):
        for n, (a, e) in self.secs.items():
            if a <= va < e:
                return n
        return None
    def cstr(self, va, maxn=400):
        d = self.b(va, maxn)
        i = d.find(b'\0')
        return d[:i] if i >= 0 else None

def load_functions():
    names = {}
    for f in os.listdir(os.path.join(R, 'decomp', 'raw')):
        m = re.match(r'([0-9a-f]{8})_(.*)\.c$', f)
        if m:
            names[int(m.group(1), 16)] = m.group(2)
    out = []
    with open(os.path.join(R, 'decomp', 'functions.csv')) as fh:
        for row in csv.DictReader(fh):
            a = int(row['address'], 16)
            out.append(dict(addr=a, size=int(row['size']), name=names.get(a, row['name']),
                            thunk=row['thunk'] == 'true', callers=int(row['callers'] or 0)))
    out.sort(key=lambda r: r['addr'])
    return out

def load_names_md():
    """address -> full name from NAMES.md (first column 0x...)."""
    d = {}
    p = os.path.join(R, 'NAMES.md')
    for line in open(p, encoding='utf-8'):
        m = re.match(r'\|\s*0x([0-9a-fA-F]+)\s*\|\s*`?([^`|]+)`?\s*\|\s*(\w+)', line)
        if m:
            d.setdefault(int(m.group(1), 16), (m.group(2).strip(), m.group(3)))
    return d
