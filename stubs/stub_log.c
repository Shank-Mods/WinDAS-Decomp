/* Freestanding log writer for the generator DLL stubs. See stub_log.h. */
#include "stub_log.h"

static void put(StubLine* l, char c) {
    if (l->len < (int)sizeof(l->buf) - 3) l->buf[l->len++] = c;   /* keep room for CR LF */
}

void stub_str(StubLine* l, const char* s) {
    if (!s) return;
    while (*s) put(l, *s++);
}

void stub_int(StubLine* l, long v) {
    char t[12];
    int n = 0;
    unsigned long u = (v < 0) ? (unsigned long)(-(v + 1)) + 1u : (unsigned long)v;
    if (v < 0) put(l, '-');
    do { t[n++] = (char)('0' + (int)(u % 10u)); u /= 10u; } while (u && n < 11);
    while (n) put(l, t[--n]);
}

void stub_quoted(StubLine* l, const char* s) {
    int i;
    if (!s) { stub_str(l, "NULL"); return; }
    put(l, '"');
    for (i = 0; s[i] && i < 512; ++i) put(l, s[i]);
    put(l, '"');
}

void stub_bytes(StubLine* l, const void* p, int n) {
    static const char hex[] = "0123456789ABCDEF";
    const unsigned char* b = (const unsigned char*)p;
    int i;
    if (!p) { stub_str(l, "NULL"); return; }
    put(l, '[');
    for (i = 0; i < n; ++i) {
        if (i) put(l, ' ');
        put(l, hex[b[i] >> 4]);
        put(l, hex[b[i] & 15]);
    }
    put(l, ']');
}

void stub_begin(StubLine* l, const char* dll, const char* func) {
    l->len = 0;
    stub_str(l, dll);
    put(l, ' ');
    stub_str(l, func);
    put(l, '(');
}

void stub_end(StubLine* l, long result) {
    char path[MAX_PATH];
    DWORD n, written;
    HANDLE h;
    stub_str(l, ") -> ");
    stub_int(l, result);
    l->buf[l->len++] = '\r';
    l->buf[l->len++] = '\n';
    n = GetEnvironmentVariableA("WINDAS_STUB_LOG", path, sizeof(path));
    if (n == 0 || n >= sizeof(path)) {
        const char* d = "windas_stubs.log";
        int i = 0;
        while (d[i]) { path[i] = d[i]; ++i; }
        path[i] = 0;
    }
    h = CreateFileA(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_ALWAYS,
                    FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return;
    WriteFile(h, l->buf, (DWORD)l->len, &written, NULL);
    CloseHandle(h);
}

#ifdef STUB_NOSTDLIB
/* Entry point when linked without the C runtime (-nostdlib -e _DllMainCRTStartup@12). */
BOOL WINAPI DllMainCRTStartup(HINSTANCE h, DWORD reason, LPVOID reserved) {
    (void)h; (void)reason; (void)reserved;
    return TRUE;
}
#endif
