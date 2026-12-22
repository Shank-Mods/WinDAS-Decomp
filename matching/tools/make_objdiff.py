"""Write matching/objdiff.json (objdiff project config; objdiff reads COFF).

  python -I matching/tools/make_objdiff.py

One unit per translation unit from tu_map.csv:
  target_path  targets/delink_tu/obj/<TU>.obj   (delinked original, tools/ghidra/run_delink.ps1)
  base_path    build/obj/<TU>.obj               (your VC6 compile of src_match/<TU>.cpp)
TUs whose per-TU delink failed get one unit per function instead (targets/delink/obj/<addr>_<name>.obj),
with base_path build/obj/<TU>.obj for each. All paths are relative to matching/ (objdiff's project dir).
"""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib


def main():
    tu = mlib.load_tu_map()
    fs = mlib.functions()
    by_tu = {}
    for f in fs:
        t = tu.get(f['addr'])
        if t and not t.startswith('['):
            by_tu.setdefault(t, []).append(f)
    units = []
    for t in sorted(by_tu, key=lambda t: min(f['addr'] for f in by_tu[t])):
        stem = mlib.safe(os.path.splitext(os.path.basename(t))[0])
        base = 'build/obj/%s.obj' % stem
        tobj = 'targets/delink_tu/obj/%s.obj' % stem
        meta = {'source_path': 'src_match/%s' % t, 'complete': False}
        if os.path.exists(os.path.join(mlib.M, tobj)):
            units.append({'name': stem, 'target_path': tobj, 'base_path': base, 'metadata': meta})
        else:
            for f in by_tu[t]:
                fb = os.path.basename(mlib.target_base(f))
                units.append({'name': '%s/%s' % (stem, fb), 'target_path': 'targets/delink/obj/%s.obj' % fb,
                              'base_path': base, 'metadata': meta})
    cfg = {
        '$schema': 'https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json',
        'build_base': False,
        'build_target': False,
        'watch_patterns': ['src_match/**/*.cpp', 'src_match/**/*.h', 'build/obj/*.obj'],
        'units': units,
    }
    json.dump(cfg, open(os.path.join(mlib.M, 'objdiff.json'), 'w', encoding='utf-8'), indent=2)
    print('objdiff.json: %d units (%d TUs)' % (len(units), len(by_tu)))


if __name__ == '__main__':
    main()
