"""Disassemble a VA range of windas.exe.bak: python -I disasm.py <va_hex> [nbytes_or_end_hex]"""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from tu_common import Img
import capstone
im = Img()
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def dis(va, n):
    for i in md.disasm(bytes(im.b(va, n)), va):
        print(f"  {i.address:08x}: {i.bytes.hex():20} {i.mnemonic} {i.op_str}")
if __name__ == '__main__':
    a = int(sys.argv[1], 16)
    n = int(sys.argv[2], 0) if len(sys.argv) > 2 else 64
    if n > 0x400000: n -= a
    dis(a, n)
