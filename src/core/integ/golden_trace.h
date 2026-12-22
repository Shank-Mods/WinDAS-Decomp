// Golden traces: a scenario plus the exact WinDAS byte log (ecs.log / ecs2.log text) it must produce.
//
// File format (tests/integ/golden/<name>.txt), header lines end in LF, the log keeps WinDAS's CR LF:
//
//   # windas-golden 1
//   # model: 3549                     model file base name (selected through the data load chain)
//   # mode: sim                       sim    = SimMonitor answers (memory + faults from the steps)
//                                     replay = the answers come from the log below (real captures)
//   # step: write CONTRAST 0x80       steps, run in order (grammar in RunGolden / docs/rebuild_integ.md)
//   # step: read CONTRAST expect=0x80
//   # --- log ---
//   f1,07,01,05,28,80,8e,=> 50,03,53,\r\n ...   (raw bytes up to end of file)
//
// A file without the "# --- log ---" line (or any file when WINDAS_UPDATE_GOLDEN is set) is
// (re)generated from the current build instead of compared.
#pragma once
#include "common/interfaces.h"
#include "integ/sim_monitor.h"
#include <string>
#include <vector>

namespace windas {

struct GoldenFile {
    std::string name;                 // file name without .txt
    std::string model;                // "# model:"
    std::string mode = "sim";         // "# mode:"
    std::vector<std::string> steps;   // "# step:" lines
    std::string header;               // header text up to and including the marker line
    bool hasLog = false;
    std::string log;                  // bytes after the marker line
};

extern const char* const kGoldenLogMarker;   // "# --- log ---"

bool ParseGolden(const std::string& text, GoldenFile& out, std::string* error);
// Header (with marker line, added if missing) + log.
std::string FormatGolden(const GoldenFile& g, const std::string& log);

// One exchange of a WinDAS log: the packet sent and the reply bytes received.
struct LogExchange {
    Bytes send;
    Bytes reply;          // bytes the monitor really sent (for a timeout: without the stale byte)
    bool complete = false;// reply ended with CR LF; false = the read timed out after `reply`
    Bytes logged;         // reply bytes as logged (a timeout adds the stale buffer byte)
};

// Parses an ecs.log / ecs2.log. After a timeout the log runs the stale byte straight into the next
// packet; `matcher` (the chassis command table) finds where the next packet starts.
// UNSURE: heuristic split = the longest suffix that matches a send template (see the notes).
bool ParseWinLog(const std::string& log, const SimMonitor& matcher, std::vector<LogExchange>& out,
                 std::string* error);

// ITransport that answers from a parsed log (replay mode). Records where WinDAS's packets differ.
class ReplayTransport : public ITransport {
public:
    ReplayTransport() = default;
    explicit ReplayTransport(std::vector<LogExchange> ex) : m_ex(std::move(ex)) {}
    void SetExchanges(std::vector<LogExchange> ex) { m_ex = std::move(ex); m_index = 0; m_reading = false; }
    bool Configure(DWORD, BYTE, BYTE, BYTE, DWORD) override { return true; }
    bool WriteByte(BYTE b) override;
    bool ReadByte(BYTE& b) override;
    bool Purge() override;
    const std::vector<std::string>& Mismatches() const { return m_mismatch; }
    std::size_t Consumed() const { return m_index + (m_reading ? 1 : 0); }
    std::size_t Total() const { return m_ex.size(); }

private:
    void StartReading();
    std::vector<LogExchange> m_ex;
    std::size_t m_index = 0;
    bool m_reading = false;
    std::size_t m_pos = 0;
    Bytes m_written;
    std::vector<std::string> m_mismatch;
};

struct GoldenResult {
    bool ok = false;
    std::vector<std::string> errors;   // step failures and setup problems
    std::string winLog;                // WinDAS-side log produced by this build
    std::string simLog;                // SimMonitor's log (sim mode)
    std::string script;                // SimMonitor session script (sim mode), for run_fake.py
    std::string memoryJson;            // SimMonitor memory at the end (sim mode)
    std::string busPath;               // command file the session used
    int ecsType = 0;
    bool timeouts = false;             // some packet got no reply (sim log then differs from winLog)
};

// Runs the golden's steps against a SimSession on `root` (the original program folder).
GoldenResult RunGolden(const GoldenFile& g, const std::string& root);

// Hook for the procedure engine (src/core/prc), see integ/prc_hook.h.

} // namespace windas
