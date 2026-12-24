"""Copy your own WinDAS files into original/windas and check them.

Nothing from Sony is in this repo, and nothing is downloaded: you point this at a copy you already have.
Every file is compared with tools/original_manifest.txt (SHA-256), so a damaged, incomplete or different
release is reported before a build or a test fails in a confusing way.

Usage:
  python -I tools/import_original.py SOURCE           SOURCE is a WinDAS folder, or a .zip that contains one
  python -I tools/import_original.py --check          only check what is already in original/windas
  python -I tools/import_original.py --manifest DIR   print a manifest for DIR (maintainers)

Exit code 0 means everything matches. git ignores original/, so the files are never committed.
"""
import hashlib
import os
import pathlib
import sys
import zipfile

HERE = pathlib.Path(__file__).resolve().parent
DEST = HERE.parent / "original" / "windas"
MANIFEST = HERE / "original_manifest.txt"
# The exe that this source matches is often found under its backup name, next to a patched windas.exe.
EXE, EXE_BAK = "windas.exe", "windas.exe.bak"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def read_manifest():
    out = {}
    for line in MANIFEST.read_text(encoding="ascii").splitlines():
        if line and not line.startswith("#"):
            digest, name = line.split("  ", 1)
            out[name] = digest
    return out


def folder_files(root):
    """{lower-case relative path: read function}; root is the folder that holds mdlsel.ins."""
    root = pathlib.Path(root)
    return {p.relative_to(root).as_posix().lower(): p.read_bytes for p in root.rglob("*") if p.is_file()}


def zip_files(path):
    z = zipfile.ZipFile(path)
    names = [i.filename for i in z.infolist() if not i.is_dir()]
    tops = [n[:-len("mdlsel.ins")] for n in names if n.lower().rsplit("/", 1)[-1] == "mdlsel.ins"]
    if len(tops) != 1:
        sys.exit("%s: expected one WinDAS folder (with mdlsel.ins), found %d" % (path, len(tops)))
    top = tops[0]
    return {n[len(top):].lower(): (lambda n=n: z.read(n)) for n in names if n.startswith(top)}


def compare(files, want):
    """Return ({name: data} that match, [problems])."""
    good, problems = {}, []
    for name, digest in want.items():
        # Names come only from the manifest, never from the archive, so nothing can land outside original/.
        tries = [EXE_BAK, EXE] if name == EXE_BAK else [name.lower()]
        found = [files[t]() for t in tries if t in files]
        match = [d for d in found if sha(d) == digest]
        if match:
            good[name] = match[0]
        else:
            problems.append(("different: " if found else "missing:   ") + name)
    return good, problems


def report(good, problems, want):
    print("%d of %d files match" % (len(good), len(want)))
    for p in problems[:40]:
        print("  " + p)
    if len(problems) > 40:
        print("  ... and %d more" % (len(problems) - 40))


def main(argv):
    if len(argv) == 2 and argv[0] == "--manifest":
        files = folder_files(argv[1])
        for p in sorted(pathlib.Path(argv[1]).rglob("*")):
            name = p.relative_to(argv[1]).as_posix()
            if p.is_file() and name.lower() != EXE:
                print("%s  %s" % (sha(files[name.lower()]()), name))
        return 0
    if len(argv) != 1 or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 2
    want = read_manifest()
    if argv[0] == "--check":
        good, problems = compare(folder_files(DEST), want)
        report(good, problems, want)
        return 1 if problems else 0
    src = pathlib.Path(argv[0])
    if not src.exists():
        sys.exit("%s does not exist" % src)
    good, problems = compare(folder_files(src) if src.is_dir() else zip_files(src), want)
    report(good, problems, want)
    copied = 0
    for name, data in good.items():
        out = DEST / name
        if out.exists():
            if sha(out.read_bytes()) != want[name]:
                print("  kept your existing, different %s" % out)
                problems.append(name)
            continue
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(data)
        copied += 1
    print("%d files copied to %s" % (copied, DEST))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
