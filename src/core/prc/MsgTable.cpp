#include "prc/MsgTable.h"
#include "common/types.h"
#include <cctype>
#include <climits>
#include <cstring>
#include <filesystem>
#include <vector>

namespace windas {
namespace prc {

namespace {

// CStdioFile (text mode) + ReadString(CString&): CRLF -> LF, the LF is stripped, a Ctrl-Z (0x1A)
// ends the file (MSVC CRT text-mode read), a last line without LF is still returned.
std::vector<std::string> SplitTextModeLines(const std::string& bytes) {
    std::vector<std::string> lines;
    size_t end = bytes.find('\x1a');
    if (end == std::string::npos) end = bytes.size();
    std::string cur;
    bool any = false;
    for (size_t i = 0; i < end; ++i) {
        char c = bytes[i];
        if (c == '\r' && i + 1 < end && bytes[i + 1] == '\n') continue;  // text-mode CRLF -> LF
        if (c == '\n') {
            lines.push_back(cur);
            cur.clear();
            any = false;
            continue;
        }
        cur += c;
        any = true;
    }
    if (any) lines.push_back(cur);
    return lines;
}

// sscanf(buf, "%d", &shortVar): returns false when no digits (the variable is left unchanged).
// The original stores into a short local, so only the low 16 bits are compared.
bool ScanInt(const char* s, int& out) {
    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r' || *s == '\v' || *s == '\f') ++s;
    bool neg = false;
    if (*s == '+' || *s == '-') { neg = (*s == '-'); ++s; }
    if (!std::isdigit((unsigned char)*s)) return false;
    unsigned int v = 0;
    while (std::isdigit((unsigned char)*s)) { v = v * 10u + (unsigned)(*s - '0'); ++s; }
    out = neg ? (int)(0u - v) : (int)v;
    return true;
}

} // namespace

std::string CMsgTable::FileName(int table) {
    if (table < 0 || table > 25) return std::string();
    std::string n = "windas_";
    n += (char)('a' + table);
    n += ".msg";
    return n;
}

std::string CMsgTable::ResolvePath(int table) const {
    std::string name = FileName(table);
    if (name.empty()) return std::string();
    namespace fs = std::filesystem;
    fs::path dir = m_dir.empty() ? fs::path(".") : fs::path(m_dir);
    fs::path exact = dir / name;
    std::error_code ec;
    if (fs::exists(exact, ec)) return exact.string();
    // Case-insensitive lookup (Windows file-system semantics).
    for (fs::directory_iterator it(dir, ec), endIt; !ec && it != endIt; it.increment(ec)) {
        std::string fn = it->path().filename().string();
        if (fn.size() != name.size()) continue;
        bool same = true;
        for (size_t i = 0; i < fn.size() && same; ++i)
            same = std::tolower((unsigned char)fn[i]) == std::tolower((unsigned char)name[i]);
        if (same) return it->path().string();
    }
    return exact.string();
}

std::string FindMessageInText(const std::string& fileBytes, int number) {
    std::vector<std::string> lines = SplitTextModeLines(fileBytes);
    // local_328: 256-byte line buffer that keeps stale bytes from earlier (longer) lines; the
    // header scan reads indices 1..9 even past the current line's NUL, so we keep it too.
    char buf[256];
    std::memset(buf, 0, sizeof(buf));
    // local_124[0]: last number parsed. Uninitialised in the original.
    // UNSURE: initial value is stack garbage; INT_MIN never matches a 0..255 message number.
    int parsed = INT_MIN;
    const short want = (short)number;
    auto copyLine = [&](const std::string& s) {
        // DEVIATION: original strcpy()s the line into the 256-byte buffer without a bound; a line
        // of 256+ characters overflows the stack. We truncate the copy (only bytes 0..9 are read).
        size_t n = s.size() < sizeof(buf) - 1 ? s.size() : sizeof(buf) - 1;
        std::memcpy(buf, s.data(), n);
        buf[n] = 0;
    };
    for (size_t li = 0; li < lines.size(); ++li) {
        copyLine(lines[li]);
        if (buf[0] != '$') continue;
        char num[10];            // local_128 (4 bytes in the original; up to 8 digits spill into
        int numLen = 0;          // the next locals, which are dead at that point)
        for (int k = 1; k < 10; ++k) {
            if (buf[k] == ':') {
                num[numLen] = 0;
                int v;
                if (ScanInt(num, v)) parsed = v;
                if (parsed != INT_MIN && (short)parsed == want) {
                    std::string result = lines[li];
                    for (size_t lj = li + 1; lj < lines.size(); ++lj) {
                        copyLine(lines[lj]);
                        if (buf[0] == '$') break;
                        result += lines[lj];
                    }
                    return result;
                }
                break;
            }
            num[numLen++] = buf[k];
        }
    }
    return std::string();
}

// Original: 0x421da8 LoadMsg
bool CMsgTable::LoadMsg(int table, int number, std::string& text, std::string* openedPath) const {
    text.clear();
    // DEVIATION: original indexes its 26-entry CString table without a bounds check (a message id
    // whose high byte is not 'A'..'Z' reads outside it). We return "" for such ids.
    if (table < 0 || table > 25) {
        if (openedPath) openedPath->clear();
        return true;
    }
    std::string path = ResolvePath(table);
    if (openedPath) *openedPath = path;
    Bytes data;
    if (!ReadWholeFile(path, data)) return false;
    std::string bytes(data.begin(), data.end());
    text = FindMessageInText(bytes, number);
    return true;
}

} // namespace prc
} // namespace windas
