// CMsgFile: see MsgFile.h.
#include "prc/MsgFile.h"
#include "prc/MsgTable.h"
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace windas {
namespace prc {

namespace {

// CStdioFile (text mode) + ReadString loop: lines split at '\n', a '\r' before it removed, a last line
// without '\n' still returned.
bool ReadLines(const std::string& path, std::vector<std::string>& lines)
{
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    std::string all = ss.str();
    std::size_t pos = 0;
    while (pos < all.size()) {
        std::size_t nl = all.find('\n', pos);
        std::string line = all.substr(pos, nl == std::string::npos ? std::string::npos : nl - pos);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
        if (nl == std::string::npos) break;
        pos = nl + 1;
    }
    return true;
}

// Case-insensitive lookup of a file name in dir (Windows semantics); dir/name if nothing matches.
std::string FindInDir(const std::string& dir, const std::string& name)
{
    CMsgTable t(dir);
    for (int i = 0; i < 26; ++i)
        if (CMsgTable::FileName(i) == name) return t.ResolvePath(i);
    return dir + "/" + name;
}

} // namespace

// Original: 0x4215b0 _StaticInit_g_msgFileNames
// Original: 0x4215bf _StaticCtor_g_msgFileNames
// Original: 0x42174a _StaticAtexit_g_msgFileNames
// Original: 0x42175c _StaticDtor_g_msgFileNames
const std::vector<std::string>& MsgFileNames()
{
    static const std::vector<std::string> names = [] {
        std::vector<std::string> v;
        for (int i = 0; i < 26; ++i) v.push_back(CMsgTable::FileName(i));
        return v;
    }();
    return names;
}

// Original: 0x421774 CMsgFile::CMsgFile
CMsgFile::CMsgFile(const std::string& cwd, std::function<void(const std::string&)> messageBox)
    : m_cwd(cwd), m_box(std::move(messageBox))
{
}

// Original: 0x42178b CMsgFile::~CMsgFile
// Original: 0x422310 (scalar deleting destructor)
CMsgFile::~CMsgFile() = default;

// A sub-directory of dir matched case-insensitively (the shipped tree is "WinDAS\Msg"; Windows opens
// "WINDAS\MSG" either way). dir/name if nothing matches.
static std::string SubDirNoCase(const std::string& dir, const std::string& name)
{
    namespace fs = std::filesystem;
    std::error_code ec;
    if (fs::is_directory(fs::path(dir) / name, ec)) return (fs::path(dir) / name).string();
    for (fs::directory_iterator it(dir, ec), endIt; !ec && it != endIt; it.increment(ec)) {
        std::string fn = it->path().filename().string();
        if (fn.size() != name.size()) continue;
        bool same = true;
        for (std::size_t i = 0; i < fn.size() && same; ++i)
            same = std::tolower((unsigned char)fn[i]) == std::tolower((unsigned char)name[i]);
        if (same) return it->path().string();
    }
    return (fs::path(dir) / name).string();
}

std::string CMsgFile::MsgDir() const
{
    // cwd + "\WINDAS\MSG\"
    std::string base = m_cwd.empty() ? std::string(".") : m_cwd;
    return SubDirNoCase(SubDirNoCase(base, "WINDAS"), "MSG");
}

// Original: 0x42179f CMsgFile::ReadAllLines
short CMsgFile::ReadAllLines(std::vector<std::string>& out) const
{
    std::string path = MsgDir() + "/windas_0.msg";
    std::vector<std::string> lines;
    if (!ReadLines(path, lines)) {
        if (m_box) m_box("File OPEN ERR(windas_0.msg)");
        return 0;
    }
    out = lines;
    return static_cast<short>(lines.size());
}

// Original: 0x4219cf CMsgFile::FindLine
short CMsgFile::FindLine(short table, char* out, std::size_t outSize) const
{
    // DEVIATION: an index outside 0..25 reads past g_msgFileNames in the original; here: open error.
    std::string name = table >= 0 && table < 26 ? MsgFileNames()[static_cast<std::size_t>(table)] : std::string();
    std::string path = MsgDir() + "/" + name;
    std::vector<std::string> lines;
    if (name.empty() || !ReadLines(FindInDir(MsgDir(), name), lines)) {
        if (m_box) m_box("FILE OPEN ERR(" + path + ")");
        return 0;
    }
    short count = 0;
    std::size_t off = 0;
    for (const std::string& full : lines) {
        std::string line = full.substr(0, 255);   // strcpy into char[256]
        if (line.empty() || line[0] != '$') continue;
        char num[16];
        int n = 0;
        for (int i = 1; i < 10; ++i) {
            char ch = i < static_cast<int>(line.size()) ? line[static_cast<std::size_t>(i)] : '\0';
            if (ch == ':') {
                num[n] = '\0';
                ++count;
                std::size_t len = std::strlen(num) + 1;
                if (out && off + len <= outSize) std::memcpy(out + off, num, len);
                off += 4;
                break;
            }
            // UNSURE: past the end of a short line the original keeps reading the stale bytes of its
            // 256-byte buffer (from longer earlier lines); here the NUL ends the scan without a match.
            if (ch == '\0') break;
            num[n++] = ch;
        }
    }
    return count;
}

std::vector<std::string> CMsgFile::MessageNumbers(short table) const
{
    std::vector<std::string> v;
    std::vector<std::string> lines;
    std::string name = table >= 0 && table < 26 ? MsgFileNames()[static_cast<std::size_t>(table)] : std::string();
    if (name.empty() || !ReadLines(FindInDir(MsgDir(), name), lines)) return v;
    for (const std::string& line : lines) {
        if (line.empty() || line[0] != '$') continue;
        std::size_t c = line.find(':');
        if (c != std::string::npos && c >= 1 && c <= 9) v.push_back(line.substr(1, c - 1));
    }
    return v;
}

} // namespace prc
} // namespace windas
