"""Generate src/ui/windas.rc, src/ui/resource.h and src/ui/res/* from the original windas.exe.

Usage:
    python -I tools/make_rc.py original/windas/windas.exe.bak src/ui            # generate
    python -I tools/make_rc.py --verify original/windas/windas.exe.bak build/ui/windas_rebuild.exe

Generation reads every resource of the original with pefile and writes:
  - MENU, ACCELERATORS, STRINGTABLE, TOOLBAR, DIALOG/DIALOGEX (every control as a generic CONTROL line
    with the original class, style, extended style and position), DLGINIT (raw words, incl. the MSFlexGrid
    persisted-state blobs), each under its original LANGUAGE.
  - res/*.ico (from RT_GROUP_ICON + RT_ICON), res/*.bmp (RT_BITMAP + a BITMAPFILEHEADER), and a
    VERSIONINFO block with the original's values.
  - resource.h: symbolic names for the dialog, menu-command and control IDs (values are the original's).
The .rc is UTF-16LE with a BOM so the Japanese texts (dialogs 141/143/153) survive exactly.

--verify parses both executables and compares every dialog (style, exstyle, rect, caption, font,
controls: id, class, text, style, exstyle, rect), menu, accelerator table, string table, toolbar and
DLGINIT. It prints the differences and exits 1 if there are any.

The original is untrusted input: run with python -I, outside original/.
"""
import os
import re
import struct
import sys

import pefile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rsrc_dump  # noqa: E402  (Reader, iter_resources, parse_menu, parse_stringtable)

RT_BITMAP, RT_ICON, RT_MENU, RT_DIALOG, RT_STRING, RT_ACCEL = 2, 3, 4, 5, 6, 9
RT_GROUP_ICON, RT_VERSION, RT_DLGINIT, RT_TOOLBAR = 14, 16, 240, 241

ATOMS = {0x80: "Button", 0x81: "Edit", 0x82: "Static", 0x83: "ListBox", 0x84: "ScrollBar", 0x85: "ComboBox"}

# ---- symbolic names (values come from the exe; names follow docs/map.md) ----
DIALOG_NAMES = {
    100: "IDD_ABOUTBOX", 101: "IDD_WINDAS_FORM", 102: "IDD_CONT_SG_PATTERN", 108: "IDD_FACT_PRESET_SIMPLE",
    109: "IDD_PASSWORD", 110: "IDD_ETI", 111: "IDD_UMT_INIT", 130: "IDD_MODEL_SEL", 131: "IDD_CONFIG",
    132: "IDD_FAILURE", 133: "IDD_FACT_PRESET", 134: "IDD_MAINTENANCE", 135: "IDD_STEP", 136: "IDD_SAVE_DATA",
    137: "IDD_LOAD_DATA", 138: "IDD_MPU", 139: "IDD_CONTROL_SG", 140: "IDD_VIEWER", 141: "IDD_MANUAL_SG",
    142: "IDD_PROC_SEL", 143: "IDD_EXPERT", 144: "IDD_DOWNLOAD_TIMING", 153: "IDD_DCNV_POINT",
}
COMMAND_NAMES = {
    0x8003: "ID_MODEL_SEL", 0x8004: "ID_CONFIG", 0x8005: "ID_FACT_PRESET", 0x8006: "ID_CONT_SG",
    0x8007: "ID_MAINTENANCE", 0x8008: "ID_PROCEDURE", 0x8009: "ID_FAILURE", 0x800B: "ID_LOAD_DATA",
    0x800C: "ID_SAVE_DATA", 0x800D: "ID_VIEWER", 0x800E: "ID_MPU", 0x8010: "ID_EXPERT",
    0x8011: "ID_CTRL_Q", 0x8012: "ID_TOUCH_UP", 0x8013: "ID_DCNV", 0x8015: "ID_UMT_INIT",
}
# afxres.h names (not redefined in resource.h)
AFX_NAMES = {
    0xE100: "ID_FILE_NEW", 0xE101: "ID_FILE_OPEN", 0xE103: "ID_FILE_SAVE", 0xE107: "ID_FILE_PRINT",
    0xE122: "ID_EDIT_COPY", 0xE123: "ID_EDIT_CUT", 0xE125: "ID_EDIT_PASTE", 0xE12B: "ID_EDIT_UNDO",
    0xE140: "ID_APP_ABOUT", 0xE141: "ID_APP_EXIT", 0xE150: "ID_NEXT_PANE", 0xE151: "ID_PREV_PANE",
    1: "IDOK", 2: "IDCANCEL",
}
RESOURCE_NAMES = {128: "IDR_MAINFRAME", 129: "IDR_WINDASTYPE", 134: "IDB_LOGO", 149: "IDI_ICON149",
                  151: "IDI_ICON151"}
# Control IDs whose generated name would be unclear.
CONTROL_OVERRIDES = {
    1056: "IDC_VIEW_BACKGROUND", 1052: "IDC_MODEL_NAME_LABEL", 1053: "IDC_MODEL_NAME",
    1054: "IDC_FILE_NAME_LABEL", 1055: "IDC_FILE_NAME", 1100: "IDC_ANIMATE1", 1101: "IDC_VERSION_TEXT",
    1107: "IDC_ABOUT_ICON", 1080: "IDC_SW1", 1081: "IDC_SW2", 1082: "IDC_DEB", 1083: "IDC_LOG",
    1069: "IDC_LIST_1069", 1070: "IDC_STEP_NO", 1071: "IDC_STEP_EDIT", 1072: "IDC_STEP_NAME",
    1102: "IDC_FLEXGRID", 1089: "IDC_FLEXGRID_EXPERT", 1038: "IDC_DATA_LIST", 1039: "IDC_GO",
    1040: "IDC_DISPLAY_DATA", 129: "IDC_BUTTON_129",
}
VK_NAMES = {0x08: "VK_BACK", 0x09: "VK_TAB", 0x0D: "VK_RETURN", 0x1B: "VK_ESCAPE", 0x20: "VK_SPACE",
            0x21: "VK_PRIOR", 0x22: "VK_NEXT", 0x2D: "VK_INSERT", 0x2E: "VK_DELETE"}
VK_NAMES.update({0x70 + i: f"VK_F{i + 1}" for i in range(12)})
LANGS = {1033: "LANG_ENGLISH, SUBLANG_ENGLISH_US", 1041: "LANG_JAPANESE, SUBLANG_DEFAULT"}


# ------------------------------------------------------------------ parsing
def resources(path):
    pe = pefile.PE(path)
    out = {}
    for tid, nid, lang, data in rsrc_dump.iter_resources(pe):
        out.setdefault(tid, {})[nid] = (lang, data)
    return out


def parse_dialog(data):
    """Full dialog template parse (keeps everything --verify compares, incl. raw text/class)."""
    r = rsrc_dump.Reader(data)
    d = {"controls": []}
    if struct.unpack_from("<HH", data, 0) == (1, 0xFFFF):
        r.p = 4
        d["ex"] = True
        d["helpid"] = r.u32()
        d["exstyle"] = r.u32()
        d["style"] = r.u32()
    else:
        d["ex"] = False
        d["helpid"] = 0
        d["style"] = r.u32()
        d["exstyle"] = r.u32()
    n = r.u16()
    d["rect"] = (r.i16(), r.i16(), r.i16(), r.i16())
    d["menu"] = r.sz_or_ord()
    d["class"] = r.sz_or_ord()
    d["caption"] = r.wstr()
    d["font"] = None
    if d["style"] & 0x40:
        size = r.u16()
        weight, italic, charset = 0, 0, 1
        if d["ex"]:
            weight = r.u16()
            italic = data[r.p]
            charset = data[r.p + 1]
            r.p += 2
        d["font"] = (size, r.wstr(), weight, italic, charset)
    for _ in range(n):
        r.align(4)
        c = {}
        if d["ex"]:
            c["helpid"] = r.u32()
            c["exstyle"] = r.u32()
            c["style"] = r.u32()
        else:
            c["helpid"] = 0
            c["style"] = r.u32()
            c["exstyle"] = r.u32()
        c["rect"] = (r.i16(), r.i16(), r.i16(), r.i16())
        c["id"] = r.u32() if d["ex"] else r.u16()
        if c["id"] in (0xFFFF, 0xFFFFFFFF):
            c["id"] = -1
        cls = r.sz_or_ord()
        c["class"] = ATOMS.get(cls, cls) if isinstance(cls, int) else cls
        c["text"] = r.sz_or_ord()  # str, int (ordinal) or None
        extra = r.u16()
        c["extra"] = bytes(data[r.p:r.p + extra])
        r.p += extra
        d["controls"].append(c)
    return d


def parse_accel(data):
    out = []
    for off in range(0, len(data) - 7, 8):
        flags, key, cmd, _ = struct.unpack_from("<HHHH", data, off)
        out.append((flags & 0x7F, key, cmd))
        if flags & 0x80:
            break
    return out


def parse_strings(res):
    out = {}
    for bid, (lang, data) in res.get(RT_STRING, {}).items():
        for sid, s in rsrc_dump.parse_stringtable(bid, data).items():
            out[sid] = (lang, s)
    return out


# ------------------------------------------------------------------ helpers
def rc_str(s):
    s = s.replace('"', '""').replace("\\", "\\\\")
    s = s.replace("\r", "\\r").replace("\n", "\\n").replace("\t", "\\t")
    return '"' + s + '"'


def sanitize(text):
    t = re.sub(r"[^A-Za-z0-9]+", "_", text.replace("&", "")).strip("_").upper()
    return t[:24]


def build_names(dialogs):
    """control id -> symbolic name, from the control texts (first meaningful one wins)."""
    names = {}
    used = set(DIALOG_NAMES.values()) | set(COMMAND_NAMES.values()) | set(RESOURCE_NAMES.values())
    present = {c["id"] for d in dialogs.values() for c in d["controls"]}
    for cid, nm in CONTROL_OVERRIDES.items():
        if cid in present:
            names[cid] = nm
            used.add(nm)
    for did in sorted(dialogs):
        for c in dialogs[did]["controls"]:
            cid = c["id"]
            if cid < 0 or cid in AFX_NAMES or cid in names:
                continue
            if cid in CONTROL_OVERRIDES:
                nm = CONTROL_OVERRIDES[cid]
            else:
                txt = c["text"] if isinstance(c["text"], str) else ""
                base = sanitize(txt)
                cls = c["class"] if isinstance(c["class"], str) else "CTL"
                if not base or base[0].isdigit():
                    base = sanitize(cls.strip("{}"))[:10] + "_" + str(cid) if not base else "N" + base
                nm = "IDC_" + base
            if nm in used or nm == "IDC_STATIC":
                nm = f"{nm}_{cid}"
            used.add(nm)
            names[cid] = nm
    return names


# ------------------------------------------------------------------ writers
def write_icons(res, outdir):
    files = {}
    icons = res.get(RT_ICON, {})
    for gid, (lang, data) in res.get(RT_GROUP_ICON, {}).items():
        _, typ, count = struct.unpack_from("<HHH", data, 0)
        entries = []
        first_iid = None
        for i in range(count):
            w, h, colors, resv, planes, bpp, size, iid = struct.unpack_from("<BBBBHHIH", data, 6 + i * 14)
            entries.append((w, h, colors, resv, planes, bpp, icons[iid][1]))
            first_iid = iid if first_iid is None else min(first_iid, iid)
        blob = bytearray(struct.pack("<HHH", 0, typ, count))
        off = 6 + 16 * count
        for w, h, colors, resv, planes, bpp, img in entries:
            blob += struct.pack("<BBBBHHII", w, h, colors, resv, planes, bpp, len(img), off)
            off += len(img)
        for e in entries:
            blob += e[6]
        name = f"icon{gid}.ico"
        with open(os.path.join(outdir, name), "wb") as f:
            f.write(blob)
        files[gid] = (lang, name, first_iid)
    return files


def write_bitmaps(res, outdir):
    files = {}
    for bid, (lang, dib) in res.get(RT_BITMAP, {}).items():
        hsize, = struct.unpack_from("<I", dib, 0)
        bpp, comp, = struct.unpack_from("<HI", dib, 14)
        clr_used, = struct.unpack_from("<I", dib, 32) if hsize >= 36 else (0,)
        ncol = clr_used or (1 << bpp if bpp <= 8 else 0)
        masks = 12 if (comp == 3 and hsize == 40) else 0
        offbits = 14 + hsize + masks + ncol * 4
        hdr = struct.pack("<2sIHHI", b"BM", 14 + len(dib), 0, 0, offbits)
        name = f"bitmap{bid}.bmp"
        with open(os.path.join(outdir, name), "wb") as f:
            f.write(hdr + dib)
        files[bid] = (lang, name)
    return files


def version_block(exe, vid):
    """VERSIONINFO statement with the original's fixed info and strings (checked by --verify)."""
    pe = pefile.PE(exe)
    f = pe.VS_FIXEDFILEINFO[0]
    o = [f"{vid} VERSIONINFO\n",
         f" FILEVERSION {f.FileVersionMS >> 16},{f.FileVersionMS & 0xFFFF},{f.FileVersionLS >> 16},{f.FileVersionLS & 0xFFFF}\n",
         f" PRODUCTVERSION {f.ProductVersionMS >> 16},{f.ProductVersionMS & 0xFFFF},{f.ProductVersionLS >> 16},{f.ProductVersionLS & 0xFFFF}\n",
         f" FILEFLAGSMASK 0x{f.FileFlagsMask:X}L\n FILEFLAGS 0x{f.FileFlags:X}L\n FILEOS 0x{f.FileOS:X}L\n",
         f" FILETYPE 0x{f.FileType:X}L\n FILESUBTYPE 0x{f.FileSubtype:X}L\nBEGIN\n"]
    for fi in pe.FileInfo[0]:
        if fi.Key == b"StringFileInfo":
            o.append('    BLOCK "StringFileInfo"\n    BEGIN\n')
            for st in fi.StringTable:
                o.append(f'        BLOCK "{st.LangID.decode()}"\n        BEGIN\n')
                for k, v in st.entries.items():
                    o.append(f'            VALUE "{k.decode()}", {rc_str(v.decode("cp1252"))[:-1]}\\0"\n')
                o.append("        END\n")
            o.append("    END\n")
        elif fi.Key == b"VarFileInfo":
            for v in fi.Var:
                a, b = v.entry[b"Translation"].split()
                o.append(f'    BLOCK "VarFileInfo"\n    BEGIN\n        VALUE "Translation", {a}, {int(b, 16)}\n    END\n')
    o.append("END\n\n")
    return "".join(o)


def version_strings(path):
    pe = pefile.PE(path)
    out = {}
    for fi in getattr(pe, "FileInfo", [[]])[0]:
        if fi.Key == b"StringFileInfo":
            for st in fi.StringTable:
                out.update({k: v.rstrip(b"\0") for k, v in st.entries.items()})
    f = pe.VS_FIXEDFILEINFO[0]
    return out, (f.FileVersionMS, f.FileVersionLS, f.ProductVersionMS, f.ProductVersionLS, f.FileFlagsMask,
                 f.FileFlags, f.FileOS, f.FileType)


def lang_line(lang):
    return f"LANGUAGE {LANGS[lang]}\n"


def ctl_id(cid, names):
    if cid < 0:
        return "IDC_STATIC"
    return names.get(cid) or AFX_NAMES.get(cid) or str(cid)


def cmd_id(cid):
    return COMMAND_NAMES.get(cid) or AFX_NAMES.get(cid) or str(cid)


def gen(exe, outdir):
    res = resources(exe)
    resdir = os.path.join(outdir, "res")
    os.makedirs(resdir, exist_ok=True)
    dialogs = {did: parse_dialog(data) for did, (lang, data) in res[RT_DIALOG].items()}
    dlang = {did: lang for did, (lang, data) in res[RT_DIALOG].items()}
    names = build_names(dialogs)
    icons = write_icons(res, resdir)
    bitmaps = write_bitmaps(res, resdir)
    ver = res.get(RT_VERSION, {})

    # ---- resource.h
    h = ["// resource.h: generated by tools/make_rc.py from windas.exe.bak. Do not edit; regenerate.",
         "// Values are the original's resource / command / control IDs.", "#pragma once", ""]
    h.append("// resources")
    for v, n in sorted(RESOURCE_NAMES.items()):
        h.append(f"#define {n:32} {v}")
    h.append("\n// dialogs")
    for v, n in sorted(DIALOG_NAMES.items()):
        h.append(f"#define {n:32} {v}")
    h.append("\n// menu commands")
    for v, n in sorted(COMMAND_NAMES.items()):
        h.append(f"#define {n:32} 0x{v:04X}")
    h.append("\n// controls")
    for v, n in sorted(names.items()):
        h.append(f"#define {n:32} {v}")
    h.append("")
    h.append("#ifndef IDC_STATIC\n#define IDC_STATIC (-1)\n#endif\n")
    with open(os.path.join(outdir, "resource.h"), "w", newline="\r\n") as f:
        f.write("\n".join(h))

    # ---- windas.rc
    o = []
    w = o.append
    w("// windas.rc: generated by tools/make_rc.py from windas.exe.bak. Do not edit; regenerate.\n")
    w("// Every dialog control is a generic CONTROL line with the original class, style, exstyle and\n")
    w("// position. Check with: python -I tools/make_rc.py --verify <original exe> <built exe>\n")
    w('#include "resource.h"\n#include <afxres.h>\n\n')

    # rc numbers the RT_ICON images in the order of the ICON statements, so emit the groups in the order
    # of their lowest original RT_ICON id (149/151 come before 128/129 in windas.exe); then the compiled
    # .res matches the original resource for resource.
    for gid, (lang, name, _) in sorted(icons.items(), key=lambda kv: (kv[1][2], kv[0])):
        w(lang_line(lang))
        w(f'{RESOURCE_NAMES.get(gid, gid)} ICON "res\\\\{name}"\n\n')
    for bid, (lang, name) in sorted(bitmaps.items()):
        w(lang_line(lang))
        w(f'{RESOURCE_NAMES.get(bid, bid)} BITMAP "res\\\\{name}"\n\n')

    for tid, (lang, data) in res.get(RT_TOOLBAR, {}).items():
        ver_, bw, bh, n = struct.unpack_from("<HHHH", data, 0)
        ids = struct.unpack_from(f"<{n}H", data, 8)
        w(lang_line(lang))
        w(f"{RESOURCE_NAMES.get(tid, tid)} TOOLBAR {bw}, {bh}\nBEGIN\n")
        for i in ids:
            w("    SEPARATOR\n" if i == 0 else f"    BUTTON      {cmd_id(i)}\n")
        w("END\n\n")

    for mid, (lang, data) in res.get(RT_MENU, {}).items():
        w(lang_line(lang))
        w(f"{RESOURCE_NAMES.get(mid, mid)} MENU\nBEGIN\n")
        items = rsrc_dump.parse_menu(data)
        depth_prev = 0
        for text, cid, depth, flags in items:
            while depth_prev > depth:
                depth_prev -= 1
                w("    " * (depth_prev + 1) + "END\n")
            ind = "    " * (depth + 1)
            opts = "".join(s for bit, s in ((0x01, ", GRAYED"), (0x02, ", INACTIVE"), (0x08, ", CHECKED"),
                                            (0x40, ", HELP"), (0x20, ", MENUBARBREAK"), (0x04, ", MENUBREAK"))
                           if flags & bit)
            if cid is None:
                w(f"{ind}POPUP {rc_str(text)}{opts}\n{ind}BEGIN\n")
                depth_prev = depth + 1
            elif cid == 0 and not text:
                w(f"{ind}MENUITEM SEPARATOR\n")
            else:
                w(f"{ind}MENUITEM {rc_str(text)}, {cmd_id(cid)}{opts}\n")
        while depth_prev > 0:
            depth_prev -= 1
            w("    " * (depth_prev + 1) + "END\n")
        w("END\n\n")

    for aid, (lang, data) in res.get(RT_ACCEL, {}).items():
        w(lang_line(lang))
        w(f"{RESOURCE_NAMES.get(aid, aid)} ACCELERATORS\nBEGIN\n")
        for flags, key, cmd in parse_accel(data):
            if flags & 0x01:
                k = VK_NAMES.get(key) or (f'"{chr(key)}"' if 0x30 <= key <= 0x5A else str(key))
                opts = ["VIRTKEY"]
            else:
                k = f'"{chr(key)}"'
                opts = ["ASCII"]
            if flags & 0x04:
                opts.append("SHIFT")
            if flags & 0x08:   # FCONTROL (tools/rsrc_dump.py prints 0x08 as Alt: it has the two swapped)
                opts.append("CONTROL")
            if flags & 0x10:   # FALT
                opts.append("ALT")
            if flags & 0x02:
                opts.append("NOINVERT")
            w(f"    {k + ',':12} {cmd_id(cmd) + ',':20} {', '.join(opts)}\n")
        w("END\n\n")

    strings = parse_strings(res)
    for lang in sorted({lang for lang, s in strings.values()}):
        w(lang_line(lang))
        w("STRINGTABLE\nBEGIN\n")
        for sid in sorted(strings):
            if strings[sid][0] == lang:
                w(f"    {sid:<8} {rc_str(strings[sid][1])}\n")
        w("END\n\n")

    for did in sorted(dialogs):
        d = dialogs[did]
        x, y, cx, cy = d["rect"]
        w(lang_line(dlang[did]))
        kw = "DIALOGEX" if d["ex"] else "DIALOG"
        w(f"{DIALOG_NAMES.get(did, did)} {kw} {x}, {y}, {cx}, {cy}\n")
        w(f"STYLE 0x{d['style']:08X}\n")
        if d["exstyle"]:
            w(f"EXSTYLE 0x{d['exstyle']:08X}\n")
        if d["caption"] or (d["style"] & 0x00C00000) == 0x00C00000:
            w(f"CAPTION {rc_str(d['caption'])}\n")
        if d["menu"] is not None:
            w(f"MENU {d['menu']}\n")
        if d["class"] is not None:
            w(f"CLASS {rc_str(d['class']) if isinstance(d['class'], str) else d['class']}\n")
        if d["font"]:
            size, face, weight, italic, charset = d["font"]
            if d["ex"]:
                w(f"FONT {size}, {rc_str(face)}, {weight}, {italic}, 0x{charset:X}\n")
            else:
                w(f"FONT {size}, {rc_str(face)}\n")
        w("BEGIN\n")
        for c in d["controls"]:
            t = c["text"]
            text = str(t) if isinstance(t, int) else rc_str(t or "")
            cls = c["class"]
            clss = rc_str(cls) if isinstance(cls, str) else str(cls)
            st = c["style"]
            # CONTROL ORs in WS_CHILD | WS_VISIBLE; clear WS_VISIBLE explicitly if the original lacks it.
            style = f"0x{st:08X}" if st & 0x10000000 else f"0x{st:08X} | NOT WS_VISIBLE"
            cx_, cy_, cw, ch = c["rect"]
            line = f"    CONTROL {text}, {ctl_id(c['id'], names)}, {clss}, {style}, {cx_}, {cy_}, {cw}, {ch}"
            if c["exstyle"] or c["helpid"]:
                line += f", 0x{c['exstyle']:08X}"
            if c["helpid"]:
                line += f", {c['helpid']}"
            w(line + "\n")
            if c["extra"]:
                raise SystemExit(f"dialog {did}: control creation data not supported")
        w("END\n\n")

    for did, (lang, data) in sorted(res.get(RT_DLGINIT, {}).items()):
        w(lang_line(lang))
        w(f"// MFC DLGINIT: control init data (msg 0x37A = MSFlexGrid persisted state, {len(data)} bytes)\n")
        w(f"{DIALOG_NAMES.get(did, did)} DLGINIT\nBEGIN\n")
        if len(data) % 2:
            data = data + b"\0"
        words = struct.unpack(f"<{len(data) // 2}H", data)
        for i in range(0, len(words), 12):
            w("    " + ", ".join(f"0x{v:04X}" for v in words[i:i + 12]) + ("," if i + 12 < len(words) else "") + "\n")
        w("END\n\n")

    if ver:
        w(lang_line(next(iter(ver.values()))[0]))
        w(version_block(exe, next(iter(ver))))
    with open(os.path.join(outdir, "windas.rc"), "w", encoding="utf-16", newline="\r\n") as f:
        f.write("".join(o))
    print(f"wrote {outdir}/windas.rc, resource.h, {len(icons)} icons, {len(bitmaps)} bitmaps; "
          f"{len(dialogs)} dialogs, {len(names)} control names")


# ------------------------------------------------------------------ verify
def norm_dialog(d):
    dd = dict(d)
    dd["controls"] = [{k: v for k, v in c.items()} for c in d["controls"]]
    for c in dd["controls"]:
        if isinstance(c["class"], str) and c["class"].lower() in {v.lower() for v in ATOMS.values()}:
            c["class"] = c["class"].capitalize() if c["class"].lower() not in ("listbox", "scrollbar", "combobox") else c["class"].lower()
        if c["text"] is None:
            c["text"] = ""
    return dd


def verify(orig, built):
    a, b = resources(orig), resources(built)
    diffs = []

    def cmp(kind, key, x, y):
        if x != y:
            diffs.append(f"{kind} {key}: original {x!r}\n{' ' * (len(kind) + len(str(key)) + 2)}rebuild  {y!r}")

    for did, (lang, data) in a[RT_DIALOG].items():
        if did not in b.get(RT_DIALOG, {}):
            diffs.append(f"dialog {did}: missing")
            continue
        blang, bdata = b[RT_DIALOG][did]
        cmp("dialog-lang", did, lang, blang)
        da, db = norm_dialog(parse_dialog(data)), norm_dialog(parse_dialog(bdata))
        for k in ("ex", "style", "exstyle", "rect", "caption", "font", "menu", "class"):
            cmp(f"dialog {did} {k}", "", da[k], db[k])
        if len(da["controls"]) != len(db["controls"]):
            diffs.append(f"dialog {did}: {len(da['controls'])} vs {len(db['controls'])} controls")
        for i, (ca, cb) in enumerate(zip(da["controls"], db["controls"])):
            for k in ("id", "class", "text", "style", "exstyle", "rect", "helpid"):
                cmp(f"dialog {did} ctl#{i} {k}", "", ca[k], cb[k])
    cmp("version", "", version_strings(orig), version_strings(built))
    for tid in (RT_MENU, RT_ACCEL, RT_TOOLBAR, RT_DLGINIT, RT_BITMAP, RT_GROUP_ICON):
        for nid, (lang, data) in a.get(tid, {}).items():
            got = b.get(tid, {}).get(nid)
            if got is None:
                diffs.append(f"type {tid} id {nid}: missing")
                continue
            cmp(f"type {tid} id {nid} lang", "", lang, got[0])
            if tid == RT_DLGINIT:
                cmp(f"type {tid} id {nid} data", "", data.rstrip(b"\0"), got[1].rstrip(b"\0"))
            elif tid == RT_ACCEL:
                cmp(f"type {tid} id {nid} data", "", parse_accel(data), parse_accel(got[1]))
            elif tid == RT_GROUP_ICON:
                cmp(f"type {tid} id {nid} count", "", data[4:6], got[1][4:6])
            else:
                cmp(f"type {tid} id {nid} data", "", data, got[1])
    cmp("strings", "", parse_strings(a), parse_strings(b))
    # icon images: compare as a multiset (RT_ICON ids are renumbered by rc)
    cmp("icon images", "", sorted(d for _, d in a.get(RT_ICON, {}).values()),
        sorted(d for _, d in b.get(RT_ICON, {}).values()))
    for d in diffs:
        print(d)
    print(f"verify: {len(diffs)} difference(s)")
    return 1 if diffs else 0


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    if sys.argv[1] == "--verify":
        sys.exit(verify(sys.argv[2], sys.argv[3]))
    gen(sys.argv[1], sys.argv[2])


if __name__ == "__main__":
    main()
