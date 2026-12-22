/* Stub VTG32.DLL (VG-516/530 VTG card driver, Borland C++): the 5 exports windas.exe imports by name.
 * All are __stdcall (real exports end in `ret 4` / `ret 8`). See docs/rebuild_sg.md.
 *
 * UNSURE: success values. windas.exe treats VTG_OpenCard() == -1 (after a signed-char cast) as failure,
 * stores VTG_CloseCard()'s result as the new card handle, and treats VTGFile_*() == 1 as failure.
 * The stubs return the card number for Open/Close (so the handle stays valid) and 0 for the file loads.
 */
#include "stub_log.h"

#define DLL "VTG32"

static int logCard(const char* f, int card, int ret) {
    StubLine l; stub_begin(&l, DLL, f); stub_int(&l, card); stub_end(&l, ret); return ret;
}
static short logFile(const char* f, int card, const char* path) {
    StubLine l; stub_begin(&l, DLL, f); stub_int(&l, card); stub_str(&l, ", "); stub_quoted(&l, path);
    stub_end(&l, 0); return 0;
}

int STUBAPI VTG_OpenCard(int card) { return logCard("VTG_OpenCard", card, card); }
int STUBAPI VTG_CloseCard(int card) { return logCard("VTG_CloseCard", card, card); }
short STUBAPI VTGFile_tim(int card, const char* path) { return logFile("VTGFile_tim", card, path); }
short STUBAPI VTGFile_pic(int card, const char* path) { return logFile("VTGFile_pic", card, path); }
short STUBAPI VTGFile_col(int card, const char* path) { return logFile("VTGFile_col", card, path); }
