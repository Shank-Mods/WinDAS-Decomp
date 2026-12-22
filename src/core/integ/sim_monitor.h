// SimMonitor: a simulated Sony-chassis CRT monitor behind ITransport (test bench, not an original class).
//
// It is the C++ twin of tools/fake_monitor.py (FakeMonitor) and must answer every packet exactly as the
// Python fake does, and write the same ecs.log / ecs2.log text, byte for byte. tests/integ checks this by
// running the same session script through both (see docs/rebuild_integ.md).
//
//   * The command table comes from the chassis command file (.ec2 = ECS2, .bus = ECS) through the
//     finished ECS loader (CEcsPort::LoadCommands). The ECS type is detected as ecs_cmds.detect_type does
//     (any 0x8000 end token -> ECS2), unless forced.
//   * A received packet is matched against every command's send template (literals, A/B captured, data
//     taken; ECS2 checksum, ECS1 nibble pairs). The reply is built from the reply template with data from
//     the register memory.
//   * Memory model (UNSURE, same as the Python fake: the real monitor's mapping is unknown): cell key
//     "<space>:<block>:<addr>", space = the send template's literal bytes after the header up to the first
//     token, as uppercase hex separated by spaces. Writes store data at A, A+1, ... of block B.
//
// Rebuild-only. No `// Original:` tags here: nothing in this file is an original function.
#pragma once
#include "common/interfaces.h"
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace windas {

// One command of the table, decoded the way fake_monitor.Command does.
struct SimCommand {
    int id = 0;
    std::string name;
    DWORD mode = 0;
    std::vector<DWORD> send;    // send template up to (not including) the end token
    std::vector<DWORD> reply;   // reply template up to the end token
    bool complete = false;      // both templates have an end token within their 16 dwords
    std::string space;          // e.g. "01 01"
};

struct SimHistoryEntry {
    int cmdId = -1;             // -1 = no template matched
    int a = 0, b = 0;
    Bytes data;                 // data bytes taken from the packet
    Bytes reply;                // empty = no reply (timeout)
};

// Result of matching one packet (FakeMonitor.match).
struct SimMatch {
    const SimCommand* cmd = nullptr;
    int a = 0, b = 0;
    Bytes data;
};

class SimMonitor : public ITransport {
public:
    SimMonitor() = default;
    ~SimMonitor() override;

    // Load the FOR section of a .ec2/.bus file with CEcsPort::LoadCommands. etype 0 = detect from the
    // templates (like ecs_cmds.detect_type), 1 = ECS, 2 = ECS2. Returns false if the file can't be read.
    bool LoadCommandFile(const std::string& path, int etype = 0);
    int Type() const { return m_type; }
    const std::vector<SimCommand>& Commands() const { return m_cmds; }
    const std::string& CommandFile() const { return m_cmdFile; }
    // Space of command id (empty string if out of range).
    std::string SpaceOf(int cmdId) const;

    // ---- ITransport (what CSerialPort sees) ----
    // Bytes written are fed to the packet framer; replies of completed packets are queued for ReadByte.
    bool Configure(DWORD baud, BYTE byteSize, BYTE parity, BYTE stopBits, DWORD timeoutMs) override;
    bool WriteByte(BYTE b) override;
    bool ReadByte(BYTE& b) override;   // false (timeout) when no reply byte is queued
    bool Purge() override;             // drops queued reply bytes (PurgeComm RXABORT on WinDAS's side)

    // ---- FakeMonitor API ----
    Bytes HandlePacket(const Bytes& pkt);   // handle_packet
    Bytes Feed(const Bytes& data);          // feed (stream framing, ECS2 resync on impossible length)
    bool Match(const Bytes& pkt, SimMatch& out) const;   // match
    Bytes BuildReply(const SimCommand& c, int a, int b, const Bytes& data);   // build_reply
    static Bytes NakPacket(int code);       // nak_packet: 60 04 code sum (UNSURE length, as Python)

    // ---- memory ----
    void Poke(const std::string& space, int addr, const Bytes& data, int block = 0);
    Bytes Peek(const std::string& space, int addr, int n, int block = 0);
    static std::string CellKey(const std::string& space, int block, int addr);
    std::map<std::string, int>& Cells() { return m_cells; }
    const std::map<std::string, int>& Cells() const { return m_cells; }
    int DefaultByte() const { return m_default; }
    void SetDefaultByte(int v);
    // JSON as FakeMonitor.save_memory writes it: json.dump({"default", "cells" sorted}, indent=1).
    std::string MemoryJson() const;
    bool ParseMemoryJson(const std::string& text);   // load_memory; false on a parse error
    bool LoadMemory(const std::string& path);
    // Written in text mode, like Python's open(path, "w") (CRLF on Windows), so the file bytes match.
    bool SaveMemory(const std::string& path) const;
    void SetAutosave(const std::string& path) { m_autosavePath = path; }   // save after every write

    // ---- fault injection ----
    void NakNext(int code, int count = 1);       // nak_next (ECS2 only, matched packets)
    void SetNak(int cmdId, int code);            // nak[cmd] = code
    void ClearNak(int cmdId);                    // del nak[cmd]
    void DropNext(int count = 1);                // drop_next: leave the next packets unanswered
    void SetUnknownNak(int code);                // unknown_nak = code (ECS2)
    void ClearUnknownNak();                      // unknown_nak = None
    // Not in fake_monitor.py; tests/integ/run_fake.py adds the same to its subclass:
    // the next built (non-NAK) replies get their last byte XOR 0x01 (ECS2: checksum off by one,
    // ECS: 0xFE instead of the 0xFF terminator), so WinDAS sees a format error.
    void BadChecksumNext(int count = 1);
    // Scripted values: each reply read of this cell takes the next value (which then stays in memory).
    void ScriptValues(const std::string& space, int block, int addr, const Bytes& values);

    // ---- log (WinDAS ecs.log / ecs2.log format) ----
    const std::string& Log() const { return m_log; }
    void ClearLog() { m_log.clear(); }
    bool SetLogFile(const std::string& path);    // also write the log to this file (binary)
    static std::string HexLog(const Bytes& b);   // "f1,07,..."

    // ---- session script (replayable by run_fake.py and RunScript) ----
    // Everything that changes the monitor (pokes, faults, bytes received) is recorded as script lines.
    const std::string& Script();                 // flushes pending received bytes first
    void ClearScript() { m_script.clear(); m_pendingRx.clear(); }
    // Runs script text through this monitor. Returns false (and sets *error) on an unknown line.
    bool RunScript(const std::string& text, std::string* error = nullptr);
    static std::string SpaceToScript(const std::string& space);    // "01 01" -> "01.01", "" -> "-"
    static std::string SpaceFromScript(const std::string& token);

    // ---- observation ----
    const std::vector<SimHistoryEntry>& History() const { return m_history; }
    DWORD LastBaud() const { return m_baud; }
    DWORD LastTimeoutMs() const { return m_timeoutMs; }
    int ConfigureCount() const { return m_configures; }

private:
    void Write(const std::string& text);
    void Record(const std::string& line);
    void FlushPendingRx();
    bool MatchOne(const SimCommand& c, const Bytes& body, SimMatch& out) const;

    std::vector<SimCommand> m_cmds;
    std::string m_cmdFile;
    int m_type = 2;
    std::map<std::string, int> m_cells;
    int m_default = 0;
    std::map<std::string, std::deque<int>> m_scripted;
    std::map<int, int> m_nak;
    std::deque<int> m_nakQueue;
    int m_drop = 0;
    bool m_unknownNakSet = false;
    int m_unknownNak = 0;
    int m_badSum = 0;
    std::string m_autosavePath;
    std::vector<SimHistoryEntry> m_history;
    Bytes m_rx;                     // framer input
    std::deque<BYTE> m_txQueue;     // reply bytes waiting for ReadByte
    std::string m_log;
    void* m_logFile = nullptr;      // std::FILE*
    std::string m_script;
    Bytes m_pendingRx;
    bool m_recording = true;
    DWORD m_baud = 0, m_timeoutMs = 0;
    int m_configures = 0;
};

} // namespace windas
