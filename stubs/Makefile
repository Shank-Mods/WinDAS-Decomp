# Pattern-generator DLL stubs (TransDll.dll, qdmgen32.dll, VTG32.DLL) for windas.exe.
#
#   make            32-bit stubs in build32/ (what windas.exe, a 32-bit program, needs)
#   make check      build, run the 32-bit test exe and check exports/ABI against the originals
#   make host       64-bit builds in build64/ with the normal C runtime (compile/smoke test only)
#
# The installed MinGW-w64 (x86_64 only, no 32-bit CRT) can still produce 32-bit code with -m32: the stubs
# use only KERNEL32 and no C runtime, and a 32-bit KERNEL32 import library is generated from
# kernel32_min.def with dlltool. Run from the stubs/ directory:
#   PATH=$HOME/tools/mingw64/bin:$PATH mingw32-make -C stubs check
#
# MSVC (Developer Command Prompt, x86):
#   cl /nologo /O2 /LD /Fe:TransDll.dll transdll_stub.c stub_log.c /link /DEF:transdll.def
#   cl /nologo /O2 /LD /Fe:qdmgen32.dll qdmgen32_stub.c stub_log.c /link /DEF:qdmgen32.def
#   cl /nologo /O2 /LD /Fe:VTG32.DLL   vtg32_stub.c    stub_log.c /link /DEF:vtg32.def
# (normal CRT; no STUB_NOSTDLIB needed)

ifeq ($(origin CC),default)
CC := gcc
endif
DLLTOOL ?= dlltool
PYTHON  ?= python
CFLAGS32 := -m32 -O1 -Wall -Wextra -ffreestanding -fno-builtin -fno-stack-protector \
            -fno-tree-loop-distribute-patterns -fno-asynchronous-unwind-tables -DSTUB_NOSTDLIB
LDFLAGS32 := -m32 -shared -nostdlib -s -Wl,--enable-stdcall-fixup -Wl,-e,_DllMainCRTStartup@12
B32 := build32
B64 := build64

DLLS32 := $(B32)/TransDll.dll $(B32)/qdmgen32.dll $(B32)/VTG32.DLL

all: $(DLLS32)

$(B32)/libkernel32_min.a: kernel32_min.def
	@mkdir -p $(B32)
	$(DLLTOOL) -m i386 -f --32 -k -d $< -l $@

$(B32)/TransDll.dll: transdll_stub.c stub_log.c stub_log.h transdll.def $(B32)/libkernel32_min.a
	$(CC) $(CFLAGS32) $(LDFLAGS32) -o $@ transdll_stub.c stub_log.c transdll.def $(B32)/libkernel32_min.a

$(B32)/qdmgen32.dll: qdmgen32_stub.c stub_log.c stub_log.h qdmgen32.def $(B32)/libkernel32_min.a
	$(CC) $(CFLAGS32) $(LDFLAGS32) -o $@ qdmgen32_stub.c stub_log.c qdmgen32.def $(B32)/libkernel32_min.a

$(B32)/VTG32.DLL: vtg32_stub.c stub_log.c stub_log.h vtg32.def $(B32)/libkernel32_min.a
	$(CC) $(CFLAGS32) $(LDFLAGS32) -o $@ vtg32_stub.c stub_log.c vtg32.def $(B32)/libkernel32_min.a

$(B32)/test_stubs.exe: test_stubs.c $(B32)/libkernel32_min.a
	$(CC) $(CFLAGS32) -m32 -nostdlib -s -Wl,-e,_mainCRTStartup@0 -o $@ test_stubs.c $(B32)/libkernel32_min.a

check: $(DLLS32) $(B32)/test_stubs.exe
	$(PYTHON) -I check_stubs.py $(B32) ../original/windas

host:
	@mkdir -p $(B64)
	$(CC) -O1 -Wall -Wextra -shared -o $(B64)/TransDll.dll transdll_stub.c stub_log.c transdll.def
	$(CC) -O1 -Wall -Wextra -shared -o $(B64)/qdmgen32.dll qdmgen32_stub.c stub_log.c qdmgen32.def
	$(CC) -O1 -Wall -Wextra -shared -o $(B64)/VTG32.DLL vtg32_stub.c stub_log.c vtg32.def
	$(CC) -O1 -Wall -Wextra -o $(B64)/test_stubs.exe test_stubs.c

clean:
	rm -rf $(B32) $(B64)

.PHONY: all check host clean
