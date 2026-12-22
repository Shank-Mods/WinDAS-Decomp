// Procedure message tables: <exe dir>\WINDAS\MSG\windas_<a..z>.msg.
// Ground truth: FUN_00421da8 (LoadMsg) and the file-name table built by 0x4215bf.
//
// A message id in a .prc step is a u16: high byte 'A'..'Z' selects the table (windas_a..z.msg),
// low byte is the message number inside the file. CPrcRunDlg::ShowMessages 0x433b56 calls
// LoadMsg((id >> 8) - 'A', id & 0xff).
//
// File format (text, CRLF): lines starting with '$' open a message: "$<number>:<text>". The text
// continues over the following lines (concatenated with no separator) up to the next '$' line or
// end of file. "\n" written as the two characters backslash-n marks a display line break
// (ShowMessages splits on it). Lines starting with '#' are comments only by convention: inside a
// message they are concatenated like any other line (ShowMessages stops at a segment that starts
// with '#').
#pragma once
#include <string>

namespace windas {
namespace prc {

class CMsgTable {
public:
    // msgDir: the WINDAS\MSG directory (the original uses GetModuleFileName's dir + "\WINDAS\MSG\").
    explicit CMsgTable(const std::string& msgDir = std::string()) : m_dir(msgDir) {}
    void SetDir(const std::string& msgDir) { m_dir = msgDir; }
    const std::string& Dir() const { return m_dir; }

    // Original file name for a table index 0..25 ("windas_a.msg" .. "windas_z.msg"); "" if out of
    // range.
    static std::string FileName(int table);

    // Full path that will be opened for a table. The on-disk names of two shipped files use an
    // upper-case extension (windas_r.MSG, windas_s.MSG); Windows opens them case-insensitively, so
    // on other systems we look for a case-insensitive match in the directory.
    std::string ResolvePath(int table) const;

    // Original: 0x421da8 LoadMsg
    // Returns false if the file could not be opened (the original shows the box
    // "FILE OPEN ERR(<path>)" from its catch handler 0x42220b; the caller does that here, see
    // CProcedureRunner::LoadMsg). text receives "" when the number is not found.
    // The result is the whole '$' line (including "$<n>:") followed by every continuation line.
    bool LoadMsg(int table, int number, std::string& text, std::string* openedPath = nullptr) const;

private:
    std::string m_dir;
};

// Parse one message out of a whole file's bytes. Exposed for tests; same semantics as LoadMsg.
std::string FindMessageInText(const std::string& fileBytes, int number);

} // namespace prc
} // namespace windas
