"""Dump menus, dialogs, string tables, accelerators, DLGINIT and toolbars from a PE's .rsrc.

Usage: python -I tools/rsrc_dump.py original/windas/windas.exe.bak > docs/dump_rsrc.txt

Can also be imported: load(path) returns a dict with 'menus', 'dialogs', 'strings', 'accels',
'dlginit', 'toolbars' so other tools (msgmaps.py) can look up IDs.

Resource text in dialog/menu/string templates is UTF-16LE (Win32 always stores it that way).
DLGINIT data is ANSI; it is decoded as cp932 (Shift-JIS) with a cp1252 fallback.
"""
import struct
import sys

import pefile

RT = {1: "CURSOR", 2: "BITMAP", 3: "ICON", 4: "MENU", 5: "DIALOG", 6: "STRING", 9: "ACCELERATOR",
      14: "GROUP_ICON", 16: "VERSION", 240: "DLGINIT", 241: "TOOLBAR"}
ATOM_CLASS = {0x80: "BUTTON", 0x81: "EDIT", 0x82: "STATIC", 0x83: "LISTBOX", 0x84: "SCROLLBAR",
              0x85: "COMBOBOX"}
CLSID_NAMES = {"{6262D3A0-531B-11CF-91F6-C2863C385E30}": "MSFlexGrid (ActiveX)"}
VK = {0x08: "BACK", 0x09: "TAB", 0x0D: "RETURN", 0x1B: "ESCAPE", 0x20: "SPACE", 0x21: "PRIOR",
      0x22: "NEXT", 0x23: "END", 0x24: "HOME", 0x25: "LEFT", 0x26: "UP", 0x27: "RIGHT", 0x28: "DOWN",
      0x2D: "INSERT", 0x2E: "DELETE"}
VK.update({0x70 + i: f"F{i + 1}" for i in range(12)})


def esc(s):
    return s.replace("\\", "\\\\").replace("\r", "\\r").replace("\n", "\\n").replace("\t", "\\t").replace('"', '\\"')


def decode_ansi(b):
    for enc in ("cp932", "cp1252"):
        try:
            return b.decode(enc)
        except UnicodeDecodeError:
            pass
    return b.decode("latin-1")


class Reader:
    def __init__(self, data, pos=0):
        self.d, self.p = data, pos

    def u16(self):
        v = struct.unpack_from("<H", self.d, self.p)[0]
        self.p += 2
        return v

    def i16(self):
        v = struct.unpack_from("<h", self.d, self.p)[0]
        self.p += 2
        return v

    def u32(self):
        v = struct.unpack_from("<I", self.d, self.p)[0]
        self.p += 4
        return v

    def wstr(self):
        s = []
        while True:
            c = self.u16()
            if c == 0:
                return "".join(s)
            s.append(chr(c))

    def sz_or_ord(self):
        """Name-or-ordinal field: 0 = none, 0xFFFF = ordinal follows, else a UTF-16 string."""
        c = struct.unpack_from("<H", self.d, self.p)[0]
        if c == 0:
            self.p += 2
            return None
        if c == 0xFFFF:
            self.p += 2
            return self.u16()
        return self.wstr()

    def align(self, n=4):
        self.p = (self.p + n - 1) & ~(n - 1)


def iter_resources(pe):
    for t in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        tid = t.id if t.id is not None else str(t.name)
        for n in t.directory.entries:
            nid = n.id if n.id is not None else str(n.name)
            for lang in n.directory.entries:
                ds = lang.data.struct
                data = pe.get_data(ds.OffsetToData, ds.Size)
                yield tid, nid, lang.id, data


# ---------------- menus
def parse_menu(data):
    r = Reader(data)
    ver = r.u16()
    hdr = r.u16()
    if ver != 0:
        return [("(MENUEX not parsed)", None, 0, 0)]
    r.p += hdr
    items = []

    def walk(depth):
        while True:
            flags = r.u16()
            if flags & 0x10:  # MF_POPUP
                text = r.wstr()
                items.append((text, None, depth, flags))
                walk(depth + 1)
            else:
                mid = r.u16()
                text = r.wstr()
                items.append((text, mid, depth, flags))
            if flags & 0x80:  # MF_END
                return

    walk(0)
    return items


# ---------------- dialogs
def parse_dialog(data):
    r = Reader(data)
    d = {"controls": []}
    if struct.unpack_from("<HH", data, 0) == (1, 0xFFFF):
        r.p = 4
        d["ex"] = True
        d["helpid"] = r.u32()
        d["exstyle"] = r.u32()
        d["style"] = r.u32()
    else:
        d["ex"] = False
        d["style"] = r.u32()
        d["exstyle"] = r.u32()
    n = r.u16()
    d["rect"] = (r.i16(), r.i16(), r.i16(), r.i16())
    d["menu"] = r.sz_or_ord()
    d["class"] = r.sz_or_ord()
    d["caption"] = r.wstr()
    if d["style"] & 0x40:  # DS_SETFONT
        d["pointsize"] = r.u16()
        if d["ex"]:
            r.u16()
            r.p += 2  # weight, italic, charset
        d["font"] = r.wstr()
    for _ in range(n):
        r.align(4)
        c = {}
        if d["ex"]:
            c["helpid"] = r.u32()
            c["exstyle"] = r.u32()
            c["style"] = r.u32()
        else:
            c["style"] = r.u32()
            c["exstyle"] = r.u32()
        c["rect"] = (r.i16(), r.i16(), r.i16(), r.i16())
        c["id"] = r.u32() if d["ex"] else r.u16()
        cls = r.sz_or_ord()
        c["class"] = ATOM_CLASS.get(cls, cls) if isinstance(cls, int) else cls
        t = r.sz_or_ord()
        c["text"] = f"#{t}" if isinstance(t, int) else (t or "")
        extra = r.u16()
        r.p += extra
        if c["class"] == "BUTTON":
            bs = c["style"] & 0xF
            c["kind"] = {0: "PUSHBUTTON", 1: "DEFPUSHBUTTON", 2: "CHECKBOX", 3: "AUTOCHECKBOX",
                         4: "RADIOBUTTON", 7: "GROUPBOX", 9: "AUTORADIOBUTTON",
                         11: "OWNERDRAW"}.get(bs, f"BUTTON(bs={bs})")
        else:
            c["kind"] = c["class"]
        if c["id"] in (0xFFFF, 0xFFFFFFFF):
            c["id"] = -1
        d["controls"].append(c)
    return d


# ---------------- string tables
def parse_stringtable(block_id, data):
    r = Reader(data)
    out = {}
    base = (block_id - 1) * 16
    for i in range(16):
        ln = r.u16()
        s = data[r.p:r.p + ln * 2].decode("utf-16-le", "replace")
        r.p += ln * 2
        if ln:
            out[base + i] = s
    return out


# ---------------- accelerators
def parse_accel(data):
    out = []
    for off in range(0, len(data) - 7, 8):
        flags, key, cmd, _ = struct.unpack_from("<HHHH", data, off)
        mods = []
        # ACCEL.fVirt (winuser.h): FVIRTKEY 0x01, FNOINVERT 0x02, FSHIFT 0x04, FCONTROL 0x08, FALT 0x10.
        # (Before session 5 this swapped 0x08/0x10; checked against the raw ACCEL 128 bytes of
        # windas.exe.bak, e.g. 'C' -> ID_EDIT_COPY 0xE122 has fVirt 0x0b = Ctrl.)
        if flags & 0x08:
            mods.append("Ctrl")
        if flags & 0x10:
            mods.append("Alt")
        if flags & 0x04:
            mods.append("Shift")
        if flags & 0x01:  # FVIRTKEY
            k = VK.get(key, chr(key) if 0x30 <= key <= 0x5A else f"VK_{key:#x}")
        else:
            k = repr(chr(key))
        out.append(("+".join(mods + [k]), cmd))
        if flags & 0x80:
            break
    return out


# ---------------- DLGINIT (MFC combo/list initial strings)
def parse_dlginit(data):
    out = []
    p = 0
    while p + 2 <= len(data):
        ctl = struct.unpack_from("<H", data, p)[0]
        if ctl == 0:
            break
        msg, ln = struct.unpack_from("<HI", data, p + 2)
        raw = data[p + 8:p + 8 + ln]
        if msg in (0x37A, 0x37B, 0x37C):  # MFC WM_OCC_* : ActiveX persisted-state blob, binary
            text = f"<ActiveX init blob, {ln} bytes>"
        else:
            text = decode_ansi(raw.rstrip(b"\0"))
        out.append((ctl, msg, text))
        p += 8 + ln
    return out


def parse_toolbar(data):
    ver, w, h, n = struct.unpack_from("<HHHH", data, 0)
    ids = struct.unpack_from(f"<{n}H", data, 8)
    return w, h, list(ids)


def load(path):
    pe = pefile.PE(path, fast_load=False)
    res = {"menus": {}, "dialogs": {}, "strings": {}, "accels": {}, "dlginit": {}, "toolbars": {}}
    for tid, nid, lang, data in iter_resources(pe):
        try:
            if tid == 4:
                res["menus"][nid] = parse_menu(data)
            elif tid == 5:
                res["dialogs"][nid] = parse_dialog(data)
                res["dialogs"][nid]["lang"] = lang
            elif tid == 6:
                res["strings"].update(parse_stringtable(nid, data))
            elif tid == 9:
                res["accels"][nid] = parse_accel(data)
            elif tid == 240:
                res["dlginit"][nid] = parse_dlginit(data)
            elif tid == 241:
                res["toolbars"][nid] = parse_toolbar(data)
        except Exception as e:  # keep going, but say so
            print(f"!! failed to parse type {tid} id {nid}: {e}", file=sys.stderr)
    return res


def id_text_index(res):
    """id -> list of human descriptions (menu items, dialog controls, strings)."""
    idx = {}
    for mid, items in res["menus"].items():
        path = []
        for text, cid, depth, flags in items:
            path[depth:] = [text.replace("&", "")]
            if cid:
                idx.setdefault(cid, []).append(f"menu {mid}: " + " > ".join(path))
    for did, d in res["dialogs"].items():
        for c in d["controls"]:
            if c["id"] > 0:
                idx.setdefault(c["id"], []).append(
                    f"dlg {did} [{d['caption']}]: {c['kind']} \"{c['text']}\"")
    return idx


def main():
    res = load(sys.argv[1])
    w = sys.stdout.write
    w(f"# .rsrc dump of {sys.argv[1].replace(chr(92), '/').split('/')[-1]} (generated by tools/rsrc_dump.py)\n\n")

    w("=" * 70 + "\nMENUS\n" + "=" * 70 + "\n")
    for mid, items in sorted(res["menus"].items(), key=lambda kv: str(kv[0])):
        w(f"\nMENU {mid}\n")
        for text, cid, depth, flags in items:
            ind = "  " * (depth + 1)
            if cid is None:
                w(f"{ind}POPUP \"{esc(text)}\"\n")
            elif cid == 0 and not text:
                w(f"{ind}SEPARATOR\n")
            else:
                fl = []
                if flags & 0x01:
                    fl.append("GRAYED")
                if flags & 0x08:
                    fl.append("CHECKED")
                w(f"{ind}{cid:5d} (0x{cid:04x})  \"{esc(text)}\" {' '.join(fl)}\n")

    w("\n" + "=" * 70 + "\nACCELERATORS\n" + "=" * 70 + "\n")
    for aid, items in res["accels"].items():
        w(f"\nACCEL {aid}\n")
        for k, cmd in items:
            w(f"  {k:20} -> {cmd} (0x{cmd:04x})\n")

    w("\n" + "=" * 70 + "\nTOOLBARS\n" + "=" * 70 + "\n")
    for tid, (bw, bh, ids) in res["toolbars"].items():
        w(f"\nTOOLBAR {tid} ({bw}x{bh}): {ids}\n")

    w("\n" + "=" * 70 + "\nDIALOGS\n" + "=" * 70 + "\n")
    for did, d in sorted(res["dialogs"].items(), key=lambda kv: (isinstance(kv[0], str), kv[0])):
        x, y, cx, cy = d["rect"]
        w(f"\nDIALOG {did} (0x{did:x})" if isinstance(did, int) else f"\nDIALOG {did}")
        w(f"  lang {d['lang']}  caption \"{esc(d['caption'])}\"  size {cx}x{cy}  style {d['style']:#010x}"
          f"{'  EX' if d['ex'] else ''}"
          f"{'  font ' + d['font'] + ' ' + str(d['pointsize']) if 'font' in d else ''}"
          f"{'  menu ' + str(d['menu']) if d['menu'] else ''}{'  class ' + str(d['class']) if d['class'] else ''}\n")
        for c in d["controls"]:
            cid = c["id"]
            ids = f"{cid:5d} (0x{cid:04x})" if cid >= 0 else "   -1         "
            kind = CLSID_NAMES.get(c["kind"], c["kind"])
            w(f"    {ids}  {kind:16} \"{esc(c['text'])}\"  style {c['style']:#010x}\n")
        if did in res["dlginit"]:
            for ctl, msg, s in res["dlginit"][did]:
                w(f"      DLGINIT ctl {ctl} msg {msg:#x}: \"{esc(s)}\"\n")

    extra = set(res["dlginit"]) - set(res["dialogs"])
    for did in extra:
        w(f"\nDLGINIT {did} (no dialog)\n")
        for ctl, msg, s in res["dlginit"][did]:
            w(f"  ctl {ctl} msg {msg:#x}: \"{esc(s)}\"\n")

    w("\n" + "=" * 70 + "\nSTRING TABLE\n" + "=" * 70 + "\n")
    for sid, s in sorted(res["strings"].items()):
        w(f"  {sid:5d} (0x{sid:04x})  {s!r}\n")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()
