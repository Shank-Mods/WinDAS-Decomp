/* Loads the three stub DLLs the way windas.exe binds them (TransDll/qdmgen32 by ordinal, VTG32 by name),
 * calls every function once with windas-like arguments and exits with 0 if every call returned the
 * expected value. check_stubs.py then compares the log text.
 * Usage: test_stubs.exe <dir with TransDll.dll, qdmgen32.dll, VTG32.DLL>
 * Uses only KERNEL32 so it can be linked without a C runtime (32-bit MinGW without 32-bit CRT).
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int (__stdcall *F0)(void);
typedef int (__stdcall *F1)(int);
typedef int (__stdcall *F2)(int, int);
typedef int (__stdcall *F5)(int, int, int, int, int);
typedef int (__stdcall *FP)(int, const void*);
typedef int (__stdcall *FPtr)(const void*);
typedef int (__stdcall *FS)(const char*);
typedef int (__stdcall *FSS)(const char*, char*);
typedef int (__stdcall *FK)(const unsigned char*, int);
typedef short (__stdcall *FF)(int, const char*);

static int g_fail;
static char g_path[MAX_PATH];

static HMODULE load(const char* dir, const char* name) {
    int i = 0, j = 0;
    while (dir[i] && i < MAX_PATH - 40) { g_path[i] = dir[i]; ++i; }
    g_path[i++] = '\\';
    while (name[j]) g_path[i++] = name[j++];
    g_path[i] = 0;
    return LoadLibraryA(g_path);
}
/* void* return: avoids -Wcast-function-type at every call site */
static void* ord(HMODULE h, int n) {
    void* p = h ? (void*)GetProcAddress(h, (LPCSTR)(ULONG_PTR)n) : 0;
    if (!p) g_fail = 1;
    return p;
}
static void* byname(HMODULE h, const char* n) {
    void* p = h ? (void*)GetProcAddress(h, n) : 0;
    if (!p) g_fail = 1;
    return p;
}
static void expect(int got, int want) { if (got != want) g_fail = 1; }

static int run(const char* dir) {
    unsigned int prog[118], sel[18], two[2], ten[10], five[5], twelve[12], gray[17];
    unsigned char bitmap[0x400], keys[6] = {0x5e, 0x5f, 0x60, 0x51, 0x55, 0x62};
    char reply[64];
    int i;
    HMODULE t = load(dir, "TransDll.dll"), q = load(dir, "qdmgen32.dll"), v = load(dir, "VTG32.DLL");
    if (!t || !q || !v) return 2;
    for (i = 0; i < 118; ++i) prog[i] = (unsigned)i;
    for (i = 0; i < 18; ++i) sel[i] = 0;
    for (i = 0; i < 10; ++i) ten[i] = 0;
    for (i = 0; i < 17; ++i) gray[i] = (unsigned)(i * 0x11 - (i ? 0x11 : 0));
    for (i = 0; i < 12; ++i) twelve[i] = 0;
    for (i = 0; i < 0x400; ++i) bitmap[i] = 0;
    two[0] = 0x40; two[1] = 0x40;
    five[0] = 1; five[1] = 2; five[2] = 0x7f; five[3] = 0x0e; five[4] = 0x10;
    sel[13] = sel[14] = sel[15] = 1;
    ten[1] = ten[2] = 1000; ten[3] = ten[4] = ten[5] = 0x55; ten[6] = 7;
    bitmap[16] = 3;

    expect(((F1)ord(t, 209))(0), 0);                       /* VG_SelectTransWay */
    expect(((F5)ord(t, 210))(0x2580, 7, 0, 0, 1), 0);      /* VG_SelectSeriConfig */
    expect(((F2)ord(t, 103))(1, 3), 0);                    /* VG_SelectDevice */
    expect(((F0)ord(t, 101))(), 0);                        /* VG_Open */
    expect(((FP)ord(t, 5))(0, prog), 0);                   /* VG2_SetProgram */
    expect(((F0)ord(t, 74))(), 0);                         /* VG_ExeBufRAM */
    expect(((FPtr)ord(t, 4))(prog), 0);                    /* VG2_SetExeProgram */
    expect(((FP)ord(t, 125))(0, sel), 0);                  /* VG_SetPtnSelect */
    expect(((FP)ord(t, 118))(0, two), 0);                  /* VG_SetPtnCrossHatch */
    expect(((FP)ord(t, 119))(0, two), 0);                  /* VG_SetPtnDot */
    expect(((FP)ord(t, 128))(0, ten), 0);                  /* VG_SetPtnWindow */
    expect(((FP)ord(t, 121))(0, gray), 0);                 /* VG_SetPtnGrayScale */
    expect(((FP)ord(t, 115))(0, five), 0);                 /* VG_SetPtnCharacter */
    expect(((FP)ord(t, 117))(0, twelve), 0);               /* VG_SetPtnColorBar */
    expect(((FP)ord(t, 129))(0xe0, bitmap), 0);            /* VG_SetUserCharacter */
    expect(((FK)ord(t, 127))(keys, 6), 0);                 /* VG_SetPtnSignOn */
    expect(((F0)ord(t, 58))(), 0);                         /* VG_Close */

    expect(((FS)ord(q, 102))("COM2"), 0);                  /* port_open */
    reply[0] = 'x';
    expect(((FSS)ord(q, 110))("FMTG?", reply), 0);         /* port_command */
    expect(reply[0], 0);
    expect(((F0)ord(q, 103))(), 0);                        /* port_close */

    expect(((F1)byname(v, "VTG_OpenCard"))(1), 1);
    expect(((FF)byname(v, "VTGFile_tim"))(1, "C:\\WINDAS\\SG\\DAS_VTG.vtt"), 0);
    expect(((FF)byname(v, "VTGFile_pic"))(1, "C:\\WINDAS\\SG\\DAS_P1.vtp"), 0);
    expect(((FF)byname(v, "VTGFile_col"))(1, "C:\\WINDAS\\SG\\DAS_RGB.vtc"), 0);
    expect(((F1)byname(v, "VTG_CloseCard"))(1), 1);
    return g_fail;
}

static const char* first_arg(void) {
    /* skip the program name in the raw command line */
    const char* c = GetCommandLineA();
    if (*c == '"') { ++c; while (*c && *c != '"') ++c; if (*c) ++c; }
    else { while (*c && *c != ' ') ++c; }
    while (*c == ' ') ++c;
    return *c ? c : ".";
}

#ifdef STUB_NOSTDLIB
void __stdcall mainCRTStartup(void) { ExitProcess((UINT)run(first_arg())); }
#else
int main(void) { return run(first_arg()); }
#endif
