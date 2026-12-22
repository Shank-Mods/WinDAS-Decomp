"""Stack-slot solver for VC6 /Od frames.

  python -I matching/tools/slots.py <TU> 0x<addr>          table: local, bucket, our slot, original slot, advice
  python -I matching/tools/slots.py --names <lo> [hi]      plausible names whose bucket is lo..hi
  python -I matching/tools/slots.py --hash name [name...]  bucket of each name

RULE (found by experiment, exact on ~2400 random names, 5..300 locals per function):
  h = 0; for c in name: h = (h<<2) + (h>>4) + c   (32 bit);  bucket = (h ^ h>>16) & 15
  Within one scope the locals get slots from [ebp-4] downward in ascending bucket order; in the same
  bucket the LAST declared comes first. The function's outermost scope comes first, then nested
  scopes in source order, then compiler temporaries ($T). Unreferenced locals get a slot too.
  So the names decide the frame layout: a name is only possible if its bucket fits.
Needs the .asm listing that build_vc6.py writes next to the .obj.
"""
import collections, difflib, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlib, compare, pilot_compare as pc
VOC = '''i j k n m x y z a b c d e f g h l p q r s t u v w ii jj nn ret rc res result ans err error status stat flag flg
idx index num cnt count len length size pos no id code val value data dat buf buff buffer str string tmp temp work wk ptr
line row col rows cols item sel cur next prev old new_ first last start end begin top left right bottom width height
file fp fname path name title msg text mes message key block blk addr adr reg bit byte word high low hi lo max min sum total
total2 loop step mode type kind level offset ofs off base src dst from to in out rect rc1 rct rt font pt point dc pDC pDoc
pWnd pDlg dlg wnd pView pFrame hWnd hdc ar arc ex e1 cf ofn bRet nRet iRet lRet dwRet wRet bOk ok bResult nResult nIndex nCount
nLen nSize nPos nNo nID nVal nData nRow nCol nItem nSel nMax nMin iCnt iNum iRow iCol iPos iLen szBuf szTmp szFile strTmp strBuf
strFile strName strMsg strPath strText strLine strData str1 str2 s1 s2 buf1 buf2 tmp1 tmp2 i1 i2 n1 n2 a1 a2 b1 b2 c1 c2 p1 p2
pBuf pData pStr pTmp ch chr cc cs css sts dt dl wdata bdata rdata sdata cmd cmdNo func fnc fact freq hf vf fh fv hz clk time tm
timing pattern pat port com comm mdl model chs chassis proc prc prm param para arg opt sw swt lp lpt rtn retn rtc check chk find found
flag1 flag2 cnt1 cnt2 idx1 idx2 num1 num2 ret1 ret2 len1 len2 pos1 pos2 bFlag bFind bFound bErr bSave bLoad'''.split()


def vh(s):
    v = 0
    for c in s: v = ((v << 2) + (v >> 4) + ord(c)) & 0xffffffff
    return (v ^ (v >> 16)) & 15


def locals_of(tu, sym):
    cur = []
    for l in open(os.path.join(mlib.M, 'build', 'obj', tu + '.asm'), encoding='latin-1'):
        m = re.match(r'(\S+)\$?(\d*) = (-?\d+)\s*$', l)
        m = re.match(r'(_[A-Za-z_]\w*\$\d*|\$T\d+|__\$\w+\$) = (-?\d+)\s*$', l)
        if m: cur.append((m.group(1), int(m.group(2)))); continue
        m = re.match(r'(\S+)\s+PROC', l)
        if m:
            if m.group(1) == sym: return cur
            cur = []
    return []


def main():
    a = sys.argv[1:]
    if a[0] == '--hash':
        for n in a[1:]: print(n, vh(n))
        return
    if a[0] == '--names':
        lo = int(a[1]); hi = int(a[2]) if len(a) > 2 else lo
        for b in range(lo, hi + 1): print('%2d:' % b, ' '.join(n for n in VOC if vh(n) == b))
        return
    tu, addr = a[0], int(a[1], 16)
    co = mlib.Coff(os.path.join(mlib.M, 'build', 'obj', tu + '.obj'))
    t = [x for x in pc.parse_cpp(os.path.join(mlib.M, 'src', tu + '.cpp')) if x[0] == addr][0]
    sym = pc.pick(co, t[2], t[3]); tb, tm = pc.target(addr); cb, cm, rels, _ = co.extract(sym)
    S = re.compile(r'\[ebp - (0x[0-9a-f]+|\d+)\]')
    A = compare.disasm(tb, tm); B = compare.disasm(cb, cm)
    def key(x, mask):
        s = S.sub('[L]', x[3]); s = re.sub(r'^(j\w+|call) 0x[0-9a-f]+$', r'\1', s)
        return re.sub(r'0x[0-9a-f]+|\b\d+\b', 'R', s) if any(mask[x[0]:x[0] + x[1]]) else s
    ka = [key(x, tm) for x in A]; kb = [key(x, cm) for x in B]
    vote = collections.defaultdict(collections.Counter)
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, ka, kb, autojunk=False).get_opcodes():
        if op != 'equal': continue
        for k in range(i2 - i1):
            x, y = S.search(A[i1 + k][3]), S.search(B[j1 + k][3])
            if x and y: vote[-int(y.group(1), 0)][-int(x.group(1), 0)] += 1
    fa = next((x[3] for x in A if x[3].startswith('sub esp')), '-'); fb = next((x[3] for x in B if x[3].startswith('sub esp')), '-')
    print('%s  frame original: %s  ours: %s  length %d / %d' % (t[2], fa, fb, len(tb), len(cb)))
    rows = []
    for n, off in locals_of(tu, sym):
        if off >= 0 or n.startswith('__$'): continue
        m = re.match(r'_(\w+)\$(\d*)$', n); nm = m.group(1) if m else n; nested = bool(m and m.group(2))
        v = vote.get(off); tgt = v.most_common(1)[0][0] if v else None
        rows.append([nm, 'temp' if not m else 'nested' if nested else 'outer', vh(nm) if m else -1, off, tgt, dict(v) if v and len(v) > 1 else ''])
    outer = sorted([r for r in rows if r[1] == 'outer' and r[4]], key=lambda r: -r[4])
    best = []  # longest non-decreasing bucket run = names that can stay
    for i, r in enumerate(outer):
        c = max([b for b, j in zip(best, range(i)) if outer[j][2] <= r[2]], key=len, default=[]); best.append(c + [i])
    keep = set(max(best, key=len, default=[])); adv = {}
    for i, r in enumerate(outer):
        if i not in keep:
            lo = max([outer[j][2] for j in keep if j < i], default=0); hi = min([outer[j][2] for j in keep if j > i], default=15)
            adv[id(r)] = 'RENAME to bucket %d..%d' % (lo, hi)
    print('%-22s %-7s %6s %7s %9s  %s' % ('local', 'scope', 'bucket', 'ours', 'original', 'advice (outer scope) / conflicting votes'))
    for r in sorted(rows, key=lambda r: -(r[4] or -99999)):
        print('%-22s %-7s %6s %7d %9s  %s %s' % (r[0], r[1], r[2] if r[2] >= 0 else '', r[3], r[4] if r[4] else '?', adv.get(id(r), '' if r[3] == r[4] else 'moves'), r[5]))
    used = {r[4] for r in rows}
    miss = sorted({-int(m.group(1), 0) for x in A for m in [S.search(x[3])] if m} - used - {-4, -12}, reverse=True)
    if miss: print('original slots with no local of ours (or partial/member access):', miss)


if __name__ == '__main__': main()
