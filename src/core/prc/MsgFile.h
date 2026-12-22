// CMsgFile: the message-file reader of Message.cpp (vtable 0x451798, size 4 = vtable only).
// ReadAllLines reads <cwd>\WINDAS\MSG\windas_0.msg line by line; FindLine lists the message numbers
// ("$<n>:" lines) of one windas_<a..z>.msg table. Neither has a caller in the original (LoadMsg 0x421da8,
// CMsgTable::LoadMsg here, is what the procedure runner uses). Paths go through CMsgTable's file names and
// case-insensitive lookup.
// Ground truth: decomp/raw 0x421774..0x421c9f, 0x4215b0..0x42176d and the disassembly.
#pragma once
#include <functional>
#include <string>
#include <vector>

namespace windas {
namespace prc {

// The static CString g_msgFileNames[26] (0x45fe80), "windas_a.msg" .. "windas_z.msg".
// Original: 0x4215bf _StaticCtor_g_msgFileNames
const std::vector<std::string>& MsgFileNames();
// Original: 0x4215b0 _StaticInit_g_msgFileNames (ctor + atexit registration)
// Original: 0x42174a _StaticAtexit_g_msgFileNames (atexit(_StaticDtor))
// Original: 0x42175c _StaticDtor_g_msgFileNames (destroys the 26 CStrings)
// (The three are what a function-local static gives in C++; no separate functions here.)

class CMsgFile {
public:
    // Original: 0x421774 CMsgFile::CMsgFile
    // cwd: GetCurrentDirectory (the original's base, not the exe folder); messageBox: AfxMessageBox(text).
    explicit CMsgFile(const std::string& cwd = std::string(),
                      std::function<void(const std::string&)> messageBox = nullptr);
    // Original: 0x42178b CMsgFile::~CMsgFile
    // Original: 0x422310 (scalar deleting destructor, vtable slot 0)
    virtual ~CMsgFile();

    // Original: 0x42179f CMsgFile::ReadAllLines
    // Every line of windas_0.msg into out[0..], newline removed (CStdioFile::ReadString). Returns the count,
    // or 0 after the box "File OPEN ERR(windas_0.msg)".
    // DEVIATION: the original writes into the caller's CString array with no bound; here a vector.
    short ReadAllLines(std::vector<std::string>& out) const;

    // Original: 0x4219cf CMsgFile::FindLine
    // For every line of table `table` that starts with '$' and has ':' at position 2..9, the characters
    // between are strcpy'd to out, and out advances 4 bytes (so numbers longer than 3 digits are overwritten
    // by the next one's first bytes). Returns the count, or 0 after "FILE OPEN ERR(<path>)".
    // DEVIATION: `outSize` bounds the writes (the original has no bound); lines are cut at 255 characters
    // (the original's strcpy into char[256] overflows on longer lines).
    short FindLine(short table, char* out, std::size_t outSize) const;
    // The same numbers as strings (rebuild helper, not in the original).
    std::vector<std::string> MessageNumbers(short table) const;

    std::string MsgDir() const;   // <cwd>\WINDAS\MSG

private:
    std::string m_cwd;
    std::function<void(const std::string&)> m_box;
};

} // namespace prc
} // namespace windas
