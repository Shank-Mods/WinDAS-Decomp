#include "prc/JobMath.h"
#include "prc/PrcFormat.h"
#include <cmath>
#include <cstdlib>

namespace windas {
namespace prc {

namespace {

// MSVC C-locale character classes for 7-bit ASCII.
bool IsAlpha(unsigned char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
bool IsDigit(unsigned char c) { return c >= '0' && c <= '9'; }

// MSVC6 atoi: skip white space, optional sign, digits; accumulates without overflow checks.
int MsAtoi(const char* s) {
    while (*s == ' ' || (*s >= '\t' && *s <= '\r')) ++s;
    bool neg = false;
    if (*s == '+' || *s == '-') { neg = (*s == '-'); ++s; }
    unsigned int v = 0;
    while (IsDigit((unsigned char)*s)) { v = v * 10u + (unsigned)(*s - '0'); ++s; }
    return neg ? (int)(0u - v) : (int)v;
}

// The original's 8-byte element {CString; short; short} of the two token arrays local_3ec / local_14c
// (30 each). JobMath builds and destroys them with the eh vector constructor/destructor iterators,
// passing the struct's implicit constructor and destructor:
// Original: 0x438820 (compiler-generated: Token::Token, implicit default ctor = CString::CString(&text); was ConstructElement)
// Original: 0x438840 (compiler-generated: Token::~Token, implicit dtor = CString::~CString(&text); was DestructElement)
struct Token {
    std::string text;
    short type;   // 0 none, 1 identifier, 2 operator, 3 number
    short prio;
};

const int kMaxTokens = 30;   // CString token[30] at local_3ec
const int kPad = 32;         // DEVIATION padding, see below

} // namespace

short FtolShort(float f) {
    if (std::isnan(f) || !(std::fabs((double)f) < 9223372036854775808.0)) return 0;
    long long v = (long long)f;               // truncation toward zero, like _ftol's chop mode
    return (short)(WORD)((unsigned long long)v & 0xFFFFu);
}

bool ScanFloat(const std::string& s, float& out) {
    // MSVC6 scanf %f: [ws][sign]digits[.digits][(e|E)[sign]digits]. JOB_MATH tokens never contain
    // white space, signs or '.', so only digits and an exponent can appear.
    size_t i = 0;
    while (i < s.size() && (s[i] == ' ' || (s[i] >= '\t' && s[i] <= '\r'))) ++i;
    size_t start = i;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) ++i;
    size_t digits = i;
    while (i < s.size() && IsDigit((unsigned char)s[i])) ++i;
    if (i == digits) return false;
    std::string num = s.substr(start, i - start);
    if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
        // UNSURE: "1e" (exponent letter without digits). MSVC6's scanf collects "1e" and converts
        // it as 1.0; we do the same. No shipped expression contains such a token.
        size_t j = i + 1;
        std::string exp = "e";
        if (j < s.size() && (s[j] == '+' || s[j] == '-')) exp += s[j++];
        size_t ed = j;
        while (j < s.size() && IsDigit((unsigned char)s[j])) exp += s[j++];
        if (j > ed) num += exp;
    }
    // MSVC converts the collected text to double and stores it as float.
    out = (float)std::strtod(num.c_str(), nullptr);
    return true;
}

// Original: 0x435ddf CPrcRunDlg::JobMath
float JobMathEval(const std::string& exprIn, PrcVars& vars, const PrcLogFn& log) {
    // DEVIATION: original strcpy()s the expression into char[60]; a longer one (the record field
    // allows 101 bytes) overruns the stack frame. We keep the first 59 characters. The longest
    // expression in the shipped files is far shorter (checked by the tests).
    std::string expr = exprIn.size() > 59 ? exprIn.substr(0, 59) : exprIn;

    // DEVIATION: arrays are padded so that the original's out-of-range accesses (token/stack/
    // output index 30, eval stack below A[-1]) stay inside our own storage.
    Token tok[kMaxTokens + kPad];
    for (int i = 0; i < kMaxTokens + kPad; ++i) { tok[i].type = 0; tok[i].prio = 0; }
    std::string cur;     // local_150
    std::string lhs;     // local_478

    log(Fmt("%-40s ", exprIn.c_str()));

    int n = 1;           // local_54
    for (size_t i = 0; i < expr.size(); ++i) {
        unsigned char c = (unsigned char)expr[i];
        // UNSURE: bytes >= 0x80 reach MSVC's isalnum() as negative ints (undefined); treated as
        // "other" (ignored) here.
        bool word = c < 0x80 && (IsAlpha(c) || IsDigit(c) || c == '_');
        if (word) {
            if (IsAlpha(c) || c == '_') {
                tok[n].type = 1;
                cur += (char)c;
            } else {
                if (tok[n].type == 0) tok[n].type = 3;
                cur += (char)c;
            }
            continue;
        }
        switch (c) {
        case '&': case '(': case ')': case '*': case '+': case '-': case '/':
            // DEVIATION: original writes past token[29] for expressions with more than 29 tokens.
            if (n + 1 >= kMaxTokens + kPad - 1) break;
            if (!cur.empty()) {
                tok[n].text = cur;
                tok[n + 1].text = std::string(1, (char)c);
                tok[n + 1].type = 2;
                cur.clear();
                n += 2;
            } else {
                tok[n].text = std::string(1, (char)c);
                tok[n].type = 2;
                cur.clear();
                n += 1;
            }
            break;
        case '=':
            lhs = cur;
            cur.clear();
            break;
        default:
            break;   // everything else is dropped
        }
    }
    if (!cur.empty()) tok[n].text = cur;
    else --n;

    // Priorities
    for (int i = 1; i <= n; ++i) {
        if (tok[i].type == 1 || tok[i].type == 3) {
            tok[i].prio = 5;
        } else if (tok[i].type == 2) {
            char c0 = tok[i].text.empty() ? 0 : tok[i].text[0];
            switch (c0) {
            case '&': case '+': case '-': tok[i].prio = 2; break;
            case '(': tok[i].prio = 1; break;
            case ')': tok[i].prio = 5; break;
            case '*': case '/': tok[i].prio = 3; break;
            case '^': tok[i].prio = 4; break;   // never produced: '^' is dropped by the tokenizer
            default: break;
            }
        }
    }

    // V substitution
    for (int i = 1; i <= n; ++i) {
        if (tok[i].type == 1 && !tok[i].text.empty() && tok[i].text[0] == 'V') {
            // DEVIATION: original strcpy()s the token into char[12]; longer tokens overrun the
            // frame. atoi reads the same digits either way.
            short vn = (short)MsAtoi(tok[i].text.c_str() + 1);
            if (vn > 0 && vn < 101) {
                if (vars.Vset[vn] == 0) {
                    tok[i].text = "0";
                    log(Fmt("V%-3d:Value is not set. ( =0 )", (int)vn));
                } else {
                    tok[i].text = Fmt("%d", (int)vars.V[vn]);
                    log(Fmt("V%-3d:Value = %-6d", (int)vn, (int)vars.V[vn]));
                }
            }
        }
    }

    // Infix -> postfix (operands are pushed on the operator stack too; see header).
    Token stack[kMaxTokens + kPad];
    std::string out[kMaxTokens + kPad];
    int sp = 1, o = 1;
    stack[1].text = "BOTTOM";
    stack[1].prio = 0;
    for (int i = 1; i <= n; ++i) {
        char c0 = tok[i].text.empty() ? 0 : tok[i].text[0];
        if (c0 == '(') {
            ++sp;
            stack[sp].text = tok[i].text;
            stack[sp].prio = tok[i].prio;
        } else if (c0 == ')') {
            // Original: do { out = top; pop; } while (top != "("); pop;
            // DEVIATION: with no matching '(' the original keeps popping below BOTTOM into other
            // locals and crashes; we stop at BOTTOM (the stray ')' is then ignored).
            for (;;) {
                if (sp <= 1) break;
                out[o++] = stack[sp].text;
                --sp;
                if (stack[sp].text == "(") { --sp; break; }
            }
        } else {
            while (sp != 1 && tok[i].prio <= stack[sp].prio) {
                out[o++] = stack[sp].text;
                --sp;
            }
            ++sp;
            stack[sp].text = tok[i].text;
            stack[sp].prio = tok[i].prio;
        }
    }
    for (; sp != 1; --sp) out[o++] = stack[sp].text;

    // Evaluation over out[1..n]: n counts the paren tokens too, so the trailing slots are empty
    // strings, which "push" without writing (sscanf fails) and do not affect A[1].
    // UNSURE: A[] is uninitialised stack in the original; we start from zeros, so an identifier
    // that is not V1..V100 pushes 0 instead of stack garbage.
    float Abuf[kPad + 100 + kPad];
    for (float& f : Abuf) f = 0.0f;
    float* A = Abuf + kPad;     // A[-kPad..] is the padding for underflow (DEVIATION)
    int k = 1;
    for (int i = 1; i <= n; ++i) {
        char c0 = out[i].empty() ? 0 : out[i][0];
        bool binop = (c0 == '&' || c0 == '*' || c0 == '+' || c0 == '-' || c0 == '/');
        if (binop && k - 2 < -kPad + 1) continue;   // DEVIATION: stop runaway underflow
        if (!binop && k >= 100 + kPad - 1) continue;
        switch (c0) {
        case '&': {
            WORD a = (WORD)FtolShort(A[k - 1]);
            WORD b = (WORD)FtolShort(A[k - 2]);
            A[k - 2] = (float)(int)(short)(a & b);
            --k;
            break;
        }
        case '*': A[k - 2] = A[k - 2] * A[k - 1]; --k; break;
        case '+': A[k - 2] = A[k - 2] + A[k - 1]; --k; break;
        case '-': A[k - 2] = A[k - 2] - A[k - 1]; --k; break;
        case '/': A[k - 2] = A[k - 2] / A[k - 1]; --k; break;
        default:
            ScanFloat(out[i], A[k]);
            ++k;
            break;
        }
    }

    if (!lhs.empty() && lhs[0] == 'V') {
        short vn = (short)MsAtoi(lhs.c_str() + 1);
        if (vn > 0 && vn < 100) {
            vars.V[vn] = FtolShort(A[1]);
            vars.Vset[vn] = 1;
            log(Fmt("V%-3d:Value = %-6d", (int)vn, (int)vars.V[vn]));
        }
    }
    return A[1];
}

} // namespace prc
} // namespace windas
