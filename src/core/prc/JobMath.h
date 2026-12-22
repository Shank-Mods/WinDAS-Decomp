// JOB_MATH expression evaluator (CPrcRunDlg::JobMath 0x435ddf), split out so it can be unit
// tested without a runner. The runner calls it with its V tables and log sink.
//
// Behaviour summary (all reproduced on purpose, see docs/rebuild_prc.md):
//  - "Vn=expr". Tokens: identifiers/numbers ([A-Za-z0-9_]+) and the operators & ( ) * + - /.
//    '=' splits off the left-hand side. Every other character (space, '.', ',', '^', ...) is
//    dropped, so "1.5" is the number 15.
//  - Operands are pushed with sscanf("%f"). V1..V100 are replaced by their value ("0" plus a log
//    line if not set). Other identifiers fail sscanf and leave the stack slot unchanged.
//  - Precedence: ( =1, & + - =2, * / =3, left-assoc. Unary minus does not exist: "-5" gives 5.
//  - Arithmetic is IEEE float; '&' truncates both operands to 16 bits (_ftol) and ANDs them.
//  - Result: V[n] = (short)_ftol(top) for 1 <= n <= 99 only (substitution accepts V100).
#pragma once
#include "common/types.h"
#include <functional>
#include <string>

namespace windas {
namespace prc {

// V variables as laid out by the original (V[0..100] at 0x4601d8, set flags at 0x460170).
struct PrcVars {
    short V[101];
    BYTE  Vset[104];
    PrcVars() { Clear(); }
    void Clear() {
        for (int i = 0; i < 101; ++i) V[i] = 0;
        for (int i = 0; i < 104; ++i) Vset[i] = 0;
    }
};

using PrcLogFn = std::function<void(const std::string&)>;

// MSVC6 _ftol (0x449c40) followed by a 16-bit store: truncate toward zero to int64, keep the low
// 16 bits. NaN/inf/out-of-int64-range give the x87 "integer indefinite" 0x8000000000000000,
// whose low 16 bits are 0.
short FtolShort(float f);

// MSVC6 sscanf("%f") on one token. Returns false (and leaves out unchanged) when the token does
// not start with a number.
bool ScanFloat(const std::string& s, float& out);

// Original: 0x435ddf CPrcRunDlg::JobMath
// Evaluates expr against vars, logging exactly the lines the original adds to the log list.
// Returns the evaluated stack top (A[1]) for tests.
float JobMathEval(const std::string& expr, PrcVars& vars, const PrcLogFn& log);

} // namespace prc
} // namespace windas
