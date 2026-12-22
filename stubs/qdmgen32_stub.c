/* Stub qdmgen32.dll (Quantum Data generator driver): the 3 exports windas.exe imports (by ordinal).
 * Signatures from windas.exe's call sites and the real DLL (port_open `ret 4`, port_close `ret`,
 * port_command `ret 8`: __stdcall). See docs/rebuild_sg.md.
 */
#include "stub_log.h"

#define DLL "qdmgen32"

/* ord 102; windas passes "ISA1".."ISA4", "COM1".."COM4" or "PCI1"; 0 = opened (PCI path tests < 1). */
int STUBAPI port_open(const char* name) {
    StubLine l; stub_begin(&l, DLL, "port_open"); stub_quoted(&l, name); stub_end(&l, 0); return 0;
}
/* ord 103; no arguments (Ghidra's two arguments at 0x43ef24 are register noise). */
int STUBAPI port_close(void) {
    StubLine l; stub_begin(&l, DLL, "port_close"); stub_end(&l, 0); return 0;
}
/* ord 110; (command text, reply buffer). The real DLL copies the reply (up to 10000 bytes) and a NUL into
 * the buffer. windas.exe parses replies with atoi/atof ("FMTG?" status, "VERF?" version); an empty reply
 * means status 0 = OK and version 0. */
int STUBAPI port_command(const char* cmd, char* reply) {
    StubLine l; stub_begin(&l, DLL, "port_command"); stub_quoted(&l, cmd);
    if (reply) reply[0] = 0;
    stub_end(&l, 0); return 0;
}
