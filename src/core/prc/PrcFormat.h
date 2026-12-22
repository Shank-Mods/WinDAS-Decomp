// printf-style formatting into std::string (stands in for MFC CString::Format).
#pragma once
#include <cstdarg>
#include <cstdio>
#include <string>

namespace windas {
namespace prc {

#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
inline std::string Fmt(const char* fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    int n = std::vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n < 0) return std::string();
    if ((size_t)n < sizeof(buf)) return std::string(buf, (size_t)n);
    std::string big((size_t)n + 1, '\0');
    va_start(ap, fmt);
    std::vsnprintf(&big[0], big.size(), fmt, ap);
    va_end(ap);
    big.resize((size_t)n);
    return big;
}

} // namespace prc
} // namespace windas
