// File and message helpers for the data layer (model DB, .mdl, .chs, .std).
//
// The original reads every data file through MFC's CFile: Open(path, modeRead|shareDenyNone = 0x40),
// then Read(buf, n), which copies up to n bytes and returns how many it copied (fewer at end of
// file, never an error). CFileReader reproduces exactly that on an in-memory copy of the file, so the
// loaders can be ported call for call. CFileWriter is the CFile::Write side (modeCreate|modeWrite).
//
// AfxMessageBox is replaced by a settable sink so the core stays UI-free; the MFC layer installs
// a sink that shows a real message box, tests install one that records the text.
#pragma once
#include "common/types.h"
#include <functional>
#include <string>

namespace windas {

class CFileReader {
public:
    // CFile::Open(path, 0x40). Returns false if the file can't be opened (Open returns 0).
    bool Open(const std::string& path);
    // Use a buffer instead of a file (tests, or data already in memory).
    void Attach(const Bytes& data);
    // CFile::Read: copies min(n, bytes left), returns the count.
    unsigned Read(void* buf, unsigned n);
    // Read n bytes and throw them away (used only by the DEVIATION guards; keeps the file position
    // where the original would have it).
    unsigned Skip(unsigned n);
    std::size_t GetPosition() const { return m_pos; }
    std::size_t GetLength() const { return m_data.size(); }

private:
    Bytes m_data;
    std::size_t m_pos = 0;
};

class CFileWriter {
public:
    void Write(const void* buf, unsigned n);
    const Bytes& Data() const { return m_data; }
    // CFile::Open(path, modeCreate|modeWrite (|shareDenyWrite)) + the writes. False if it can't be created.
    bool SaveAs(const std::string& path) const;

private:
    Bytes m_data;
};

// AfxMessageBox(text, 0, 0) replacement. Default sink does nothing.
using MessageBoxFn = std::function<void(const std::string&)>;
void SetDataMessageBox(MessageBoxFn fn);
void DataMessageBox(const std::string& text);

// True if a file exists and can be opened for reading.
bool DataFileExists(const std::string& path);

// The original builds paths as <exe dir> + "\\data\\" + name and <exe dir> + "\\mdlsel.ins".
// We join with '/' so the code also runs off Windows (Windows accepts both separators).
std::string JoinPath(const std::string& dir, const std::string& name);

// Copy a NUL-terminated string out of a fixed-size char field (stops at the field end if no NUL).
std::string FieldString(const char* field, std::size_t size);

} // namespace windas
