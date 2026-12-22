// Golden traces: see golden_trace.h. Rebuild-only test bench code (no original functions).
#include "integ/golden_trace.h"
#include "integ/sim_session.h"
#include <cstdio>
#include <cstdlib>
#include <sstream>

namespace windas {

const char* const kGoldenLogMarker = "# --- log ---";

namespace {

std::string Trim(const std::string& s)
{
    std::size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) --b;
    return s.substr(a, b - a);
}

// Splits on blanks; "double quoted" words may contain blanks.
std::vector<std::string> Words(const std::string& s)
{
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < s.size()) {
        while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) ++i;
        if (i >= s.size()) break;
        std::string w;
        if (s[i] == '"') {
            ++i;
            while (i < s.size() && s[i] != '"') w += s[i++];
            if (i < s.size()) ++i;
        } else {
            while (i < s.size() && s[i] != ' ' && s[i] != '\t') w += s[i++];
        }
        out.push_back(w);
    }
    return out;
}

bool Num(const std::string& s, long long& v)
{
    char* end = nullptr;
    v = std::strtoll(s.c_str(), &end, 0);
    return !s.empty() && end && *end == '\0';
}

std::string HexStr(long long v)
{
    char b[24];
    std::snprintf(b, sizeof b, "0x%llX", static_cast<unsigned long long>(v));
    return b;
}

std::string BytesStr(const Bytes& b)
{
    return SimMonitor::HexLog(b);
}

} // namespace

// ---------------------------------------------------------------------------------- file format
bool ParseGolden(const std::string& text, GoldenFile& out, std::string* error)
{
    std::size_t pos = 0;
    out.header.clear();
    out.hasLog = false;
    out.log.clear();
    out.steps.clear();
    while (pos < text.size()) {
        std::size_t nl = text.find('\n', pos);
        std::size_t next = (nl == std::string::npos) ? text.size() : nl + 1;
        std::string line = text.substr(pos, (nl == std::string::npos ? text.size() : nl) - pos);
        out.header += text.substr(pos, next - pos);
        pos = next;
        std::string t = Trim(line);
        if (t == kGoldenLogMarker) {
            out.hasLog = true;
            out.log = text.substr(pos);
            return true;
        }
        if (t.empty()) continue;
        if (t[0] != '#') {
            if (error) *error = "header line without '#' before the log marker: " + t;
            return false;
        }
        std::string body = Trim(t.substr(1));
        auto field = [&](const char* key, std::string& dst) {
            std::string k = key;
            if (body.compare(0, k.size(), k) == 0) {
                dst = Trim(body.substr(k.size()));
                return true;
            }
            return false;
        };
        std::string v;
        if (field("model:", v)) out.model = v;
        else if (field("mode:", v)) out.mode = v;
        else if (field("step:", v)) out.steps.push_back(v);
    }
    if (out.model.empty()) {
        if (error) *error = "no '# model:' line";
        return false;
    }
    return true;
}

std::string FormatGolden(const GoldenFile& g, const std::string& log)
{
    std::string h = g.header;
    if (!g.hasLog) {
        if (!h.empty() && h.back() != '\n') h += '\n';
        h += std::string(kGoldenLogMarker) + "\n";
    }
    return h + log;
}

// ---------------------------------------------------------------------------------- log parsing
bool ParseWinLog(const std::string& log, const SimMonitor& matcher, std::vector<LogExchange>& out,
                 std::string* error)
{
    out.clear();
    Bytes acc;
    bool afterSend = false;   // a packet was sent and its reply has not ended with CR LF yet
    auto fail = [&](const std::string& why, std::size_t at) {
        if (error) *error = why + " at offset " + std::to_string(at);
        return false;
    };
    std::size_t i = 0;
    while (i < log.size()) {
        if (log.compare(i, 3, "=> ") == 0) {
            i += 3;
            LogExchange ex;
            if (afterSend) {
                // previous read timed out: acc = reply bytes + stale byte + this packet
                std::size_t k = 1;
                SimMatch m;
                for (; k < acc.size(); ++k)
                    if (matcher.Match(Bytes(acc.begin() + k, acc.end()), m)) break;
                if (k >= acc.size()) return fail("cannot find the packet after a timed-out reply", i);
                LogExchange& prev = out.back();
                prev.logged.assign(acc.begin(), acc.begin() + k);
                prev.reply.assign(acc.begin(), acc.begin() + k - 1);
                prev.complete = false;
                ex.send.assign(acc.begin() + k, acc.end());
            } else {
                ex.send = acc;
            }
            out.push_back(ex);
            acc.clear();
            afterSend = true;
        } else if (log.compare(i, 2, "\r\n") == 0) {
            i += 2;
            if (!afterSend) return fail("CR LF without a sent packet", i);
            out.back().reply = acc;
            out.back().logged = acc;
            out.back().complete = true;
            acc.clear();
            afterSend = false;
        } else {
            if (i + 3 > log.size() || log[i + 2] != ',') return fail("expected 'xx,'", i);
            char* end = nullptr;
            std::string h = log.substr(i, 2);
            long v = std::strtol(h.c_str(), &end, 16);
            if (!end || *end != '\0') return fail("bad hex byte", i);
            acc.push_back(static_cast<BYTE>(v));
            i += 3;
        }
    }
    if (afterSend && !out.empty()) {   // capture ends with a timed-out read
        out.back().logged = acc;
        if (!acc.empty()) out.back().reply.assign(acc.begin(), acc.end() - 1);
        out.back().complete = false;
    } else if (!acc.empty()) {
        return fail("bytes after the last reply", log.size());
    }
    return true;
}

// ---------------------------------------------------------------------------------- replay
void ReplayTransport::StartReading()
{
    m_reading = true;
    m_pos = 0;
    if (m_index >= m_ex.size()) {
        m_mismatch.push_back("extra packet " + BytesStr(m_written) + " (log has only " +
                             std::to_string(m_ex.size()) + " exchanges)");
    } else if (m_written != m_ex[m_index].send) {
        m_mismatch.push_back("exchange " + std::to_string(m_index) + ": sent " + BytesStr(m_written) +
                             " but the log has " + BytesStr(m_ex[m_index].send));
    }
}

bool ReplayTransport::WriteByte(BYTE b)
{
    m_written.push_back(b);
    return true;
}

bool ReplayTransport::ReadByte(BYTE& b)
{
    if (!m_reading) StartReading();
    if (m_index >= m_ex.size()) return false;
    const LogExchange& ex = m_ex[m_index];
    if (m_pos >= ex.reply.size()) return false;   // timeout
    b = ex.reply[m_pos++];
    return true;
}

bool ReplayTransport::Purge()
{
    if (m_reading) {
        ++m_index;
        m_reading = false;
    }
    m_written.clear();
    return true;
}

// ---------------------------------------------------------------------------------- runner
GoldenResult RunGolden(const GoldenFile& g, const std::string& root)
{
    GoldenResult res;
    const bool replay = (g.mode == "replay");
    if (!replay && g.mode != "sim") {
        res.errors.push_back("unknown mode '" + g.mode + "'");
        return res;
    }
    if (replay && !g.hasLog) {
        res.errors.push_back("replay mode needs a log (a real capture) after the marker line");
        return res;
    }

    ReplayTransport replayPort;
    SimSession s;
    if (!s.Open(root, g.model, replay ? &replayPort : nullptr)) {
        res.errors.push_back(s.Error());
        return res;
    }
    res.busPath = s.Model().busPath;
    res.ecsType = static_cast<int>(s.Model().ecsType);
    SimMonitor& sim = s.Monitor();
    if (replay) {
        std::vector<LogExchange> ex;
        std::string err;
        if (!ParseWinLog(g.log, sim, ex, &err)) {
            res.errors.push_back("log: " + err);
            return res;
        }
        replayPort.SetExchanges(ex);
    }

    for (std::size_t n = 0; n < g.steps.size(); ++n) {
        const std::string& line = g.steps[n];
        std::vector<std::string> w = Words(line);
        if (w.empty()) continue;
        const std::string where = "step " + std::to_string(n + 1) + " '" + line + "': ";
        const std::string& op = w[0];
        auto opt = [&](const char* key, long long def, bool* present = nullptr) {
            std::string k = std::string(key) + "=";
            for (std::size_t i = 1; i < w.size(); ++i) {
                if (w[i].compare(0, k.size(), k) == 0) {
                    long long v = 0;
                    if (!Num(w[i].substr(k.size()), v)) res.errors.push_back(where + "bad number");
                    if (present) *present = true;
                    return v;
                }
            }
            return def;
        };
        if (op == "write" || op == "read") {
            WORD h = 0;
            if (w.size() < 2 || !s.FindReg(w[1], h)) {
                res.errors.push_back(where + "unknown register");
                continue;
            }
            int flags = static_cast<int>(opt("flags", 1));
            long long wantRc = opt("rc", ECS_OK);
            int rc = 0;
            if (op == "write") {
                long long v = 0;
                if (w.size() < 3 || !Num(w[2], v)) {
                    res.errors.push_back(where + "write REG VALUE");
                    continue;
                }
                rc = s.Bus().WriteReg(h, static_cast<int>(v), flags);
            } else {
                int v = 0;
                rc = s.Bus().ReadReg(h, v, flags);
                bool has = false;
                long long want = opt("expect", 0, &has);
                if (has && v != want)
                    res.errors.push_back(where + "read " + HexStr(v) + ", expected " + HexStr(want));
            }
            if (rc != wantRc)
                res.errors.push_back(where + "returned " + HexStr(rc) + ", expected " + HexStr(wantRc));
        } else if (op == "clearcache") {
            s.Bus().ClearCache();
        } else if (op == "boxes") {
            long long want = 0;
            if (w.size() != 2 || !Num(w[1], want)) {
                res.errors.push_back(where + "boxes N");
            } else if (static_cast<long long>(s.Boxes().size()) != want) {
                std::string got;
                for (const auto& b : s.Boxes()) got += " [" + b + "]";
                res.errors.push_back(where + std::to_string(s.Boxes().size()) + " boxes:" + got);
            }
        } else if (op == "mem") {
            if (replay) continue;   // the real monitor's memory is not known
            long long block = 0, addr = 0;
            if (w.size() < 5 || !Num(w[2], block) || !Num(w[3], addr)) {
                res.errors.push_back(where + "mem SPACE BLOCK ADDR HH..");
                continue;
            }
            std::string space = SimMonitor::SpaceFromScript(w[1]);
            for (std::size_t i = 4; i < w.size(); ++i) {
                std::string key = SimMonitor::CellKey(space, static_cast<int>(block),
                                                      static_cast<int>(addr) + static_cast<int>(i - 4));
                auto it = sim.Cells().find(key);
                long want = std::strtol(w[i].c_str(), nullptr, 16);
                if (it == sim.Cells().end() || it->second != want)
                    res.errors.push_back(where + "cell " + key + " = " +
                                         (it == sim.Cells().end() ? std::string("(unset)") : HexStr(it->second)) +
                                         ", expected " + HexStr(want));
            }
        } else {
            // Monitor-side commands (the session script grammar): faults, pokes, default byte.
            if (replay) continue;   // the capture already holds the monitor's answers
            std::string err;
            if (!sim.RunScript(line, &err)) res.errors.push_back(where + err);
        }
    }

    res.winLog = s.WinLog();
    if (!replay) {
        res.simLog = sim.Log();
        res.script = sim.Script();
        res.memoryJson = sim.MemoryJson();
        for (const auto& h : sim.History())
            if (h.reply.empty()) res.timeouts = true;
    } else {
        for (const auto& m : replayPort.Mismatches()) res.errors.push_back("replay: " + m);
        if (replayPort.Consumed() != replayPort.Total())
            res.errors.push_back("replay: " + std::to_string(replayPort.Consumed()) + " of " +
                                 std::to_string(replayPort.Total()) + " logged exchanges used");
    }
    res.ok = res.errors.empty();
    return res;
}

} // namespace windas
