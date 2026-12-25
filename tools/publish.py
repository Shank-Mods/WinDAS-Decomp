"""Build the public snapshot of this repo as one commit on refs/heads/public. Nothing is pushed.

  python -I tools/publish.py ["commit message"]        then: git push origin public:main

The private history stays local. The snapshot leaves out what is not our source: vendor (HASP) code, text copies of
Sony's data files, extracted images, and private working notes. It stops if a dongle password or a personal detail remains.
"""
import os, re, struct, subprocess, sys, tempfile
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); os.chdir(R)
DROP = [r'sonydas/', r'tools/(publish_sonydas|fileview_edits)\.py$', r'HANDOFF\.md$', r'docs/agent_brief', r'docs/notes_license_logging\.md$', r'docs/dump_', r'PROGRESS\.md$', r'docs/phase0_pe_facts\.txt$', r'src/ui/windas\.rc$', r'tools/pe_facts\.py$', r'tests/integ/golden/',
        r'src/ui/res/.*\.(bmp|ico)$', r'.*\.(obj|exe|dll|lib|a|res|bin|bak)$']
def git(*a, env=None, inp=None):
    return subprocess.run(['git', *a], check=True, capture_output=True, env=env, input=inp).stdout
def dropped(f):
    m = re.match(r'(?:decomp/raw|matching/frames)/(?:.*/)?(?:0x)?([0-9a-f]{8}|[0-9a-f]{6})', f, re.I)
    return any(re.match(p, f, re.I) for p in DROP) or bool(m and 0x44674b <= int(m[1], 16) < 0x4494ac)
if git('status', '--porcelain').strip(): sys.exit('commit your changes first')
env = dict(os.environ, GIT_INDEX_FILE=os.path.join(tempfile.mkdtemp(), 'index'))
who = ('Shank-Mods', '52724495+Shank-Mods@users.noreply.github.com')
for k in ('AUTHOR', 'COMMITTER'): env['GIT_%s_NAME' % k], env['GIT_%s_EMAIL' % k] = who
git('read-tree', 'HEAD', env=env)
files = git('ls-files', '-z', env=env).decode().split('\0')[:-1]; gone = [f for f in files if dropped(f)]
git('update-index', '--force-remove', '-z', '--stdin', env=env, inp=('\0'.join(gone) + '\0').encode())
p = struct.unpack_from('<2I', open('original/windas/windas.exe.bak', 'rb').read(), 0x5a514)
me = [git('config', 'user.email').decode().strip(), os.path.basename(os.path.expanduser('~'))]
bad = re.compile('|'.join(['0x0*%x' % x for x in p] + [struct.pack('<2I', *p).hex()] + [re.escape(x) for x in me if x]).encode(), re.I)
keep = [f for f in files if f not in set(gone)]; hits = [f for f in keep if bad.search(open(f, 'rb').read())]
if hits: sys.exit('private details left in: ' + ', '.join(hits[:20]))
tree = git('write-tree', env=env).decode().strip(); par = []
for ref in ('refs/remotes/origin/main',):
    q = subprocess.run(['git', 'rev-parse', '-q', '--verify', ref], capture_output=True, text=True).stdout.strip()
    if q: par = ['-p', q]
msg = sys.argv[1] if len(sys.argv) > 1 else 'WinDAS decompilation'
c = git('commit-tree', tree, *par, '-m', msg, '-m', 'Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>', env=env).decode().strip()
git('update-ref', 'refs/heads/public', c)
print('public = %s: %d files, %d left out' % (c[:10], len(keep), len(gone)))
