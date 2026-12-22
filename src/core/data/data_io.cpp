#include "data_io.h"
#include <cstring>
#include <fstream>

namespace windas {

bool CFileReader::Open(const std::string& path) {
    Bytes data;
    if (!ReadWholeFile(path, data)) return false;
    m_data.swap(data);
    m_pos = 0;
    return true;
}

void CFileReader::Attach(const Bytes& data) {
    m_data = data;
    m_pos = 0;
}

unsigned CFileReader::Read(void* buf, unsigned n) {
    std::size_t left = m_data.size() - m_pos;
    unsigned got = n < left ? n : static_cast<unsigned>(left);
    if (got) std::memcpy(buf, m_data.data() + m_pos, got);
    m_pos += got;
    return got;
}

unsigned CFileReader::Skip(unsigned n) {
    std::size_t left = m_data.size() - m_pos;
    unsigned got = n < left ? n : static_cast<unsigned>(left);
    m_pos += got;
    return got;
}

void CFileWriter::Write(const void* buf, unsigned n) {
    const BYTE* p = static_cast<const BYTE*>(buf);
    m_data.insert(m_data.end(), p, p + n);
}

bool CFileWriter::SaveAs(const std::string& path) const {
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    if (!f) return false;
    f.write(reinterpret_cast<const char*>(m_data.data()), static_cast<std::streamsize>(m_data.size()));
    return static_cast<bool>(f);
}

static MessageBoxFn& Sink() {
    static MessageBoxFn s;
    return s;
}

void SetDataMessageBox(MessageBoxFn fn) { Sink() = std::move(fn); }

void DataMessageBox(const std::string& text) {
    if (Sink()) Sink()(text);
}

bool DataFileExists(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return static_cast<bool>(f);
}

std::string JoinPath(const std::string& dir, const std::string& name) {
    if (dir.empty()) return name;
    char last = dir[dir.size() - 1];
    if (last == '/' || last == '\\') return dir + name;
    return dir + "/" + name;
}

std::string FieldString(const char* field, std::size_t size) {
    std::size_t n = 0;
    while (n < size && field[n] != '\0') ++n;
    return std::string(field, n);
}

} // namespace windas
