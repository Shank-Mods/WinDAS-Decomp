// Direct tests of the JOB_MATH evaluator (CPrcRunDlg::JobMath 0x435ddf) and its quirks.
#include "minitest.h"
#include "prc/JobMath.h"
#include <cmath>
#include <vector>

using namespace windas::prc;

namespace {
struct Calc {
    PrcVars v;
    std::vector<std::string> log;
    short Run(const std::string& expr, int target) {
        log.clear();
        JobMathEval(expr, v, [this](const std::string& s) { log.push_back(s); });
        return v.V[target];
    }
    void Set(int n, short val) { v.V[n] = val; v.Vset[n] = 1; }
};
} // namespace

TEST(jobmath_basic_and_log_lines) {
    Calc c;
    c.Set(1, 128);
    CHECK_EQ(c.Run("V2=(V1*10+110*127)/137", 2), 111);   // 15250/137 = 111.3
    CHECK_EQ(c.v.Vset[2], 1);
    CHECK_EQ((int)c.log.size(), 3);
    CHECK(c.log[0] == std::string("V2=(V1*10+110*127)/137") + std::string(18, ' ') + " ");   // "%-40s "
    CHECK(c.log[1] == "V1  :Value = 128   ");
    CHECK(c.log[2] == "V2  :Value = 111   ");
}

TEST(jobmath_shipped_expressions) {
    Calc c;
    c.Set(1, 300);
    CHECK_EQ(c.Run("V2=V1&127", 2), 44);
    c.Set(1, 5);
    CHECK_EQ(c.Run("V1=0-V1", 1), -5);
    c.Set(1, 100);
    c.Set(11, 20);
    CHECK_EQ(c.Run("V21=((V1*60)-(11*V11))/49", 21), 117);   // (6000-220)/49 = 117.96
    c.Set(100, 7);
    CHECK_EQ(c.Run("V10=V100+25", 10), 32);                  // V100 is substituted
    c.Set(10, 50);
    c.Set(11, 150);
    CHECK_EQ(c.Run("V12=(V11-V10)*255/220+V10-V11", 12), 15); // 115.909-100 = 15.909
}

TEST(jobmath_unary_minus_is_ignored) {
    Calc c;
    CHECK_EQ(c.Run("V1=-5", 1), 5);
    CHECK_EQ(c.Run("V1=2*-3", 1), 3);    // postfix "2 * 3 -": both operators underflow into A[0]
}

TEST(jobmath_dot_and_other_chars_dropped) {
    Calc c;
    CHECK_EQ(c.Run("V3=1.5*2", 3), 30);        // "1.5" -> "15"
    CHECK_EQ(c.Run("V3 = 4 ^ 2", 3), 42);      // spaces and '^' dropped: "42"
}

TEST(jobmath_unbalanced_paren) {
    Calc c;
    c.Set(1, 13);
    CHECK_EQ(c.Run("V2=((V1+2)/5", 2), 3);     // shipped expression with a missing ')'
    // DEVIATION guard: a stray ')' no longer walks below the stack bottom.
    CHECK_EQ(c.Run("V2=2)+3", 2), 5);
}

TEST(jobmath_float_and_truncation) {
    Calc c;
    CHECK_EQ(c.Run("V1=3/2*2", 1), 3);         // float division, not integer
    CHECK_EQ(c.Run("V1=0-7/2", 1), -3);        // _ftol truncates toward zero
    CHECK_EQ(c.Run("V1=16777217", 1), 0);      // float rounds to 2^24 -> low 16 bits 0
    CHECK_EQ(c.Run("V1=16777219", 1), 4);      // -> 16777220 = 0x1000004
    CHECK_EQ(c.Run("V1=40000", 1), -25536);    // 16-bit store
    CHECK_EQ(c.Run("V1=70000*1", 1), 4464);
    CHECK_EQ(c.Run("V1=1/0", 1), 0);           // inf -> integer indefinite -> 0
    CHECK_EQ(c.Run("V1=0/0", 1), 0);           // NaN -> 0
}

TEST(jobmath_and_precedence) {
    Calc c;
    CHECK_EQ(c.Run("V4=6&3+1", 4), 3);         // & binds like + and is left-assoc: (6&3)+1
    CHECK_EQ(c.Run("V4=12&10*2", 4), 4);       // * binds tighter: 12 & 20
    CHECK_EQ(c.Run("V4=0-1&255", 4), 255);     // (-1) & 255 on 16-bit values
}

TEST(jobmath_v_ranges) {
    Calc c;
    c.v.V[100] = 0;
    c.Run("V100=5", 100);
    CHECK_EQ(c.v.V[100], 0);                   // assignment only to V1..V99
    CHECK_EQ(c.v.Vset[100], 0);
    CHECK_EQ(c.Run("V99=5", 99), 5);
    c.Run("V0=5", 0);
    CHECK_EQ(c.v.Vset[0], 0);
    CHECK_EQ(c.Run("V65537=3", 1), 3);         // atoi -> short: 65537 becomes 1
    // unset variable: "0" and a log line
    CHECK_EQ(c.Run("V5=V9+1", 5), 1);
    CHECK((int)c.log.size() == 3);
    CHECK(c.log[1] == "V9  :Value is not set. ( =0 )");
    // V101 is not substituted: sscanf fails, the slot keeps its (zero) value
    c.Set(1, 9);
    CHECK_EQ(c.Run("V6=V101+2", 6), 2);
    CHECK_EQ(c.Run("V6=ABC+2", 6), 2);
}

TEST(jobmath_no_assignment) {
    Calc c;
    c.Set(1, 7);
    float r = JobMathEval("V1+1", c.v, [](const std::string&) {});
    CHECK(r == 8.0f);
    CHECK_EQ(c.v.V[1], 7);
}

TEST(jobmath_ftol_and_scan_helpers) {
    CHECK_EQ(FtolShort(1.9f), 1);
    CHECK_EQ(FtolShort(-1.9f), -1);
    CHECK_EQ(FtolShort(65535.0f), -1);
    CHECK_EQ(FtolShort(std::nanf("")), 0);
    float f = 42.0f;
    CHECK(!ScanFloat("V1", f) && f == 42.0f);
    CHECK(ScanFloat("12abc", f) && f == 12.0f);
    CHECK(ScanFloat("1e3", f) && f == 1000.0f);
    CHECK(ScanFloat("0x10", f) && f == 0.0f);   // MSVC %f has no hex floats
}
