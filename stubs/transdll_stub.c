/* Stub TransDll.dll (Sony/Astro VG pattern-generator driver, 2000): the 17 exports windas.exe imports.
 *
 * Signatures come from windas.exe's call sites (argument pushes, how the result is used) and from the real
 * TransDll.dll's export code (every one ends in `ret 4*argc`, i.e. __stdcall). See docs/rebuild_sg.md.
 * windas.exe tests only the low byte of each result, 0 = OK; the stubs return 0.
 * Struct arguments are logged with the size windas.exe fills on its stack for that call (the DLL itself
 * receives only a pointer). UNSURE: the true struct sizes inside TransDll.
 */
#include "stub_log.h"

#define DLL "TransDll"

static int log0(const char* f) {
    StubLine l; stub_begin(&l, DLL, f); stub_end(&l, 0); return 0;
}
static int logPtn(const char* f, int no, const void* p, int n) {
    StubLine l; stub_begin(&l, DLL, f);
    stub_int(&l, no); stub_str(&l, ", "); stub_bytes(&l, p, n);
    stub_end(&l, 0); return 0;
}

/* ord 101; windas: 17 call sites, no args */
int STUBAPI VG_Open(void) { return log0("VG_Open"); }
/* ord 58; 20 call sites, result ignored */
int STUBAPI VG_Close(void) { return log0("VG_Close"); }
/* ord 74 */
int STUBAPI VG_ExeBufRAM(void) { return log0("VG_ExeBufRAM"); }

/* ord 103; windas: (1,0) at 0x401822, (1,3) at 0x43ecd2 */
int STUBAPI VG_SelectDevice(int device, int panelRom) {
    StubLine l; stub_begin(&l, DLL, "VG_SelectDevice");
    stub_int(&l, device); stub_str(&l, ", "); stub_int(&l, panelRom);
    stub_end(&l, 0); return 0;
}
/* ord 210; windas: (0x2580, 7, 0, 0, SG_PORT) at 0x43ec9b */
int STUBAPI VG_SelectSeriConfig(int baud, int dataBits, int parity, int stopBits, int port) {
    StubLine l; stub_begin(&l, DLL, "VG_SelectSeriConfig");
    stub_int(&l, baud); stub_str(&l, ", "); stub_int(&l, dataBits); stub_str(&l, ", ");
    stub_int(&l, parity); stub_str(&l, ", "); stub_int(&l, stopBits); stub_str(&l, ", "); stub_int(&l, port);
    stub_end(&l, 0); return 0;
}
/* ord 209; windas: (0) at 0x43ec56. TransDll accepts 0, 1, 2. */
int STUBAPI VG_SelectTransWay(int way) {
    StubLine l; stub_begin(&l, DLL, "VG_SelectTransWay"); stub_int(&l, way); stub_end(&l, 0); return 0;
}

/* Pattern setters: (pattern number 0/1, pointer to parameter struct). */
int STUBAPI VG_SetPtnSelect(int no, const void* p)    { return logPtn("VG_SetPtnSelect", no, p, 0x48); }
int STUBAPI VG_SetPtnColorBar(int no, const void* p)  { return logPtn("VG_SetPtnColorBar", no, p, 0x30); }
int STUBAPI VG_SetPtnDot(int no, const void* p)       { return logPtn("VG_SetPtnDot", no, p, 0x08); }
int STUBAPI VG_SetPtnWindow(int no, const void* p)    { return logPtn("VG_SetPtnWindow", no, p, 0x28); }
int STUBAPI VG_SetPtnGrayScale(int no, const void* p) { return logPtn("VG_SetPtnGrayScale", no, p, 0x44); }
int STUBAPI VG_SetPtnCharacter(int no, const void* p) { return logPtn("VG_SetPtnCharacter", no, p, 0x14); }
int STUBAPI VG_SetPtnCrossHatch(int no, const void* p){ return logPtn("VG_SetPtnCrossHatch", no, p, 0x08); }

/* ord 127; (key codes, count). windas builds at most 6 keys in a 12-byte buffer. */
int STUBAPI VG_SetPtnSignOn(const unsigned char* keys, int count) {
    StubLine l; stub_begin(&l, DLL, "VG_SetPtnSignOn");
    stub_bytes(&l, keys, (count < 0 || count > 64) ? 0 : count); stub_str(&l, ", "); stub_int(&l, count);
    stub_end(&l, 0); return 0;
}
/* ord 129; windas: (0xE0, 0x400-byte buffer) at 0x4040ca; only the first 0x120 bytes are initialised. */
int STUBAPI VG_SetUserCharacter(int code, const void* bitmap) { return logPtn("VG_SetUserCharacter", code, bitmap, 0x120); }
/* ord 5; windas: (0, 118-dword timing program) at 0x4017f2 / 0x40186b */
int STUBAPI VG2_SetProgram(int no, const void* program) { return logPtn("VG2_SetProgram", no, program, 0x1d8); }
/* ord 4; windas: (same 118-dword program) at 0x4018f6 */
int STUBAPI VG2_SetExeProgram(const void* program) {
    StubLine l; stub_begin(&l, DLL, "VG2_SetExeProgram"); stub_bytes(&l, program, 0x1d8); stub_end(&l, 0); return 0;
}
