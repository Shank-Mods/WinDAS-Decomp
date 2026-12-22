"""Automatic local renaming so VC6's name-hash slot order (slots.py RULE) equals the original's.

  python -I matching/tools/autoslot.py [--tu A,B] [--rounds 6]

For every function that does not match yet: map our slots to the original's, find the locals that are
out of order, rename each to the most similar readable name with a fitting bucket, rebuild with VC6 and
keep the change only if that function's byte match rises and no other function of the TU drops.
Works per TU in parallel, each in its own staging folder. The names it picks satisfy the layout; they
are not proven to be Sony's.
"""
import collections, difflib, os, re, subprocess, sys
from concurrent.futures import ProcessPoolExecutor, as_completed
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib, slots as S, compare, pilot_compare as pc, score_vc6 as sc
HERE = os.path.dirname(os.path.abspath(__file__))
KW = set('int do if for new try char long short float double void struct class this return case else while break switch const static BOOL'.split())


SYN = {k: v for g in ('ret bRet nRet result bResult nResult ans err status nStatus bStatus nErr bErr nAns rc res rtn nRtn bRtn bOk nRc retval bSuccess bRes nRes iRet lRet',
    'i j k n m idx index nIdx nIndex no cnt loop ii jj ix', 'count cnt nCnt nCount num nNum total nTotal', 'buf buff buffer work wk tmp temp szBuf szTmp szWork szBuff',
    'str strTmp strBuf strWork strText msg strMsg string s mes strMes', 'pos nPos ptr point nPoint idx nIdx nIndex nOffset', 'len nLen nSize size nLength length',
    'wait nWait nTime nDelay delay nTimer nMsec nSleep', 'data nData nValue value val nVal wData bData') for v in [g.split()] for k in {re.sub('^(sz|str|n|b|l|i)(?=[A-Z])', '', x).lower() for x in v}}


def build(tu):
    r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'build_vc6.py'), '--tu', tu, '--tag', '_a_' + tu], capture_output=True, text=True)
    return 'ok 1 / 1' in r.stdout


def table(tu, addr):
    """[(name, scope, bucket, ours, original)] by the same alignment slots.py prints."""
    co = mlib.Coff(os.path.join(mlib.M, 'build', 'obj', tu + '.obj'))
    t = [x for x in pc.parse_cpp(os.path.join(mlib.M, 'src', tu + '.cpp')) if x[0] == addr][0]
    sym = pc.pick(co, t[2], t[3])
    if not sym: return []
    tb, tm = pc.target(addr); cb, cm, _, _ = co.extract(sym)
    R = re.compile(r'\[ebp - (0x[0-9a-f]+|\d+)\]'); A = compare.disasm(tb, tm); B = compare.disasm(cb, cm)
    def key(x, m):
        s = re.sub(r'^(j\w+|call) 0x[0-9a-f]+$', r'\1', R.sub('[L]', x[3]))
        return re.sub(r'0x[0-9a-f]+|\b\d+\b', 'R', s) if any(m[x[0]:x[0] + x[1]]) else s
    vote = collections.defaultdict(collections.Counter)
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, [key(x, tm) for x in A], [key(x, cm) for x in B], autojunk=False).get_opcodes():
        if op == 'equal':
            for k in range(i2 - i1):
                x, y = R.search(A[i1 + k][3]), R.search(B[j1 + k][3])
                if x and y: vote[-int(y.group(1), 0)][-int(x.group(1), 0)] += 1
    out = []
    for n, off in S.locals_of(tu, sym):
        m = re.match(r'_(\w+)\$(\d*)$', n)
        if off >= 0 or not m or m.group(1) == 'this' or n.startswith('__$'): continue
        v = vote.get(off)
        if v: out.append((m.group(1), 'nested' if m.group(2) else 'outer', S.vh(m.group(1)), off, v.most_common(1)[0][0]))
    return out


def groups(rows):
    """locals per scope: outer, then nested runs (a run = consecutive slots with rising buckets)."""
    g = [[r for r in rows if r[1] == 'outer']]
    cur = []
    for r in sorted((r for r in rows if r[1] == 'nested'), key=lambda r: -r[3]):
        if cur and r[2] < cur[-1][2]: g.append(cur); cur = []
        cur.append(r)
    return [x for x in g + [cur] if len(x) > 1]


def stem(n): return re.sub(r'\d+$', '', n)


def cands(name, lo, hi, taken):
    pre = re.match(r'^(sz|str|p|n|b|l|dw|w|i|h|f|d|c|by)(?=[A-Z])', name); pre = pre.group(1) if pre else ''
    body = name[len(pre):]; base = stem(name)
    pool = set(S.VOC)
    for b in {body, stem(body)}:
        if b:
            for p in {pre, '', 'n', 'l', 'i', 'the', 'cur', 'tmp'}: pool.add(p + (b[0].upper() + b[1:] if p else b[0].lower() + b[1:]))
    for suf in ['1', '2', '3', '0', '4', '5', 's', 'Tmp', 'Buf', 'Val', 'No', 'Data', 'Str', 'Cur', 'New', 'Old', 'Num', 'Work', 'Cnt', 'Idx', '_', 'A', 'B', 'X']:
        pool.add(base + suf)
    if pre:
        for v in 'Buf Tmp Data Val No Str Name Text Work Line Msg File Num Cnt Idx Pos Len Item Cur Ret Code Type Mode Flag Size Max Min Row Col Sel Out In Src Dst'.split(): pool.add(pre + v)
    ok = [n for n in pool if lo <= S.vh(n) <= hi and n not in taken and n not in KW and re.match(r'^[A-Za-z_]\w*$', n)]
    def sc_(n):
        s = difflib.SequenceMatcher(None, n.lower(), name.lower()).ratio()
        return s + (0.4 if pre and n.startswith(pre) and n[len(pre):len(pre) + 1].isupper() else 0) + (0.3 if stem(n) == base else 0) \
            - (0.3 if len(name) <= 2 and len(n) > 2 else 0) - (0.5 if re.search(r'(_|X|A|B|New|Old|Cur|Val)$', n) and not n in S.VOC else 0) \
            - (0.4 if re.search(r'(Ret|Flag|Wait|Pos)(No|Buf|Str|Data|Work|Num)$', n) else 0) + (0.55 if n in SYN.get(stem(body).lower(), ()) else 0)
    return sorted(ok, key=lambda n: (-sc_(n), n))


def plan(rows, text):
    ids = set(re.findall(r'[A-Za-z_]\w*', text)); ren = {}
    dup = collections.Counter(r[0] for r in rows)
    for g in groups(rows):
        g = sorted(g, key=lambda r: -r[4]); best = []
        for i, r in enumerate(g):   # longest run that may keep its names (ties need care: strict or same current order)
            c = max([b for j, b in enumerate(best) if g[j][2] < r[2] or (g[j][2] == r[2] and g[j][3] > r[3])], key=len, default=[])
            best.append(c + [i])
        keep = max(best, key=len); prev = -1; fixed = dict((i, g[i][2]) for i in keep)
        for i, r in enumerate(g):
            if i in fixed: prev = fixed[i]; continue
            if dup[r[0]] > 1: prev = max(prev, 0); continue
            hi = min([fixed[j] for j in fixed if j > i], default=16); gap = sum(1 for j in range(i, len(g)) if j not in fixed and j < min([k for k in fixed if k > i], default=len(g)))
            lo2, hi2 = prev + 1, hi - 1 - (gap - 1)
            c = cands(r[0], lo2, max(lo2, min(hi2, 15)), ids | set(ren.values())) if lo2 <= 15 else []
            if not c: continue
            ren[r[0]] = c[0]; prev = S.vh(c[0])
    return ren


def apply(text, ren):
    # strings and comments stay as they are; members (.x ->x ::x) are not locals
    tok = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\n]*|/\*.*?\*/|(?:\.|->|::)\s*[A-Za-z_]\w*|[A-Za-z_]\w*', re.S)
    return tok.sub(lambda m: ren.get(m.group(0), m.group(0)), text)


def score(tu): return {r[0]: r for r in sc.one(tu)[1]}


def work(tu, rounds):
    p = os.path.join(mlib.M, 'src', tu + '.cpp'); done = []
    if not build(tu): return tu, 'build failed', []
    cur = score(tu); start = sum(1 for r in cur.values() if r[3] in ('matched', 'paired'))
    for _ in range(rounds):
        any_ = False
        for addr in [a for a, r in cur.items() if r[3] in ('near', 'wip')]:
            src = open(p, 'rb').read().decode('latin-1')
            m = re.search(r'//\s*Original:\s*0x0*%x\b' % addr, src)
            n = re.search(r'//\s*Original:\s*0x', src[m.end():]); a, b = m.start(), m.end() + n.start() if n else len(src)
            rows = table(tu, addr)
            if all(r[3] == r[4] for r in rows): continue
            ren = plan(rows, src[a:b])
            for trial in ([ren] + [{k: v} for k, v in ren.items()] if len(ren) > 1 else [ren]):
                if not trial: continue
                open(p, 'wb').write((src[:a] + apply(src[a:b], trial) + src[b:]).encode('latin-1'))
                new = score(tu) if build(tu) else None
                if new and new[addr][4] > cur[addr][4] and all(new.get(k, (0,) * 6)[4] >= r[4] for k, r in cur.items()):
                    done.append('0x%x %s: %.1f -> %.1f  %s' % (addr, new[addr][2], cur[addr][4], new[addr][4], ', '.join('%s->%s' % x for x in trial.items())))
                    cur = new; any_ = True; break
                open(p, 'wb').write(src.encode('latin-1'))
        if not any_: break
    build(tu)
    return tu, '%d -> %d of %d' % (start, sum(1 for r in cur.values() if r[3] in ('matched', 'paired')), len(cur)), done


if __name__ == '__main__':
    a = sys.argv; tus = a[a.index('--tu') + 1].split(',') if '--tu' in a else sorted(f[:-4] for f in os.listdir(sc.SRC) if f.endswith('.cpp') and f != 'rowcursor.cpp')
    rounds = int(a[a.index('--rounds') + 1]) if '--rounds' in a else 6
    with ProcessPoolExecutor(12) as ex:
        for f in as_completed([ex.submit(work, t, rounds) for t in tus]):
            tu, s, d = f.result(); print(tu, s, flush=True); [print('   ', x, flush=True) for x in d]
