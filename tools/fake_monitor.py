"""Simulated Sony-chassis CRT monitor for byte-exact WinDAS testing (no hardware).

It loads a chassis command file (data/*.ec2 = ECS2, data/*.bus = ECS type 1) with tools/ecs_cmds.py,
keeps a register memory (optionally backed by a JSON file so a session can be replayed), and answers
packets the way WinDAS's templates expect:

  * a received packet is matched against every command's SEND template (literals equal, A/B captured,
    data taken; ECS2 checksum verified; ECS1 nibble pairs rebuilt),
  * the reply is built from that command's REPLY template (literals, data read from memory, ECS2 8-bit
    sum appended, ECS1 nibbles and 0xFF terminator),
  * optional NAK (ECS2 0x60 reply with an error code), dropped replies (timeouts), unknown packets.

Every byte is logged in WinDAS's ecs.log / ecs2.log format (docs/protocol.md "Logging"; CEcsPort::
SendPacketRaw 0x40e52d / RecvPacket 0x40e3ea): each byte as two lowercase hex digits plus ",", "=> " after
the packet WinDAS sent, CR LF after the reply it received. A fake-monitor log of a session therefore
reads exactly like the log WinDAS itself writes for the same session.

Protocol details mirrored from windas.exe (see docs/protocol.md, docs/notes_cmdtable.md):
  Transact 0x40dab2, EcsCheckReply1 0x40e080, EcsCheckReply2 0x40e1d0.

Memory model (UNSURE: how the real monitor maps commands to memory is unknown; this is a test model):
  space = the literal bytes of the send template after the header (ECS2: after opcode and length byte;
  ECS1: after the opcode byte) up to the first A/B/data token. A write stores its data bytes at addresses
  A, A+1, ... (0 if the template has no A) of block B (0 if none) in that space; a read returns the bytes
  at the same place. Write and read commands of one register pair share a space (e.g. CR1 "F1 07 01 01 A D"
  and "F0 07 01 01 A 01" -> space "01 01"; G1 "01 10 A D" and "09 10 A" -> space "10").

Function API (tests):   fm = FakeMonitor("original/windas/data/CR1.ec2"); reply = fm.handle_packet(pkt)
                        or fm.feed(bytes) for a byte stream.
Helpers mirroring WinDAS's side: build_packet(cmds, etype, cmd_id, a, b, data), check_reply(...).

Serial mode (needs pyserial; one end of a com0com / socat virtual pair, never a real monitor port):
  python -I tools/fake_monitor.py original/windas/data/CR1.ec2 --serial COM11 --memory mem.json --log ecs2.log
"""
import argparse
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # python -I drops the script folder
import ecs_cmds  # noqa: E402  (reused, not modified)

TOK_A, TOK_B, TOK_DATA = 0x1000, 0x4000, 0x2000
OK = 1
ERR_COMM, ERR_FORMAT = 0x20000001, 0x20000002
NAK_BASE = 0x20001000


# --------------------------------------------------------------------------- command table
class Command:
    def __init__(self, cid, rec, etype):
        w = struct.unpack_from("<38I", rec)
        self.id = cid
        self.name = ecs_cmds.cstr(rec[:20])[0]
        self.mode = w[0x25]
        end = ecs_cmds.TOK_END1 if etype == 1 else ecs_cmds.TOK_END2
        self.send = _until(w[5:0x15], end)
        self.reply = _until(w[0x15:0x25], end)
        self.complete = self.send is not None and self.reply is not None
        hdr = 2 if etype == 2 else 1
        space = []
        for t in (self.send or [])[hdr:]:
            if t >= 0x100:
                break
            space.append(t)
        self.space = " ".join(f"{x:02X}" for x in space)

    def __repr__(self):
        return f"<cmd {self.id} {self.name!r}>"


def _until(tmpl, end):
    out = []
    for t in tmpl:
        if t == end:
            return out
        out.append(t)
    return None   # no end token (entry 0 / damaged): never matched


def load_commands(path, etype=None):
    with open(path, "rb") as f:
        data = f.read()
    secs, notes, _ = ecs_cmds.parse(data)
    recs = secs.get("FOR", [])
    if etype is None:
        etype = ecs_cmds.detect_type(recs)
    return [Command(i, r, etype) for i, r in enumerate(recs)], etype


def _units(t):
    return t & ~TOK_DATA


# --------------------------------------------------------------------------- WinDAS side (mirror)
def build_packet(cmds, etype, cmd_id, a=0, b=0, data=b""):
    """Bytes WinDAS puts on the wire for Transact(cmd_id, a, b, data) (0x40dab2 + SendPacketRaw)."""
    c = cmds[cmd_id]
    out, k = [], 0
    for t in c.send:
        if t < 0x100:
            out.append(t)
        elif t == TOK_A:
            out.append(a & 0xFF)
        elif t == TOK_B:
            out.append(b & 0xFF)
        elif t & TOK_DATA:
            n = _units(t)
            i = 0
            while i < n:
                if etype == 1 and i + 1 != n:
                    out += [data[k] >> 4, data[k] & 0xF]
                    i += 2
                elif etype == 1:
                    out.append(data[k])
                    i += 2
                else:
                    out.append(data[k])
                    i += 1
                k += 1
    if etype == 1:
        out.append(0xFF)
    else:
        out.append(sum(out) & 0xFF)
        # SendPacketRaw stops after index byte[1]-1: a wrong length literal truncates the packet.
        if len(out) > 1 and 0 < out[1] < len(out):
            out = out[:out[1]]
    return bytes(out)


def check_reply(cmds, etype, cmd_id, reply):
    """(status, data) as EcsCheckReply1/2 would return them for this reply."""
    tmpl = cmds[cmd_id].reply
    data = []
    if etype == 2:
        if reply[:1] == b"\x60":
            return NAK_BASE + reply[2], b""
        s, j = 0, 0
        for t in tmpl:
            if t < 0x100:
                if j >= len(reply) or reply[j] != t:
                    return ERR_FORMAT, bytes(data)
                s += reply[j]
                j += 1
            elif t & TOK_DATA:
                for _ in range(_units(t)):
                    data.append(reply[j])
                    s += reply[j]
                    j += 1
        if j >= len(reply) or reply[j] != (s & 0xFF):
            return ERR_FORMAT, bytes(data)
        return OK, bytes(data)
    j = 0
    for t in tmpl:
        if t < 0x100:
            if j >= len(reply) or reply[j] != t:
                return ERR_FORMAT, bytes(data)
            j += 1
        elif t & TOK_DATA:
            n = _units(t)
            for i in range(0, n, 2):
                if i + 1 == n:
                    data.append(reply[j])        # odd tail: whole byte, index not advanced (as 0x40e080)
                else:
                    data.append(((reply[j] * 16) + (reply[j + 1] & 0xF)) & 0xFF)
                    j += 2
    if j >= len(reply) or reply[j] != 0xFF:
        return ERR_FORMAT, bytes(data)
    return OK, bytes(data)


# --------------------------------------------------------------------------- the monitor
class FakeMonitor:
    def __init__(self, cmd_file, memory_path=None, log_path=None, etype=None, autosave=False):
        self.cmds, self.etype = load_commands(cmd_file, etype)
        self.memory_path = memory_path
        self.autosave = autosave
        self.cells = {}          # "space:block:addr" -> byte
        self.default_byte = 0
        self.nak = {}            # cmd id -> error code (every time)
        self._nak_queue = []     # error codes for the next packets
        self._drop = 0           # number of next packets to leave unanswered
        self.unknown_nak = None  # ECS2: NAK code for packets that match no template (None = no reply)
        self.history = []        # (cmd id or None, a, b, data, reply)
        self.rx = bytearray()
        self.log_lines = []      # text written to the log
        self._log = open(log_path, "wb") if log_path else None
        if memory_path and os.path.exists(memory_path):
            self.load_memory(memory_path)

    # ---- memory ----
    def load_memory(self, path):
        with open(path) as f:
            j = json.load(f)
        self.default_byte = int(j.get("default", 0))
        self.cells = {k: int(v) & 0xFF for k, v in j.get("cells", {}).items()}

    def save_memory(self, path=None):
        path = path or self.memory_path
        if not path:
            return
        with open(path, "w") as f:
            json.dump({"default": self.default_byte, "cells": dict(sorted(self.cells.items()))}, f, indent=1)

    def poke(self, space, addr, data, block=0):
        for i, v in enumerate(data):
            self.cells[f"{space}:{block}:{addr + i}"] = v & 0xFF

    def peek(self, space, addr, n, block=0):
        return bytes(self.cells.get(f"{space}:{block}:{addr + i}", self.default_byte) for i in range(n))

    # ---- fault injection ----
    def nak_next(self, code, count=1):
        self._nak_queue += [code] * count

    def drop_next(self, count=1):
        self._drop += count

    # ---- logging (WinDAS format) ----
    def _write(self, text):
        self.log_lines.append(text)
        if self._log:
            self._log.write(text.encode("ascii"))
            self._log.flush()

    @staticmethod
    def hexlog(data):
        return "".join(f"{x:02x}," for x in data)

    # ---- packet matching ----
    def match(self, pkt):
        """Return (command, a, b, data) for the first send template that pkt satisfies, else None."""
        if self.etype == 2:
            if len(pkt) < 2 or (sum(pkt[:-1]) & 0xFF) != pkt[-1]:
                return None
            body = pkt[:-1]
        else:
            if not pkt or pkt[-1] != 0xFF:
                return None
            body = pkt[:-1]
        for c in self.cmds[1:]:
            if not c.complete:
                continue
            r = self._match_one(c, body)
            if r is not None:
                return (c,) + r
        return None

    def _match_one(self, c, body):
        j, a, b, data = 0, 0, 0, []
        for t in c.send:
            if t < 0x100:
                if j >= len(body) or body[j] != t:
                    return None
                j += 1
            elif t in (TOK_A, TOK_B):
                if j >= len(body):
                    return None
                if t == TOK_A:
                    a = body[j]
                else:
                    b = body[j]
                j += 1
            elif t & TOK_DATA:
                n = _units(t)
                if self.etype == 2:
                    if j + n > len(body):
                        return None
                    data += body[j:j + n]
                    j += n
                else:
                    for i in range(0, n, 2):
                        if i + 1 == n:
                            if j >= len(body):
                                return None
                            data.append(body[j])
                            j += 1
                        else:
                            if j + 1 >= len(body) or body[j] > 0xF or body[j + 1] > 0xF:
                                return None
                            data.append((body[j] << 4) | body[j + 1])
                            j += 2
            else:
                return None
        return (a, b, bytes(data)) if j == len(body) else None

    def _has(self, tmpl, tok):
        return any(t == tok for t in tmpl)

    # ---- replies ----
    def build_reply(self, c, a, b, data):
        tmpl_send = c.send
        addr = a if self._has(tmpl_send, TOK_A) else 0
        block = b if self._has(tmpl_send, TOK_B) else 0
        if data:
            self.poke(c.space, addr, data, block)
            if self.autosave:
                self.save_memory()
        out, k = [], 0
        for t in c.reply:
            if t < 0x100:
                out.append(t)
            elif t & TOK_DATA:
                n = _units(t)
                nbytes = (n + 1) // 2 if self.etype == 1 else n
                vals = self.peek(c.space, addr + k, nbytes, block)
                k += nbytes
                if self.etype == 2:
                    out += vals
                else:
                    vi = 0
                    for i in range(0, n, 2):
                        if i + 1 == n:
                            out.append(vals[vi])
                        else:
                            out += [vals[vi] >> 4, vals[vi] & 0xF]
                        vi += 1
            # A/B tokens in a reply template consume nothing (EcsCheckReply1/2)
        if self.etype == 1:
            out.append(0xFF)
        else:
            out.append(sum(out) & 0xFF)
        return bytes(out)

    @staticmethod
    def nak_packet(code):
        # UNSURE: real NAK length. WinDAS only reads byte 0 (0x60), byte 1 (length) and byte 2 (code).
        p = [0x60, 0x04, code & 0xFF]
        return bytes(p + [sum(p) & 0xFF])

    def handle_packet(self, pkt):
        """Answer one complete packet. Returns the reply bytes (b"" = no reply / timeout)."""
        pkt = bytes(pkt)
        self._write(self.hexlog(pkt) + "=> ")
        m = self.match(pkt)
        if self._drop:
            self._drop -= 1
            reply = b""
        elif m is None:
            reply = self.nak_packet(self.unknown_nak) if (self.etype == 2 and self.unknown_nak is not None) else b""
        else:
            c, a, b, data = m
            if self.etype == 2 and self._nak_queue:
                reply = self.nak_packet(self._nak_queue.pop(0))
            elif self.etype == 2 and c.id in self.nak:
                reply = self.nak_packet(self.nak[c.id])
            else:
                reply = self.build_reply(c, a, b, data)
        self.history.append((m[0].id if m else None, m[1] if m else 0, m[2] if m else 0,
                             m[3] if m else b"", reply))
        if reply:
            # WinDAS logs CR LF after the last byte it reads; with no reply it logs nothing more.
            self._write(self.hexlog(reply) + "\r\n")
        return reply

    def feed(self, data):
        """Byte-stream interface: returns the replies for every packet completed by these bytes."""
        self.rx += data
        out = b""
        while True:
            if self.etype == 1:
                try:
                    n = self.rx.index(0xFF) + 1
                except ValueError:
                    break
            else:
                if len(self.rx) < 2:
                    break
                n = self.rx[1]
                if n < 3:          # impossible length: resynchronise by dropping one byte
                    self._write(self.hexlog(self.rx[:1]) + "=> ")
                    del self.rx[0]
                    continue
                if len(self.rx) < n:
                    break
            pkt = bytes(self.rx[:n])
            del self.rx[:n]
            out += self.handle_packet(pkt)
        return out

    def close(self):
        if self.memory_path:
            self.save_memory()
        if self._log:
            self._log.close()
            self._log = None


# --------------------------------------------------------------------------- serial mode
def serve_serial(fm, port, baud=9600):
    try:
        import serial  # pyserial
    except ImportError:
        sys.exit("serial mode needs pyserial (pip install pyserial); the function API works without it")
    # 8N1 like CSerialPort::Configure(9600, 8, 0, 0, 3000). Only use a virtual port pair here.
    s = serial.Serial(port, baud, bytesize=8, parity="N", stopbits=1, timeout=0.05)
    print(f"fake monitor ({'ECS2' if fm.etype == 2 else 'ECS'}, {len(fm.cmds)} commands) on {port}; Ctrl-C to stop")
    try:
        while True:
            data = s.read(256)
            if data:
                reply = fm.feed(data)
                if reply:
                    s.write(reply)
    except KeyboardInterrupt:
        pass
    finally:
        s.close()
        fm.close()


def main(argv=None):
    ap = argparse.ArgumentParser(description="Simulated monitor for WinDAS (ECS / ECS2)")
    ap.add_argument("cmdfile", help="chassis command file, e.g. original/windas/data/CR1.ec2 or G1.bus")
    ap.add_argument("--type", type=int, choices=(1, 2), help="force ECS type (default: from the file)")
    ap.add_argument("--memory", help="JSON register memory (loaded if present, saved on exit)")
    ap.add_argument("--autosave", action="store_true", help="save the memory after every write")
    ap.add_argument("--log", help="byte log in WinDAS ecs.log/ecs2.log format")
    ap.add_argument("--nak", action="append", default=[], metavar="ID=CODE",
                    help="ECS2: answer command ID with NAK error CODE (repeatable)")
    ap.add_argument("--serial", metavar="PORT", help="serve on a serial port (pyserial), e.g. COM11")
    ap.add_argument("--baud", type=int, default=9600)
    ap.add_argument("--list", action="store_true", help="print the command table and exit")
    args = ap.parse_args(argv)
    fm = FakeMonitor(args.cmdfile, args.memory, args.log, args.type, args.autosave)
    for spec in args.nak:
        cid, code = spec.split("=")
        fm.nak[int(cid, 0)] = int(code, 0)
    if args.list:
        for c in fm.cmds:
            print(f"{c.id:3d} {c.name:<20} space [{c.space}] send {c.send} reply {c.reply}")
        return 0
    if args.serial:
        serve_serial(fm, args.serial, args.baud)
        return 0
    ap.error("nothing to do: give --serial PORT or --list (or use the Python API)")
    return 2


if __name__ == "__main__":
    sys.exit(main())
