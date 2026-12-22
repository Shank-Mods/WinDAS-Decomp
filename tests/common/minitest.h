// Minimal test framework: TEST(name) { CHECK(cond); CHECK_EQ(a, b); }
// Each test area builds into one exe (see Makefile); main() comes from minitest_main.cpp.
#pragma once
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

namespace minitest {
struct Case { const char* name; std::function<void()> fn; };
inline std::vector<Case>& Registry() { static std::vector<Case> r; return r; }
inline int& Failures() { static int f = 0; return f; }
struct Reg { Reg(const char* n, std::function<void()> f) { Registry().push_back({n, f}); } };
}

#define TEST(name) static void name(); static minitest::Reg reg_##name(#name, name); static void name()
#define CHECK(c) do { if (!(c)) { std::printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); ++minitest::Failures(); } } while (0)
#define CHECK_EQ(a, b) do { auto _a = (a); auto _b = (b); if (!(_a == _b)) { \
    std::printf("  FAIL %s:%d: %s == %s (got %s vs %s)\n", __FILE__, __LINE__, #a, #b, \
    std::to_string((long long)_a).c_str(), std::to_string((long long)_b).c_str()); ++minitest::Failures(); } } while (0)

// Path to the extracted original program; tests that need data skip if it's missing.
#ifndef WINDAS_ORIGINAL
#define WINDAS_ORIGINAL "original/windas"
#endif
