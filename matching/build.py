"""Build windas.exe from matching/src and compare it with your own copy.

  python -I matching/build.py [--vc C:/VC6SP5] [--vc6 <installed VC6 without a service pack>]

Needs original/windas/windas.exe (yours) and the folder made by matching/tools/setup_vc6.py. See BUILDING.md.
"""
import argparse, hashlib, os, shutil, subprocess, sys
M = os.path.dirname(os.path.abspath(__file__)); T = os.path.join(M, 'tools'); sys.path.insert(0, T)
import mlib
WANT = 'ed95aef64492e49ef7e24b596041217bc27cc4da8e1bfbad01fbbc4a562655e9'
ap = argparse.ArgumentParser()
ap.add_argument('--vc', default='C:/VC6SP5'); ap.add_argument('--vc6', default='C:/Program Files (x86)/Microsoft Visual Studio')
a = ap.parse_args()
if not os.path.exists(mlib.EXE): sys.exit('Put your windas.exe in original/windas/ first (see BUILDING.md).')
if hashlib.sha256(open(mlib.EXE, 'rb').read()).hexdigest() != WANT:
    sys.exit('%s is not the version this source matches (another release, or a modified exe).\nExpected SHA-256 %s' % (mlib.EXE, WANT))
def run(tool, *x):
    if subprocess.run([sys.executable, '-I', os.path.join(T, tool), *x]).returncode: sys.exit(tool + ' failed')
run('res_roundtrip.py', 'extract')
run('build_vc6.py', '--vc', a.vc, '--tag', '_build')
O = os.path.join(M, 'build', 'obj'); shutil.copyfile(os.path.join(O, '_stdafx_build.obj'), os.path.join(O, '_stdafx.obj'))
run('link_vc6.py', '--vc', a.vc, '--rtm', a.vc6)
out = os.path.join(M, 'build', 'windas.exe'); shutil.copyfile(os.path.join(a.vc, 'link', 'windas.exe'), out)
same = hashlib.sha256(open(out, 'rb').read()).hexdigest() == WANT
print('\nBuilt', out, '-', 'identical to the original' if same else 'NOT identical: run matching/tools/exe_diff.py to see where')
sys.exit(not same)
