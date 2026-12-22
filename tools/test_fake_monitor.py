"""Unit tests for tools/fake_monitor.py: CR1 (ECS2, CR1.ec2) and G1 (ECS type 1, G1.bus) round trips.

Run from the repo root:  python -I tools/test_fake_monitor.py
Needs original/windas/data (skips otherwise). Never touches a serial port.
"""
import json
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import fake_monitor as fmod  # noqa: E402

DATA = os.path.join(HERE, "..", "original", "windas", "data")
CR1 = os.path.join(DATA, "CR1.ec2")
G1 = os.path.join(DATA, "G1.bus")


def hx(s):
    return bytes.fromhex(s)


def read(path, mode="rb"):
    with open(path, mode) as f:
        return f.read()


@unittest.skipUnless(os.path.exists(CR1), "original/windas/data/CR1.ec2 missing")
class TestCR1(unittest.TestCase):
    def setUp(self):
        self.fm = fmod.FakeMonitor(CR1)
        self.c, self.t = self.fm.cmds, self.fm.etype

    def tx(self, cid, a=0, b=0, data=b""):
        pkt = fmod.build_packet(self.c, self.t, cid, a, b, data)
        reply = self.fm.handle_packet(pkt)
        return pkt, reply, fmod.check_reply(self.c, self.t, cid, reply)

    def test_table(self):
        self.assertEqual(self.t, 2)
        self.assertEqual(len(self.c), 40)
        self.assertEqual(self.c[28].name, "REG_8_1_wrt(8)")
        self.assertEqual(self.c[28].space, "01 01")
        self.assertEqual(self.c[29].space, "01 01")

    def test_8bit_write_matches_worked_example(self):
        # docs/notes_cmdtable.md: write 0x80 to address 0x10 of Reg_8_1 = F1 07 01 01 10 80 8A, ACK 50 03 53
        pkt, reply, (st, _) = self.tx(28, a=0x10, data=b"\x80")
        self.assertEqual(pkt, hx("F1 07 01 01 10 80 8A"))
        self.assertEqual(reply, hx("50 03 53"))
        self.assertEqual(st, fmod.OK)

    def test_8bit_round_trip(self):
        self.tx(28, a=0x10, data=b"\x80")
        pkt, reply, (st, data) = self.tx(29, a=0x10)
        self.assertEqual(pkt, hx("F0 07 01 01 10 01") + bytes([(0xF0 + 7 + 1 + 1 + 0x10 + 1) & 0xFF]))
        self.assertEqual(reply, hx("50 04 80") + bytes([(0x50 + 4 + 0x80) & 0xFF]))
        self.assertEqual((st, data), (fmod.OK, b"\x80"))
        # other address untouched (default 0)
        self.assertEqual(self.tx(29, a=0x11)[2], (fmod.OK, b"\x00"))
        # different register block (space 01 02) is separate
        self.assertEqual(self.tx(31, a=0x10)[2], (fmod.OK, b"\x00"))

    def test_16bit_and_block(self):
        self.tx(38, a=0x0A, data=b"\x12\x34")
        self.assertEqual(self.tx(39, a=0x0A)[2], (fmod.OK, b"\x12\x34"))
        col = bytes(range(1, 14))
        pkt, reply, st = self.tx(10, b=2, data=col)           # COL_B_WRT, block 2, 13 bytes
        self.assertEqual(len(pkt), 0x13)
        self.assertEqual(st[0], fmod.OK)
        self.assertEqual(self.tx(11, b=2)[2], (fmod.OK, col))
        self.assertEqual(self.tx(11, b=3)[2], (fmod.OK, bytes(13)))

    def test_nak_and_faults(self):
        self.fm.nak_next(0x05)
        pkt, reply, (st, _) = self.tx(29, a=1)
        self.assertEqual(reply, hx("60 04 05 69"))
        self.assertEqual(st, fmod.NAK_BASE + 5)
        self.fm.nak[29] = 7
        self.assertEqual(self.tx(29, a=1)[2][0], fmod.NAK_BASE + 7)
        del self.fm.nak[29]
        # bad checksum: no template matches -> no reply (WinDAS times out)
        self.assertEqual(self.fm.handle_packet(hx("F1 07 01 01 10 80 8B")), b"")
        self.fm.unknown_nak = 1
        self.assertEqual(self.fm.handle_packet(hx("F1 07 01 01 10 80 8B")), hx("60 04 01 65"))
        self.fm.drop_next()
        self.assertEqual(self.tx(29, a=1)[1], b"")
        self.assertEqual(self.tx(29, a=1)[2][0], fmod.OK)

    def test_stream_feed_and_log(self):
        with tempfile.TemporaryDirectory() as td:
            log = os.path.join(td, "ecs2.log")
            fm = fmod.FakeMonitor(CR1, log_path=log)
            stream = hx("F1 07 01 01 10 80 8A") + fmod.build_packet(fm.cmds, 2, 29, 0x10)
            out = fm.feed(stream[:3]) + fm.feed(stream[3:9]) + fm.feed(stream[9:])
            self.assertEqual(out, hx("50 03 53") + hx("50 04 80 D4"))
            fm.close()
            text = read(log)
            self.assertEqual(text, b"f1,07,01,01,10,80,8a,=> 50,03,53,\r\n"
                                   b"f0,07,01,01,10,01,0a,=> 50,04,80,d4,\r\n")

    def test_memory_json_replay(self):
        with tempfile.TemporaryDirectory() as td:
            mem = os.path.join(td, "mem.json")
            fm = fmod.FakeMonitor(CR1, memory_path=mem)
            fm.handle_packet(fmod.build_packet(fm.cmds, 2, 38, 0x0A, 0, b"\xBE\xEF"))
            fm.close()
            j = json.loads(read(mem, "r"))
            self.assertEqual(j["cells"], {"02 0A:0:10": 0xBE, "02 0A:0:11": 0xEF})
            fm2 = fmod.FakeMonitor(CR1, memory_path=mem)
            reply = fm2.handle_packet(fmod.build_packet(fm2.cmds, 2, 39, 0x0A))
            self.assertEqual(fmod.check_reply(fm2.cmds, 2, 39, reply), (fmod.OK, b"\xBE\xEF"))


@unittest.skipUnless(os.path.exists(G1), "original/windas/data/G1.bus missing")
class TestG1(unittest.TestCase):
    def setUp(self):
        self.fm = fmod.FakeMonitor(G1)
        self.c, self.t = self.fm.cmds, self.fm.etype

    def tx(self, cid, a=0, b=0, data=b""):
        pkt = fmod.build_packet(self.c, self.t, cid, a, b, data)
        reply = self.fm.handle_packet(pkt)
        return pkt, reply, fmod.check_reply(self.c, self.t, cid, reply)

    def test_table(self):
        self.assertEqual(self.t, 1)
        self.assertEqual(len(self.c), 43)
        self.assertEqual(self.c[2].space, "10")
        self.assertEqual(self.c[3].space, "10")

    def test_enter_factory(self):
        pkt, reply, st = self.tx(1)
        self.assertEqual(pkt, hx("81 01 10 7E 00 10 7E 7E 01 FF"))
        self.assertEqual(reply, hx("90 50 FF"))
        self.assertEqual(st, (fmod.OK, b""))

    def test_16bit_nibble_round_trip(self):
        pkt, reply, st = self.tx(2, a=0x20, data=b"\x12\x34")    # REG write(16)
        self.assertEqual(pkt, hx("01 10 20 01 02 03 04 FF"))
        self.assertEqual(reply, hx("50 FF"))
        self.assertEqual(st[0], fmod.OK)
        pkt, reply, st = self.tx(3, a=0x20)                        # REG read (16)
        self.assertEqual(pkt, hx("09 10 20 FF"))
        self.assertEqual(reply, hx("50 01 02 03 04 FF"))
        self.assertEqual(st, (fmod.OK, b"\x12\x34"))

    def test_8bit_and_block(self):
        self.tx(4, a=0x33, data=b"\xA5")                           # REG write(8BIT)
        pkt, reply, st = self.tx(5, a=0x33)
        self.assertEqual(reply, hx("50 0A 05 FF"))
        self.assertEqual(st, (fmod.OK, b"\xA5"))
        self.tx(17, a=0, b=1, data=b"\x01\x02\x03\x04")            # COL B write: 01 26 B A D[8nib]
        self.assertEqual(self.tx(18, a=0, b=1)[2], (fmod.OK, b"\x01\x02\x03\x04"))
        # unanswered packet: not a known template (no 0xFF-terminated match)
        self.assertEqual(self.fm.handle_packet(hx("01 99 FF")), b"")

    def test_stream_and_log(self):
        with tempfile.TemporaryDirectory() as td:
            log = os.path.join(td, "ecs.log")
            fm = fmod.FakeMonitor(G1, log_path=log)
            out = fm.feed(hx("09 10 20")) + fm.feed(hx("FF 81 01 10 7E 00 10 7E 7E 01 FF"))
            self.assertEqual(out, hx("50 00 00 00 00 FF 90 50 FF"))
            fm.close()
            self.assertEqual(read(log),
                             b"09,10,20,ff,=> 50,00,00,00,00,ff,\r\n"
                             b"81,01,10,7e,00,10,7e,7e,01,ff,=> 90,50,ff,\r\n")


if __name__ == "__main__":
    unittest.main()
