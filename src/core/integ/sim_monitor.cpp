// SimMonitor: see sim_monitor.h. Every behaviour here mirrors tools/fake_monitor.py; the Python line it
// follows is named in the comments. Rebuild-only test bench code (no original functions).
#include "integ/sim_monitor.h"
#include "ecs/ecs_port.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace windas {

namespace {

constexpr DWORD kTokA = 0x1000, kTokB = 0x4000, kTokData = 0x2000;

DWORD Units(DWORD t) { return t & ~kTokData; }   // _units

bool Has(const std::vector<DWORD>& tmpl, DWORD tok)
{
    for (DWORD t : tmpl)
        if (t == tok) return true;
    return false;
}

std::string Hex2(int v, bool upper)
{
    char b[8];
    std::snprintf(b, sizeof b, upper ? "%02X" : "%02x", static_cast<unsigned>(v & 0xFF));
    return b;
}

// ---- minimal JSON reader (enough for the memory file; any valid JSON parses) ----
struct JsonValue {
    enum Kind { Null, Bool, Number, String, Array, Object } kind = Null;
    double num = 0;
    long long inum = 0;
    bool isInt = false;
    std::string str;
    std::vector<JsonValue> arr;
    std::vector<std::pair<std::string, JsonValue>> obj;
};

class JsonReader {
public:
    explicit JsonReader(const std::string& s) : m_s(s) {}
    bool Parse(JsonValue& v)
    {
        if (!Value(v)) return false;
        Ws();
        return m_i == m_s.size();
    }

private:
    void Ws()
    {
        while (m_i < m_s.size() && std::isspace(static_cast<unsigned char>(m_s[m_i]))) ++m_i;
    }
    bool Lit(const char* w)
    {
        std::size_t n = std::string(w).size();
        if (m_s.compare(m_i, n, w) != 0) return false;
        m_i += n;
        return true;
    }
    bool Str(std::string& out)
    {
        if (m_i >= m_s.size() || m_s[m_i] != '"') return false;
        ++m_i;
        while (m_i < m_s.size() && m_s[m_i] != '"') {
            char c = m_s[m_i++];
            if (c == '\\') {
                if (m_i >= m_s.size()) return false;
                char e = m_s[m_i++];
                switch (e) {
                case 'n': out += '\n'; break;
                case 't': out += '\t'; break;
                case 'r': out += '\r'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'u': {
                    if (m_i + 4 > m_s.size()) return false;
                    unsigned cp = static_cast<unsigned>(std::strtoul(m_s.substr(m_i, 4).c_str(), nullptr, 16));
                    m_i += 4;
                    out += static_cast<char>(cp < 0x80 ? cp : '?');   // keys are ASCII in practice
                    break;
                }
                default: out += e; break;
                }
            } else {
                out += c;
            }
        }
        if (m_i >= m_s.size()) return false;
        ++m_i;
        return true;
    }
    bool Value(JsonValue& v)
    {
        Ws();
        if (m_i >= m_s.size()) return false;
        char c = m_s[m_i];
        if (c == '{') {
            ++m_i;
            v.kind = JsonValue::Object;
            Ws();
            if (m_i < m_s.size() && m_s[m_i] == '}') { ++m_i; return true; }
            for (;;) {
                Ws();
                std::string k;
                if (!Str(k)) return false;
                Ws();
                if (m_i >= m_s.size() || m_s[m_i] != ':') return false;
                ++m_i;
                JsonValue x;
                if (!Value(x)) return false;
                v.obj.emplace_back(k, x);
                Ws();
                if (m_i < m_s.size() && m_s[m_i] == ',') { ++m_i; continue; }
                if (m_i < m_s.size() && m_s[m_i] == '}') { ++m_i; return true; }
                return false;
            }
        }
        if (c == '[') {
            ++m_i;
            v.kind = JsonValue::Array;
            Ws();
            if (m_i < m_s.size() && m_s[m_i] == ']') { ++m_i; return true; }
            for (;;) {
                JsonValue x;
                if (!Value(x)) return false;
                v.arr.push_back(x);
                Ws();
                if (m_i < m_s.size() && m_s[m_i] == ',') { ++m_i; continue; }
                if (m_i < m_s.size() && m_s[m_i] == ']') { ++m_i; return true; }
                return false;
            }
        }
        if (c == '"') {
            v.kind = JsonValue::String;
            return Str(v.str);
        }
        if (Lit("true")) { v.kind = JsonValue::Bool; v.inum = 1; v.isInt = true; return true; }
        if (Lit("false")) { v.kind = JsonValue::Bool; v.inum = 0; v.isInt = true; return true; }
        if (Lit("null")) { v.kind = JsonValue::Null; return true; }
        std::size_t start = m_i;
        if (m_s[m_i] == '-') ++m_i;
        bool isInt = true;
        while (m_i < m_s.size()) {
            char d = m_s[m_i];
            if (std::isdigit(static_cast<unsigned char>(d))) { ++m_i; continue; }
            if (d == '.' || d == 'e' || d == 'E' || d == '+' || d == '-') { isInt = false; ++m_i; continue; }
            break;
        }
        if (m_i == start) return false;
        std::string t = m_s.substr(start, m_i - start);
        v.kind = JsonValue::Number;
        v.isInt = isInt;
        v.num = std::strtod(t.c_str(), nullptr);
        v.inum = isInt ? std::strtoll(t.c_str(), nullptr, 10) : static_cast<long long>(v.num);
        return true;
    }

    const std::string& m_s;
    std::size_t m_i = 0;
};

// Python int(v) for what a memory file may hold (int, bool, float truncated, decimal string).
bool PyInt(const JsonValue& v, long long& out)
{
    switch (v.kind) {
    case JsonValue::Number:
    case JsonValue::Bool:
        out = v.inum;
        return true;
    case JsonValue::String: {
        char* end = nullptr;
        out = std::strtoll(v.str.c_str(), &end, 10);
        return end && *end == '\0' && !v.str.empty();
    }
    default:
        return false;
    }
}

std::vector<std::string> Split(const std::string& line)
{
    std::vector<std::string> out;
    std::istringstream is(line);
    std::string w;
    while (is >> w) out.push_back(w);
    return out;
}

long long ParseNum(const std::string& s, bool* ok)
{
    char* end = nullptr;
    long long v = std::strtoll(s.c_str(), &end, 0);   // int(x, 0)
    *ok = end && *end == '\0' && !s.empty();
    return v;
}

int ParseHexByte(const std::string& s, bool* ok)
{
    char* end = nullptr;
    long v = std::strtol(s.c_str(), &end, 16);   // int(x, 16)
    *ok = end && *end == '\0' && !s.empty() && v >= 0 && v <= 0xFF;
    return static_cast<int>(v);
}

} // namespace

SimMonitor::~SimMonitor()
{
    if (m_logFile) std::fclose(static_cast<std::FILE*>(m_logFile));
}

// ---------------------------------------------------------------------------------- command table
bool SimMonitor::LoadCommandFile(const std::string& path, int etype)
{
    Bytes data;
    if (!ReadWholeFile(path, data)) return false;
    m_cmdFile = path;

    // The finished ECS loader. CEcsPort's destructor closes the ECS log if logging is on; keep the
    // caller's log alive by switching the flag off around the temporary (EcsSetLogging only sets it).
    int wasLogging = EcsIsLogging();
    EcsSetLogging(0);
    {
        CEcsPort port;
        EcsFileReader f(data);
        port.LoadCommands(f);
        int n = port.GetCommandCount();
        if (n > kEcsCmdTableSize) n = kEcsCmdTableSize;

        // detect_type: ECS2 if any command has a 0x8000 token in its 32 template dwords.
        int type = etype;
        if (type == 0) {
            type = 1;
            for (int i = 0; i < n && type == 1; ++i) {
                EcsCommand c = port.GetCommand(i);
                for (int k = EcsCommand::kSendOffset; k < EcsCommand::kModeIndex; ++k)
                    if (c.dw[k] == ECS_TOK_END2) { type = 2; break; }
            }
        }
        m_type = type;

        m_cmds.clear();
        const DWORD end = (m_type == 1) ? ECS_TOK_END1 : ECS_TOK_END2;
        auto until = [end](const DWORD* t, std::vector<DWORD>& out) {   // _until (16 dwords)
            out.clear();
            for (int k = 0; k < 16; ++k) {
                if (t[k] == end) return true;
                out.push_back(t[k]);
            }
            out.clear();
            return false;
        };
        for (int i = 0; i < n; ++i) {
            EcsCommand e = port.GetCommand(i);
            SimCommand c;
            c.id = i;
            c.name = e.Name();
            c.mode = e.Mode();
            bool s = until(e.SendTemplate(), c.send);
            bool r = until(e.ReplyTemplate(), c.reply);
            c.complete = s && r;
            std::size_t hdr = (m_type == 2) ? 2 : 1;
            std::string space;
            for (std::size_t k = hdr; k < c.send.size(); ++k) {
                if (c.send[k] >= 0x100) break;
                if (!space.empty()) space += ' ';
                space += Hex2(static_cast<int>(c.send[k]), true);
            }
            c.space = space;
            m_cmds.push_back(c);
        }
    }
    EcsSetLogging(wasLogging);
    return true;
}

std::string SimMonitor::SpaceOf(int cmdId) const
{
    if (cmdId < 0 || cmdId >= static_cast<int>(m_cmds.size())) return std::string();
    return m_cmds[cmdId].space;
}

// ---------------------------------------------------------------------------------- transport
bool SimMonitor::Configure(DWORD baud, BYTE, BYTE, BYTE, DWORD timeoutMs)
{
    // UNSURE (as the Python fake): CR1 cmd 1 "Mode Cg(FACT)" may switch the real monitor's baud rate;
    // the simulated one always answers at whatever WinDAS configures.
    m_baud = baud;
    m_timeoutMs = timeoutMs;
    ++m_configures;
    return true;
}

bool SimMonitor::WriteByte(BYTE b)
{
    Bytes out = Feed(Bytes{b});
    m_txQueue.insert(m_txQueue.end(), out.begin(), out.end());
    return true;
}

bool SimMonitor::ReadByte(BYTE& b)
{
    if (m_txQueue.empty()) return false;
    b = m_txQueue.front();
    m_txQueue.pop_front();
    return true;
}

bool SimMonitor::Purge()
{
    m_txQueue.clear();
    return true;
}

// ---------------------------------------------------------------------------------- logging
std::string SimMonitor::HexLog(const Bytes& b)   // hexlog
{
    std::string s;
    for (BYTE x : b) {
        s += Hex2(x, false);
        s += ',';
    }
    return s;
}

void SimMonitor::Write(const std::string& text)   // _write
{
    m_log += text;
    if (m_logFile) {
        std::fwrite(text.data(), 1, text.size(), static_cast<std::FILE*>(m_logFile));
        std::fflush(static_cast<std::FILE*>(m_logFile));
    }
}

bool SimMonitor::SetLogFile(const std::string& path)
{
    if (m_logFile) std::fclose(static_cast<std::FILE*>(m_logFile));
    m_logFile = std::fopen(path.c_str(), "wb");
    return m_logFile != nullptr;
}

// ---------------------------------------------------------------------------------- matching
bool SimMonitor::Match(const Bytes& pkt, SimMatch& out) const   // match
{
    Bytes body;
    if (m_type == 2) {
        if (pkt.size() < 2) return false;
        unsigned s = 0;
        for (std::size_t i = 0; i + 1 < pkt.size(); ++i) s += pkt[i];
        if ((s & 0xFF) != pkt.back()) return false;
    } else {
        if (pkt.empty() || pkt.back() != 0xFF) return false;
    }
    body.assign(pkt.begin(), pkt.end() - 1);
    for (std::size_t i = 1; i < m_cmds.size(); ++i) {
        const SimCommand& c = m_cmds[i];
        if (!c.complete) continue;
        if (MatchOne(c, body, out)) return true;
    }
    return false;
}

bool SimMonitor::MatchOne(const SimCommand& c, const Bytes& body, SimMatch& out) const   // _match_one
{
    std::size_t j = 0;
    int a = 0, b = 0;
    Bytes data;
    for (DWORD t : c.send) {
        if (t < 0x100) {
            if (j >= body.size() || body[j] != t) return false;
            ++j;
        } else if (t == kTokA || t == kTokB) {
            if (j >= body.size()) return false;
            if (t == kTokA) a = body[j]; else b = body[j];
            ++j;
        } else if (t & kTokData) {
            std::size_t n = Units(t);
            if (m_type == 2) {
                if (j + n > body.size()) return false;
                data.insert(data.end(), body.begin() + j, body.begin() + j + n);
                j += n;
            } else {
                for (std::size_t i = 0; i < n; i += 2) {
                    if (i + 1 == n) {
                        if (j >= body.size()) return false;
                        data.push_back(body[j]);
                        j += 1;
                    } else {
                        if (j + 1 >= body.size() || body[j] > 0xF || body[j + 1] > 0xF) return false;
                        data.push_back(static_cast<BYTE>((body[j] << 4) | body[j + 1]));
                        j += 2;
                    }
                }
            }
        } else {
            return false;
        }
    }
    if (j != body.size()) return false;
    out.cmd = &c;
    out.a = a;
    out.b = b;
    out.data = data;
    return true;
}

// ---------------------------------------------------------------------------------- replies
Bytes SimMonitor::BuildReply(const SimCommand& c, int a, int b, const Bytes& data)   // build_reply
{
    int addr = Has(c.send, kTokA) ? a : 0;
    int block = Has(c.send, kTokB) ? b : 0;
    if (!data.empty()) {
        // Not recorded in the script: replaying the received packet repeats this write.
        for (std::size_t i = 0; i < data.size(); ++i)
            m_cells[CellKey(c.space, block, addr + static_cast<int>(i))] = data[i] & 0xFF;
        if (!m_autosavePath.empty()) SaveMemory(m_autosavePath);
    }
    Bytes out;
    int k = 0;
    for (DWORD t : c.reply) {
        if (t < 0x100) {
            out.push_back(static_cast<BYTE>(t));
        } else if (t & kTokData) {
            int n = static_cast<int>(Units(t));
            int nbytes = (m_type == 1) ? (n + 1) / 2 : n;
            Bytes vals = Peek(c.space, addr + k, nbytes, block);
            k += nbytes;
            if (m_type == 2) {
                out.insert(out.end(), vals.begin(), vals.end());
            } else {
                int vi = 0;
                for (int i = 0; i < n; i += 2) {
                    if (i + 1 == n) {
                        out.push_back(vals[vi]);
                    } else {
                        out.push_back(static_cast<BYTE>(vals[vi] >> 4));
                        out.push_back(static_cast<BYTE>(vals[vi] & 0xF));
                    }
                    ++vi;
                }
            }
        }
        // A/B tokens in a reply template consume nothing (EcsCheckReply1/2)
    }
    if (m_type == 1) {
        out.push_back(0xFF);
    } else {
        unsigned s = 0;
        for (BYTE x : out) s += x;
        out.push_back(static_cast<BYTE>(s));
    }
    if (m_badSum > 0) {   // run_fake.py extension (BadChecksumNext)
        --m_badSum;
        out.back() = static_cast<BYTE>(out.back() ^ 0x01);
    }
    return out;
}

Bytes SimMonitor::NakPacket(int code)   // nak_packet
{
    Bytes p{0x60, 0x04, static_cast<BYTE>(code & 0xFF)};
    p.push_back(static_cast<BYTE>(p[0] + p[1] + p[2]));
    return p;
}

Bytes SimMonitor::HandlePacket(const Bytes& pkt)   // handle_packet
{
    Write(HexLog(pkt) + "=> ");
    SimMatch m;
    bool matched = Match(pkt, m);
    Bytes reply;
    if (m_drop) {
        --m_drop;
    } else if (!matched) {
        if (m_type == 2 && m_unknownNakSet) reply = NakPacket(m_unknownNak);
    } else {
        if (m_type == 2 && !m_nakQueue.empty()) {
            reply = NakPacket(m_nakQueue.front());
            m_nakQueue.pop_front();
        } else if (m_type == 2 && m_nak.count(m.cmd->id)) {
            reply = NakPacket(m_nak[m.cmd->id]);
        } else {
            reply = BuildReply(*m.cmd, m.a, m.b, m.data);
        }
    }
    SimHistoryEntry h;
    h.cmdId = matched ? m.cmd->id : -1;
    h.a = matched ? m.a : 0;
    h.b = matched ? m.b : 0;
    if (matched) h.data = m.data;
    h.reply = reply;
    m_history.push_back(h);
    // WinDAS logs CR LF after the last byte it reads; with no reply it logs nothing more.
    if (!reply.empty()) Write(HexLog(reply) + "\r\n");
    return reply;
}

Bytes SimMonitor::Feed(const Bytes& data)   // feed
{
    if (m_recording) m_pendingRx.insert(m_pendingRx.end(), data.begin(), data.end());
    m_rx.insert(m_rx.end(), data.begin(), data.end());
    Bytes out;
    for (;;) {
        std::size_t n = 0;
        if (m_type == 1) {
            std::size_t i = 0;
            while (i < m_rx.size() && m_rx[i] != 0xFF) ++i;
            if (i == m_rx.size()) break;
            n = i + 1;
        } else {
            if (m_rx.size() < 2) break;
            n = m_rx[1];
            if (n < 3) {   // impossible length: resynchronise by dropping one byte
                Write(HexLog(Bytes{m_rx[0]}) + "=> ");
                m_rx.erase(m_rx.begin());
                continue;
            }
            if (m_rx.size() < n) break;
        }
        Bytes pkt(m_rx.begin(), m_rx.begin() + n);
        m_rx.erase(m_rx.begin(), m_rx.begin() + n);
        Bytes r = HandlePacket(pkt);
        out.insert(out.end(), r.begin(), r.end());
    }
    return out;
}

// ---------------------------------------------------------------------------------- memory
std::string SimMonitor::CellKey(const std::string& space, int block, int addr)
{
    return space + ":" + std::to_string(block) + ":" + std::to_string(addr);
}

void SimMonitor::Poke(const std::string& space, int addr, const Bytes& data, int block)   // poke
{
    if (m_recording && !data.empty()) {
        std::string line = "poke " + SpaceToScript(space) + " " + std::to_string(block) + " " +
                           std::to_string(addr);
        for (BYTE x : data) line += " " + Hex2(x, true);
        Record(line);
    }
    for (std::size_t i = 0; i < data.size(); ++i)
        m_cells[CellKey(space, block, addr + static_cast<int>(i))] = data[i] & 0xFF;
}

Bytes SimMonitor::Peek(const std::string& space, int addr, int n, int block)   // peek
{
    Bytes out;
    for (int i = 0; i < n; ++i) {
        std::string key = CellKey(space, block, addr + i);
        auto s = m_scripted.find(key);
        if (s != m_scripted.end() && !s->second.empty()) {
            m_cells[key] = s->second.front() & 0xFF;
            s->second.pop_front();
        }
        auto it = m_cells.find(key);
        out.push_back(static_cast<BYTE>(it != m_cells.end() ? it->second : m_default));
    }
    return out;
}

void SimMonitor::SetDefaultByte(int v)
{
    Record("default " + std::to_string(v));
    m_default = v;
}

std::string SimMonitor::MemoryJson() const
{
    // json.dump({"default": d, "cells": dict(sorted(cells))}, f, indent=1)
    std::string s = "{\n \"default\": " + std::to_string(m_default) + ",\n \"cells\": {";
    if (m_cells.empty()) {
        s += "}";
    } else {
        bool first = true;
        for (const auto& kv : m_cells) {
            s += first ? "\n" : ",\n";
            first = false;
            s += "  \"" + kv.first + "\": " + std::to_string(kv.second);
        }
        s += "\n }";
    }
    s += "\n}";
    return s;
}

bool SimMonitor::ParseMemoryJson(const std::string& text)   // load_memory
{
    JsonValue root;
    JsonReader r(text);
    if (!r.Parse(root) || root.kind != JsonValue::Object) return false;
    long long def = 0;
    std::map<std::string, int> cells;
    for (const auto& kv : root.obj) {
        if (kv.first == "default") {
            if (!PyInt(kv.second, def)) return false;
        } else if (kv.first == "cells") {
            if (kv.second.kind != JsonValue::Object) return false;
            for (const auto& c : kv.second.obj) {
                long long v = 0;
                if (!PyInt(c.second, v)) return false;
                cells[c.first] = static_cast<int>(v & 0xFF);
            }
        }
    }
    m_default = static_cast<int>(def);
    m_cells = cells;
    if (m_recording) {
        Record("default " + std::to_string(m_default));
        Record("clear_cells");
        for (const auto& kv : m_cells) {
            std::string key = kv.first;
            for (char& ch : key)
                if (ch == ' ') ch = '.';
            Record("cell " + key + " " + std::to_string(kv.second));
        }
    }
    return true;
}

bool SimMonitor::LoadMemory(const std::string& path)
{
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    return ParseMemoryJson(ss.str());
}

bool SimMonitor::SaveMemory(const std::string& path) const
{
    std::ofstream f(path);   // text mode on purpose: Python's open(path, "w") translates newlines too
    if (!f) return false;
    f << MemoryJson();
    return static_cast<bool>(f);
}

// ---------------------------------------------------------------------------------- faults
void SimMonitor::NakNext(int code, int count)
{
    Record("nak " + std::to_string(code) + " " + std::to_string(count));
    for (int i = 0; i < count; ++i) m_nakQueue.push_back(code);
}

void SimMonitor::SetNak(int cmdId, int code)
{
    Record("nakcmd " + std::to_string(cmdId) + " " + std::to_string(code));
    m_nak[cmdId] = code;
}

void SimMonitor::ClearNak(int cmdId)
{
    Record("nakcmd_clear " + std::to_string(cmdId));
    m_nak.erase(cmdId);
}

void SimMonitor::DropNext(int count)
{
    Record("drop " + std::to_string(count));
    m_drop += count;
}

void SimMonitor::SetUnknownNak(int code)
{
    Record("unknown_nak " + std::to_string(code));
    m_unknownNakSet = true;
    m_unknownNak = code;
}

void SimMonitor::ClearUnknownNak()
{
    Record("unknown_nak none");
    m_unknownNakSet = false;
}

void SimMonitor::BadChecksumNext(int count)
{
    Record("badsum " + std::to_string(count));
    m_badSum += count;
}

void SimMonitor::ScriptValues(const std::string& space, int block, int addr, const Bytes& values)
{
    std::string line = "values " + SpaceToScript(space) + " " + std::to_string(block) + " " + std::to_string(addr);
    for (BYTE v : values) line += " " + Hex2(v, true);
    Record(line);
    auto& q = m_scripted[CellKey(space, block, addr)];
    for (BYTE v : values) q.push_back(v);
}

// ---------------------------------------------------------------------------------- session script
std::string SimMonitor::SpaceToScript(const std::string& space)
{
    if (space.empty()) return "-";
    std::string s = space;
    for (char& c : s)
        if (c == ' ') c = '.';
    return s;
}

std::string SimMonitor::SpaceFromScript(const std::string& token)
{
    if (token == "-") return std::string();
    std::string s = token;
    for (char& c : s)
        if (c == '.') c = ' ';
    return s;
}

void SimMonitor::FlushPendingRx()
{
    if (m_pendingRx.empty()) return;
    std::string line = "rx";
    for (BYTE x : m_pendingRx) line += " " + Hex2(x, true);
    m_pendingRx.clear();
    m_script += line + "\n";
}

void SimMonitor::Record(const std::string& line)
{
    if (!m_recording) return;
    FlushPendingRx();
    m_script += line + "\n";
}

const std::string& SimMonitor::Script()
{
    FlushPendingRx();
    return m_script;
}

bool SimMonitor::RunScript(const std::string& text, std::string* error)
{
    std::istringstream is(text);
    std::string line;
    int lineNo = 0;
    auto fail = [&](const std::string& why) {
        if (error) *error = "line " + std::to_string(lineNo) + ": " + why + ": " + line;
        return false;
    };
    while (std::getline(is, line)) {
        ++lineNo;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::vector<std::string> w = Split(line);
        if (w.empty() || w[0][0] == '#') continue;
        const std::string& op = w[0];
        bool ok = true;
        auto num = [&](std::size_t i, long long def) -> long long {
            if (i >= w.size()) return def;
            bool k = false;
            long long v = ParseNum(w[i], &k);
            if (!k) ok = false;
            return v;
        };
        auto bytesFrom = [&](std::size_t i) {
            Bytes b;
            for (; i < w.size(); ++i) {
                bool k = false;
                b.push_back(static_cast<BYTE>(ParseHexByte(w[i], &k)));
                if (!k) ok = false;
            }
            return b;
        };
        if (op == "rx") {
            Bytes b = bytesFrom(1);
            if (!ok) return fail("bad byte");
            Bytes out = Feed(b);
            m_txQueue.insert(m_txQueue.end(), out.begin(), out.end());
        } else if (op == "poke" || op == "values") {
            if (w.size() < 4) return fail("too few fields");
            std::string space = SpaceFromScript(w[1]);
            int block = static_cast<int>(num(2, 0));
            int addr = static_cast<int>(num(3, 0));
            Bytes b = bytesFrom(4);
            if (!ok) return fail("bad number");
            if (op == "poke") Poke(space, addr, b, block); else ScriptValues(space, block, addr, b);
        } else if (op == "cell") {
            if (w.size() != 3) return fail("cell KEY VALUE");
            long long v = num(2, 0);
            if (!ok) return fail("bad number");
            std::string key = SpaceFromScript(w[1]);
            Record(line);
            m_cells[key] = static_cast<int>(v & 0xFF);
        } else if (op == "clear_cells") {
            Record("clear_cells");
            m_cells.clear();
        } else if (op == "default") {
            long long v = num(1, 0);
            if (!ok) return fail("bad number");
            SetDefaultByte(static_cast<int>(v));
        } else if (op == "nak") {
            long long code = num(1, 0), count = num(2, 1);
            if (!ok || w.size() < 2) return fail("nak CODE [COUNT]");
            NakNext(static_cast<int>(code), static_cast<int>(count));
        } else if (op == "nakcmd") {
            long long id = num(1, 0), code = num(2, 0);
            if (!ok || w.size() != 3) return fail("nakcmd ID CODE");
            SetNak(static_cast<int>(id), static_cast<int>(code));
        } else if (op == "nakcmd_clear") {
            long long id = num(1, 0);
            if (!ok || w.size() != 2) return fail("nakcmd_clear ID");
            ClearNak(static_cast<int>(id));
        } else if (op == "drop") {
            long long c = num(1, 1);
            if (!ok) return fail("bad number");
            DropNext(static_cast<int>(c));
        } else if (op == "badsum") {
            long long c = num(1, 1);
            if (!ok) return fail("bad number");
            BadChecksumNext(static_cast<int>(c));
        } else if (op == "unknown_nak") {
            if (w.size() != 2) return fail("unknown_nak CODE|none");
            if (w[1] == "none") {
                ClearUnknownNak();
            } else {
                long long c = num(1, 0);
                if (!ok) return fail("bad number");
                SetUnknownNak(static_cast<int>(c));
            }
        } else {
            return fail("unknown command");
        }
    }
    return true;
}

} // namespace windas
