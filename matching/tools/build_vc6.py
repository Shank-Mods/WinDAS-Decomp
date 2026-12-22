"""Compile every matching/src TU with VC6 SP5 and the original flags (flags.md), in parallel.

  python -I matching/tools/build_vc6.py [--vc C:/VC6SP5] [--tu A,B] [--jobs 8]

Sources are staged in <vc>/work, because VC6 tools fail near the 260-character path limit.
Objects and logs are copied to matching/build/obj (gitignored), where compare.py expects them.
<vc> is VC98 + MSDev98/Bin of VC6 with SP5 applied: cl 12.00.8804, c1xx 8964, c2 8966.
"""
import argparse, os, re, shutil, struct, subprocess
from concurrent.futures import ThreadPoolExecutor
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
ap = argparse.ArgumentParser()
ap.add_argument('--vc', default='C:/VC6SP5'); ap.add_argument('--tu', default=''); ap.add_argument('--jobs', type=int, default=8)
ap.add_argument('--tag', default='', help='private staging folder; use one per agent so parallel builds do not collide')
a = ap.parse_args()
vc = os.path.abspath(a.vc); W = os.path.join(vc, 'work' + a.tag); S = os.path.join(W, 'src'); O = os.path.join(W, 'obj')
os.makedirs(S, exist_ok=True); os.makedirs(O, exist_ok=True)
src = os.path.join(R, 'matching', 'src'); out = os.path.join(R, 'matching', 'build', 'obj'); os.makedirs(out, exist_ok=True)
for f in os.listdir(src):
    if os.path.isfile(os.path.join(src, f)) and (not a.tu or not f.endswith('.cpp') or f[:-4] in a.tu.split(',')): shutil.copy2(os.path.join(src, f), S)
shutil.copy2(os.path.join(R, 'src', 'ui', 'resource.h'), S)
# The dongle passwords are not in the repo: read them from the owner's exe (g_haspPasswords, 0x45a514).
exe = os.path.join(R, 'original', 'windas', 'windas.exe.bak'); p = (0, 0)
if not os.path.exists(exe): exe = exe[:-4]
if os.path.exists(exe): p = struct.unpack_from('<2i', open(exe, 'rb').read(), 0x5a514)
else: print('no original exe: HASP_PASS1/2 set to 0, so the result cannot be identical')
open(os.path.join(S, 'hasp_pass.h'), 'w').write('#define HASP_PASS1 0x%x\n#define HASP_PASS2 0x%x\n' % p)
V = os.path.join(vc, 'VC98'); env = dict(os.environ)
env['PATH'] = ';'.join([V + r'\Bin', vc + r'\MSDev98\Bin', env['PATH']])
env['INCLUDE'] = ';'.join([V + r'\ATL\Include', V + r'\Include', V + r'\MFC\Include'])
env['LIB'] = ';'.join([V + r'\Lib', V + r'\MFC\Lib']); env.pop('CL', None)
F = '/nologo /MD /W3 /GX /Od /D WIN32 /D NDEBUG /D _WINDOWS /D _AFXDLL /D _MBCS /c'.split()
def cl(tu, extra, name):
    obj = os.path.join(O, tu + '.obj')
    if os.path.exists(obj): os.remove(obj)
    p = subprocess.run([V + r'\Bin\CL.EXE', *F, '/FAs', '/Fa' + obj[:-4] + '.asm', '/I' + S, *extra, '/Fo' + obj, name], cwd=S, env=env,
                       capture_output=True, text=True, errors='replace')
    open(os.path.join(out, tu + '.log'), 'w').write(p.stdout + p.stderr)
    dst = os.path.join(out, tu + '.obj')
    if os.path.exists(dst): os.remove(dst)
    if p.returncode == 0:
        shutil.copy2(obj, dst); shutil.copy2(obj[:-4] + '.asm', dst[:-4] + '.asm')
    return tu, p.returncode, [l for l in (p.stdout + p.stderr).splitlines() if re.search(r'error', l)]
pch = os.path.join(O, 'windas.pch')
open(os.path.join(S, '_pch.cpp'), 'w').write('#include "stdafx.h"\n')
r = cl('_stdafx' + a.tag, ['/Ycstdafx.h', '/Fp' + pch], '_pch.cpp')
if r[1]: raise SystemExit('PCH failed:\n' + '\n'.join(r[2][:20]))
tus = sorted(f[:-4] for f in os.listdir(src) if f.endswith('.cpp'))
if a.tu: tus = [t for t in tus if t in a.tu.split(',')]
with ThreadPoolExecutor(a.jobs) as ex:
    res = list(ex.map(lambda t: cl(t, ['/Yustdafx.h', '/Fp' + pch], t + '.cpp'), tus))
for t, c, e in res:
    if c: print(f'FAIL {t}: {len(e)} errors'); [print('   ', l[:200]) for l in e[:4]]
print(f'ok {sum(1 for x in res if not x[1])} / {len(res)}')
raise SystemExit(any(x[1] for x in res))
