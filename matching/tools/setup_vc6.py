"""Make the compiler folder for the matching build from your own Visual C++ 6 and its Service Pack 5.

  python -I matching/tools/setup_vc6.py --sp5 <SP5 folder> [--vc6 <installed VC6>] [--out C:/VC6SP5]

<SP5 folder> is the one with SetupSp5.exe, vc98 and os in it. Only <out> is written; the installed VC6 is not changed.
"""
import argparse, os, shutil, sys
ap = argparse.ArgumentParser()
ap.add_argument('--sp5', required=True); ap.add_argument('--out', default='C:/VC6SP5')
ap.add_argument('--vc6', default='C:/Program Files (x86)/Microsoft Visual Studio')
a = ap.parse_args(); j = os.path.join
need = [j(a.vc6, 'VC98', 'Bin', 'link.exe'), j(a.vc6, 'Common', 'MSDev98', 'Bin'), j(a.sp5, 'vc98', 'bin', 'link.exe'),
        j(a.sp5, 'os', 'system', 'msvcep.dll'), j(a.sp5, 'os', 'system', 'msvcrt.dll')]
miss = [p for p in need if not os.path.exists(p)]
if miss: sys.exit('Not found:\n  ' + '\n  '.join(miss))
if os.path.exists(j(a.out, 'VC98')): sys.exit(j(a.out, 'VC98') + ' already exists; choose another --out')
print('copying Visual C++ 6 ...'); shutil.copytree(j(a.vc6, 'VC98'), j(a.out, 'VC98'))
shutil.copytree(j(a.vc6, 'Common', 'MSDev98', 'Bin'), j(a.out, 'MSDev98', 'Bin'))
print('applying Service Pack 5 ...'); shutil.copytree(j(a.sp5, 'vc98'), j(a.out, 'VC98'), dirs_exist_ok=True)
B = j(a.out, 'VC98', 'Bin')
shutil.copyfile(j(a.sp5, 'os', 'system', 'msvcep.dll'), j(B, 'C2.DLL'))      # the SP5 code generator, 12.00.8966
shutil.copyfile(j(a.sp5, 'os', 'system', 'msvcrt.dll'), j(B, 'MSVCR6.dll'))  # see period_linker() in link_vc6.py
print('ready:', a.out)
