"""Link matching/build/obj with VC6's link.exe and compare the layout with the original.

  python -I matching/tools/link_vc6.py [--vc C:/VC6SP5] [--no-link]

Output: <vc>/link/windas.exe + .map (outside the repo; NEVER run it). Import libraries for the three
Sony/generator DLLs are made by linking tiny dummy DLLs with stubs/*.def, so VTG32 imports by name
and the other two by ordinal, as in the original. The third-party HASP library is
carried over from the owner's exe (make_hasp_obj.py), or stubbed with --stub-hasp.
"""
import argparse, collections, os, re, shutil, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib
ap = argparse.ArgumentParser(); ap.add_argument('--vc', default='C:/VC6SP5'); ap.add_argument('--rtm', default='C:/Program Files (x86)/Microsoft Visual Studio', help='VC6 without SP5: its linker (8168) made the VTG32/QDMGEN32/TRANSDLL import libraries, per the Rich header'); ap.add_argument('--period-crt', default='C:/SP5/os/system/msvcrt.dll'); ap.add_argument('--no-link', action='store_true'); ap.add_argument('--stub-hasp', action='store_true'); a = ap.parse_args()
vc = os.path.abspath(a.vc); L = os.path.join(vc, 'link'); V = os.path.join(vc, 'VC98'); os.makedirs(L, exist_ok=True)
env = dict(os.environ); env['PATH'] = V + r'\Bin;' + vc + r'\MSDev98\Bin;' + env['PATH']
env['INCLUDE'] = V + r'\Include;' + V + r'\MFC\Include'; env['LIB'] = V + r'\Lib;' + V + r'\MFC\Lib'
def period_linker():
    """link.exe sorts import-table pieces with qsort from MSVCRT.dll, and ties come out differently with
    Windows 10's MSVCRT (7.0) than with the 2000 one (6.00.8797, on the SP5 CD in os/system). Make a private
    copy of link.exe that loads the SP5 DLL under another name. Nothing in Windows or Program Files changes."""
    dst = os.path.join(V, 'Bin', 'link_p.exe'); dll = os.path.join(V, 'Bin', 'MSVCR6.dll')
    if not os.path.exists(dll): shutil.copyfile(a.period_crt, dll)
    if not os.path.exists(dst):
        b = open(os.path.join(V, 'Bin', 'link.exe'), 'rb').read()
        assert b.count(b'MSVCRT.dll\0') == 1
        open(dst, 'wb').write(b.replace(b'MSVCRT.dll\0', b'MSVCR6.dll\0'))
    return 'link_p.exe'


def run(*c, bin=V + r'\Bin', env=env):
    p = subprocess.run((bin + '\\' + c[0],) + c[1:], cwd=L, env=env, capture_output=True, text=True, errors='replace')
    if p.returncode: print(' '.join(c)[:200]); print((p.stdout + p.stderr)[:3000])
    return p.returncode
RB = os.path.join(os.path.abspath(a.rtm), 'VC98', 'Bin'); RE = dict(env); RE['PATH'] = RB + ';' + os.path.join(os.path.abspath(a.rtm), 'Common', 'MSDev98', 'Bin') + ';' + os.environ['PATH']
OBJ = os.path.join(mlib.M, 'build', 'obj')
if not a.no_link:
    for f in os.listdir(OBJ):
        if f.endswith('.obj'): shutil.copy2(os.path.join(OBJ, f), L)
    need = collections.defaultdict(set)
    for f in os.listdir(OBJ):
        if f.endswith('.obj'):
            for m in re.finditer(rb'(?<![\w@?])_(?:_imp__)?_?([A-Za-z]\w*)@(\d+)(?=\0)', open(os.path.join(OBJ, f), 'rb').read()): need[m.group(1).decode()].add(int(m.group(2)))
    libs = []
    for dll in ('vtg32', 'transdll', 'qdmgen32'):
        ex = []
        for l in open(os.path.join(mlib.R, 'stubs', dll + '.def'), encoding='latin-1'):
            m = re.match(r'\s+(\w+)\s+@(\d+)', l.split(';')[0])
            if m: ex.append((m.group(1), int(m.group(2))))
        if dll == 'vtg32':  # filler exports: they only give the five real names the name-table indexes (hints) of the original DLL
            ex += [(n, 0) for n in ['VTGA_%02d' % i for i in range(0x34)] + ['VTGFile_q'] + ['VTG_A%02d' % i for i in range(0x95 - 0x38)] + ['VTG_D%02d' % i for i in range(0xa7 - 0x96)]]
        with open(os.path.join(L, dll + '.c'), 'w') as c:
            for n, o in ex:
                k = max(need.get(n, {0})) // 4
                c.write('int __stdcall %s(%s){return 0;}\n' % (n, ','.join('int a%d' % i for i in range(k)) or 'void'))
        open(os.path.join(L, dll + '.def'), 'w').write('EXPORTS\n' + ''.join('  %s\n' % n if dll == 'vtg32' else '  %s @%d NONAME\n' % (n, o) for n, o in ex))
        run('cl.exe', '/nologo', '/c', '/W0', dll + '.c'); run('link.exe', '/nologo', '/dll', '/noentry', '/nodefaultlib', '/def:' + dll + '.def', '/out:' + {'vtg32': 'VTG32.DLL', 'transdll': 'TRANSDLL.DLL'}.get(dll, 'QDMGEN32.dll'), '/implib:' + dll + '.lib', dll + '.obj', *(['/link50compat'] if dll == 'transdll' else []), bin=RB, env=RE)
        if dll == 'transdll':   # the Rich header shows 20 unstamped objects: Astro's .lib predates @comp.id (VC5 or older)
            f = os.path.join(L, 'transdll.lib'); b = bytearray(open(f, 'rb').read()); q = b.find(b'@comp.id')
            while q >= 0: b[q + 8:q + 12] = b'\0' * 4; q = b.find(b'@comp.id', q + 8)
            open(f, 'wb').write(b)
        libs.append(dll + '.lib')
    if not a.stub_hasp:
        subprocess.run([sys.executable, '-I', os.path.join(mlib.M, 'tools', 'make_hasp_obj.py'), os.path.join(L, 'hasp.obj')], check=True)
    else: shutil.copy2(os.path.join(mlib.M, 'src', 'stub_hasp.c'), L); run('cl.exe', '/nologo', '/c', '/MD', 'stub_hasp.c')
    import csv
    first = {}  # link order = address order in tu_map.csv (three file names are not in Sony's alphabetical order)
    for r in csv.DictReader(open(os.path.join(mlib.M, 'tu_map.csv'), encoding='utf-8')):
        if not r['tu_name'].endswith('.cpp'): continue
        t = r['tu_name'][:-4]; first[t] = min(first.get(t, 1 << 32), int(r['function_addr'], 16))
    order = sorted(first, key=first.get); order.insert(next(i for i, t in enumerate(order) if t.lower() > 'rowcursor'), 'rowcursor')
    order.insert(next(i for i, t in enumerate(order) if t.lower() > 'stdafx'), '_stdafx')
    shutil.copy2(os.path.join(mlib.M, 'original.res'), L)
    rc = run(period_linker(), '/nologo', '/subsystem:windows', '/incremental:no', '/machine:I386', '/map:windas.map', '/out:windas.exe',
             *libs, *[t + '.obj' for t in order], *(['stub_hasp.obj'] if a.stub_hasp else ['hasp1.obj', 'hasp2.obj']), 'original.res')
    print('link exit', rc)
    if rc: raise SystemExit(1)
    # The link date is the only thing that can't come from the source: use the original's (30 Sep 2002).
    f = os.path.join(L, 'windas.exe'); b = bytearray(open(f, 'rb').read()); q = struct.unpack_from('<I', b, 60)[0] + 8
    o = open(mlib.EXE, 'rb').read(); b[q:q + 4] = o[q:q + 4]; open(f, 'wb').write(b)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
d = open(os.path.join(L, 'windas.exe'), 'rb').read(); e, = struct.unpack_from('<I', d, 60); n, = struct.unpack_from('<H', d, e + 6); o = e + 24 + struct.unpack_from('<H', d, e + 20)[0]
for i in range(n):
    s = d[o + 40 * i:o + 40 * i + 40]; print('  %-8s vsize %6x va %6x raw %6x' % ((s[:8].rstrip(b'\0').decode(),) + struct.unpack_from('<III', s, 8)))
import hashlib
h = [hashlib.sha256(x).hexdigest() for x in (open(mlib.EXE, 'rb').read(), d)]
print('sha256 original', h[0]); print('sha256 ours    ', h[1]); print('IDENTICAL' if h[0] == h[1] else 'DIFFERENT')
