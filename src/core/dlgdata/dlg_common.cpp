#include "dlgdata/dlg_common.h"
#include <cstdio>
#include <cstring>

namespace windas {

std::string StrFormat(const char* fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    int n = std::vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n < 0) return std::string();
    if (n < (int)sizeof(buf)) return std::string(buf, (std::size_t)n);
    std::string big((std::size_t)n + 1, '\0');
    va_start(ap, fmt);
    std::vsnprintf(&big[0], big.size(), fmt, ap);
    va_end(ap);
    big.resize((std::size_t)n);
    return big;
}

void BoundedStrcpy(char* dst, std::size_t size, const std::string& src)
{
    if (size == 0) return;
    std::size_t n = src.size() < size - 1 ? src.size() : size - 1;
    std::memcpy(dst, src.data(), n);
    dst[n] = '\0';
}

CtlColorResult DlgCtlColor3(int nCtlColor, DWORD dlgBrush, DWORD listBrush, DWORD staticBrush)
{
    CtlColorResult r;
    if (nCtlColor == kCTLCOLOR_DLG) {
        r.custom = true; r.transparent = true; r.brushColor = dlgBrush;
    } else if (nCtlColor == kCTLCOLOR_LISTBOX) {
        r.custom = true; r.transparent = true; r.setTextColor = true; r.textColor = 0; r.brushColor = listBrush;
    } else if (nCtlColor == kCTLCOLOR_STATIC) {
        r.custom = true; r.transparent = true; r.brushColor = staticBrush;
    }
    return r;
}

// ---- StdioDlgFile ----

StdioDlgFile::~StdioDlgFile() { Close(); }

int StdioDlgFile::Open(const std::string& path, unsigned mode)
{
    Close();   // DEVIATION: CFile::Open on an open CFile leaks the old handle in the original
    const char* m = (mode & modeCreate) ? "wb" : ((mode & 3) == modeWrite ? "r+b" : "rb");
    m_fp = std::fopen(path.c_str(), m);
    return m_fp ? 1 : 0;
}

unsigned StdioDlgFile::Read(void* buf, unsigned n)
{
    if (!m_fp) return 0;
    return (unsigned)std::fread(buf, 1, n, static_cast<FILE*>(m_fp));
}

void StdioDlgFile::Write(const void* buf, unsigned n)
{
    if (m_fp) std::fwrite(buf, 1, n, static_cast<FILE*>(m_fp));
}

void StdioDlgFile::Close()
{
    if (m_fp) std::fclose(static_cast<FILE*>(m_fp));
    m_fp = nullptr;
}

// ---- MemoryDlgFile ----

int MemoryDlgFile::Open(const std::string& path, unsigned mode)
{
    if (failOpen) return 0;
    openedPath = path;
    if (mode & modeCreate) data.clear();
    m_pos = 0;
    m_open = true;
    return 1;
}

unsigned MemoryDlgFile::Read(void* buf, unsigned n)
{
    if (!m_open) return 0;
    std::size_t left = data.size() - m_pos;
    std::size_t k = n < left ? n : left;
    if (k) std::memcpy(buf, data.data() + m_pos, k);
    m_pos += k;
    return (unsigned)k;
}

void MemoryDlgFile::Write(const void* buf, unsigned n)
{
    if (!m_open) return;
    const BYTE* p = static_cast<const BYTE*>(buf);
    if (m_pos + n > data.size()) data.resize(m_pos + n);
    std::memcpy(data.data() + m_pos, p, n);
    m_pos += n;
}

} // namespace windas
