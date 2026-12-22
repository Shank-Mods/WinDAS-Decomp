#include "types.h"
#include <fstream>
#include <iterator>

namespace windas {
bool ReadWholeFile(const std::string& path, Bytes& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}
} // namespace windas
