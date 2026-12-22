/* Shared logging for the pattern-generator DLL stubs (TransDll.dll, qdmgen32.dll, VTG32.DLL).
 *
 * The stubs replace the real generator drivers so windas.exe (original or rebuilt) runs without a
 * generator. Each exported function appends one line to a text log and returns "success".
 * Log file: %WINDAS_STUB_LOG% if set, else "windas_stubs.log" in the current directory.
 * Line format:  <dll> <function>(<args>) -> <result>
 *   struct/buffer arguments are dumped as hex bytes in [..], strings in "..".
 *
 * The code uses only KERNEL32 (CreateFileA, WriteFile, CloseHandle, GetEnvironmentVariableA) and no C
 * runtime, so it can be linked with -nostdlib (MinGW 32-bit without a 32-bit CRT) as well as with MSVC.
 */
#ifndef WINDAS_STUB_LOG_H
#define WINDAS_STUB_LOG_H

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* All generator imports of windas.exe are __stdcall (callee pops; see docs/rebuild_sg.md). */
#define STUBAPI __stdcall

typedef struct StubLine { char buf[2048]; int len; } StubLine;

void stub_begin(StubLine* l, const char* dll, const char* func);
void stub_str(StubLine* l, const char* s);              /* raw text */
void stub_int(StubLine* l, long v);                     /* decimal */
void stub_quoted(StubLine* l, const char* s);           /* "s" or NULL */
void stub_bytes(StubLine* l, const void* p, int n);     /* [AA BB ..] or NULL */
void stub_end(StubLine* l, long result);                /* ") -> result" + CRLF, then append to the log */

#ifdef __cplusplus
}
#endif
#endif
