"""Create / refresh matching/matching.csv: one row per function the matching build must produce.

Columns: addr, name, size, class, tu, rebuilt_portable, match_status, notes
  size              bytes of the emitted unit to match (targets/index.csv span: body + EH funclets,
                    __ehhandler stub, jump tables; trailing int3 padding excluded)
  class             C++ class from the qualified name (blank for free functions)
  tu                source file from matching/tu_map.csv (Track A), blank until it exists
  rebuilt_portable  yes if an `// Original: 0x...` tag for the address exists under src/
  match_status      todo | wip | near | matched | skip   (kept across refreshes)
  notes             kept across refreshes; new rows get the function kind if it isn't plain app code

Usage:
  python -I matching/tools/update_status.py                      refresh (keeps status/notes)
  python -I matching/tools/update_status.py --set 0x40dab2 matched ["note"]
  python -I matching/tools/update_status.py --check <obj> <func> [--sym S]
        run compare.py and set match_status from its verdict (MATCH->matched, NEAR->near, DIFF->wip)
  python -I matching/tools/update_status.py --summary
"""
import csv, glob, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib

CSV = os.path.join(mlib.M, 'matching.csv')
COLS = ['addr', 'name', 'size', 'class', 'tu', 'rebuilt_portable', 'match_status', 'notes']
STATUSES = ('todo', 'wip', 'near', 'matched', 'skip')


def portable_tags():
    tags = set()
    for f in glob.glob(os.path.join(mlib.R, 'src', '**', '*.*'), recursive=True):
        if f.endswith(('.h', '.hpp', '.c', '.cpp', '.inl')):
            txt = open(f, encoding='utf-8', errors='ignore').read()
            tags |= set(int(x, 16) for x in re.findall(r'Original:\s*0x([0-9a-fA-F]+)', txt))
    return tags


def load():
    rows = {}
    if os.path.exists(CSV):
        for r in csv.DictReader(open(CSV, encoding='utf-8', newline='')):
            rows[int(r['addr'], 16)] = r
    return rows


def save(rows):
    with open(CSV, 'w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, fieldnames=COLS)
        w.writeheader()
        for a in sorted(rows):
            w.writerow(rows[a])


def refresh():
    old = load()
    spans = {}
    idx = os.path.join(mlib.TARGETS, 'index.csv')
    if os.path.exists(idx):
        for r in csv.DictReader(open(idx, encoding='utf-8')):
            spans[int(r['addr'], 16)] = (int(r['end'], 16) - int(r['start'], 16), int(r['tail']))
    tu = mlib.load_tu_map()
    tags = portable_tags()
    rows = {}
    for f in mlib.functions():
        a = f['addr']
        o = old.get(a, {})
        size, tail = spans.get(a, (f['size'], 0))
        note = o.get('notes')
        if note is None:
            bits = []
            if f['kind'] != 'app':
                bits.append(f['kind'])
            if f['conf'] and f['conf'] != 'sure':
                bits.append('name ' + f['conf'])
            note = '; '.join(bits)
        t = tu.get(a, '') if tu else o.get('tu', '')
        rows[a] = {'addr': '0x%08x' % a, 'name': f['name'], 'size': size, 'class': f['cls'], 'tu': t,
                   'rebuilt_portable': 'yes' if a in tags else 'no',
                   'match_status': o.get('match_status', 'todo'), 'notes': note}
    save(rows)
    return rows


def summary(rows):
    from collections import Counter
    c = Counter(r['match_status'] for r in rows.values())
    b = Counter()
    for r in rows.values():
        b[r['match_status']] += int(r['size'])
    tot = sum(b.values())
    print('%d functions, %d bytes' % (len(rows), tot))
    for s in STATUSES:
        print('  %-8s %5d functions %7d bytes (%5.1f%%)' % (s, c[s], b[s], 100.0 * b[s] / tot if tot else 0))
    print('  with tu: %d   rebuilt_portable: %d' % (sum(1 for r in rows.values() if r['tu']),
                                                    sum(1 for r in rows.values() if r['rebuilt_portable'] == 'yes')))


def main():
    a = sys.argv[1:]
    if a and a[0] == '--set':
        rows = load() or refresh()
        f = mlib.find_function(a[1])
        st = a[2]
        if st not in STATUSES:
            raise SystemExit('status must be one of ' + ', '.join(STATUSES))
        r = rows[f['addr']]
        r['match_status'] = st
        if len(a) > 3:
            r['notes'] = a[3]
        save(rows)
        print('%s %s -> %s' % (r['addr'], r['name'], st))
        return
    if a and a[0] == '--check':
        cmd = [sys.executable, '-I', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'compare.py')] + a[1:]
        p = subprocess.run(cmd, capture_output=True, text=True)
        print(p.stdout, end='')
        m = re.search(r'verdict\s*:\s*(\w+)', p.stdout)
        if not m:
            print(p.stderr, end='')
            raise SystemExit('compare failed')
        st = {'MATCH': 'matched', 'NEAR': 'near', 'DIFF': 'wip'}[m.group(1)]
        rows = load() or refresh()
        f = mlib.find_function(a[2])
        rows[f['addr']]['match_status'] = st
        save(rows)
        print('status: %s -> %s' % (f['name'], st))
        return
    rows = refresh() if not (a and a[0] == '--summary') else (load() or refresh())
    summary(rows)


if __name__ == '__main__':
    main()
