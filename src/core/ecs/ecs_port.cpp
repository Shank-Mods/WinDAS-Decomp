#include "ecs/ecs_port.h"
#include <cstdio>
#include <cstring>

namespace windas {

// ---------------------------------------------------------------------------------------------
// Global state (kept global like the original; only reachable through the accessors below)
// ---------------------------------------------------------------------------------------------
int g_ecsType = 0;        // 0x45f930 (.data, initial 0: every "== 1" test fails, so 0 behaves as ECS2)
int gEcsLoggingOn = 0;    // 0x45f918

namespace {
// The static CFile at 0x45f920 (ecs.log / ecs2.log), defined in EcsFormat.cpp in the original.
struct EcsLogFile {
    std::FILE* f = nullptr;
    // Original: 0x40d93f _StaticCtor_g_ecsLogFile (CFile::CFile(): no file, m_bCloseOnDelete = FALSE)
    EcsLogFile() {}
    // Original: 0x40d960 _StaticDtor_g_ecsLogFile (CFile::~CFile)
    // MFC's ~CFile closes only when m_bCloseOnDelete is set; the default constructor and CFile::Open leave
    // it FALSE, so a log still open at exit is not closed here either (the OS closes the handle; every
    // write is flushed, as CFile is unbuffered).
    ~EcsLogFile() {}
};
// Original: 0x40d930 _StaticInit_g_ecsLogFile
// Original: 0x40d94e _StaticAtexit_g_ecsLogFile
EcsLogFile g_ecsLogFile;
std::string* g_ecsLogCapture = nullptr;                     // rebuild-only test hook
std::function<void(const std::string&)> g_messageBox;       // rebuild-only AfxMessageBox hook

// CFile::Write on the log file.
// DEVIATION: original's EcsOpenLog does not check CFile::Open, so a failed open followed by a write
// would raise an MFC CFileException. We drop the bytes instead.
void LogWrite(const char* p, std::size_t n)
{
    if (g_ecsLogCapture) {
        g_ecsLogCapture->append(p, n);
    } else if (g_ecsLogFile.f) {
        std::fwrite(p, 1, n, g_ecsLogFile.f);
        std::fflush(g_ecsLogFile.f);   // CFile is unbuffered
    }
}

// One logged byte: _itoa(b, buf, 16) gives lowercase hex; a single digit gets a leading '0'.
// Then the 1-byte separator "," (0x459aa4 receive / 0x459aa8 send).
void LogByte(BYTE b)
{
    char hex[3];
    std::snprintf(hex, sizeof hex, "%02x", static_cast<unsigned>(b));
    LogWrite(hex, 2);
    LogWrite(",", 1);
}
} // namespace

// Original: 0x40eaac EcsSetType
void EcsSetType(int type) { g_ecsType = type; }
// Original: 0x40eac1 EcsGetType
int EcsGetType() { return g_ecsType; }
// Original: 0x40e9d2 EcsIsLogging
int EcsIsLogging() { return gEcsLoggingOn; }
// Original: 0x40e9e2 EcsSetLogging
void EcsSetLogging(int on) { gEcsLoggingOn = on; }

// Original: 0x40e9f7 EcsOpenLog
void EcsOpenLog()
{
    const char* name = (g_ecsType == 1) ? "ecs.log" : "ecs2.log";   // 0x459b04 / 0x459b0c
    if (g_ecsLogCapture) {
        g_ecsLogCapture->clear();
    } else {
        // CFile::Open(name, modeCreate|modeWrite|shareDenyWrite = 0x1021): create or truncate.
        // UNSURE: opening while already open: MFC would ASSERT in a debug build; we close first.
        if (g_ecsLogFile.f) std::fclose(g_ecsLogFile.f);
        g_ecsLogFile.f = std::fopen(name, "wb");
    }
    gEcsLoggingOn = 1;   // set even if the open failed (see LogWrite)
}

// Original: 0x40ea8d EcsCloseLog
void EcsCloseLog()
{
    if (g_ecsLogFile.f) {
        std::fclose(g_ecsLogFile.f);
        g_ecsLogFile.f = nullptr;
    }
    gEcsLoggingOn = 0;
}

void EcsSetLogCapture(std::string* sink) { g_ecsLogCapture = sink; }
void EcsSetMessageBoxHandler(std::function<void(const std::string&)> handler) { g_messageBox = std::move(handler); }
void EcsMessageBox(const std::string& text)
{
    if (g_messageBox) g_messageBox(text);
}

// ---------------------------------------------------------------------------------------------
// EcsCommand / file reader helpers (rebuild-only)
// ---------------------------------------------------------------------------------------------
std::string EcsCommand::Name() const
{
    BYTE raw[kEcsCmdEntrySize];
    ToBytes(raw);
    std::size_t n = 0;
    while (n < 20 && raw[n] != 0) ++n;
    return std::string(reinterpret_cast<const char*>(raw), n);
}

void EcsCommand::FromBytes(const BYTE* raw, std::size_t n)
{
    BYTE cur[kEcsCmdEntrySize];
    ToBytes(cur);
    if (n > sizeof cur) n = sizeof cur;
    std::memcpy(cur, raw, n);
    for (int i = 0; i < kEcsCmdDwords; ++i) {
        const BYTE* p = cur + i * 4;
        dw[i] = DWORD(p[0]) | DWORD(p[1]) << 8 | DWORD(p[2]) << 16 | DWORD(p[3]) << 24;
    }
}

void EcsCommand::ToBytes(BYTE* raw) const
{
    for (int i = 0; i < kEcsCmdDwords; ++i) {
        raw[i * 4 + 0] = BYTE(dw[i]);
        raw[i * 4 + 1] = BYTE(dw[i] >> 8);
        raw[i * 4 + 2] = BYTE(dw[i] >> 16);
        raw[i * 4 + 3] = BYTE(dw[i] >> 24);
    }
}

std::size_t EcsFileReader::Read(void* dst, std::size_t n)
{
    std::size_t avail = m_pos < m_data.size() ? m_data.size() - m_pos : 0;
    if (n > avail) n = avail;
    if (n) std::memcpy(dst, m_data.data() + m_pos, n);
    m_pos += n;
    return n;
}

void EcsFileWriter::Write(const void* src, std::size_t n)
{
    const BYTE* p = static_cast<const BYTE*>(src);
    m_out.insert(m_out.end(), p, p + n);
}

std::size_t EcsReadInt32(EcsFileReader& f, int& field)
{
    DWORD v = static_cast<DWORD>(field);
    BYTE b[4] = { BYTE(v), BYTE(v >> 8), BYTE(v >> 16), BYTE(v >> 24) };
    std::size_t n = f.Read(b, 4);
    field = static_cast<int>(DWORD(b[0]) | DWORD(b[1]) << 8 | DWORD(b[2]) << 16 | DWORD(b[3]) << 24);
    return n;
}

// ---------------------------------------------------------------------------------------------
// CEcsPort
// ---------------------------------------------------------------------------------------------

// Original: 0x40d96f CEcsPort::CEcsPort
CEcsPort::CEcsPort(ITransport* transport) : CSerialPort(transport)
{
    m_cmdCount = 0;
    Configure(9600, 8, 0, 0, 3000);   // 0x2580, 8 bits, NOPARITY, ONESTOPBIT, 3000 ms
    EcsSetLogging(0);
}

// Original: 0x40da06 CEcsPort::CEcsPort()
// DEVIATION: +0xc/+0x10 and the buffers are uninitialised in the original; zeroed here.
CEcsPort::CEcsPort() : CSerialPort()
{
    m_cmdCount = 0;
}

// Original: 0x40da48 (CEcsPort destructor)
// Original: 0x40eae0 (compiler-generated: CEcsPort scalar deleting destructor; calls 0x40da48, then operator delete if flag&1)
CEcsPort::~CEcsPort()
{
    if (gEcsLoggingOn != 0) EcsCloseLog();
}

// Original: 0x40e721 CEcsPort::ReportError
// Stores the code at +0xc and a pointer to the command at +0x10.
// DEVIATION: the original stores the address of Transact's stack copy of the entry, which dangles as
// soon as Transact returns; we store a copy of the entry. Nothing in the original reads either field.
void CEcsPort::ReportError(int code, const EcsCommand& cmd)
{
    m_lastError = code;
    m_lastErrorCmd = cmd;
}

// Original: 0x40e928 EcsFormat_EmptyStub (proposed CEcsPort::GetBuffers)
void CEcsPort::GetBuffers(BYTE* send, BYTE* recv) const
{
    // ORIGINAL BUG: the original does `send = this+0x14; recv = this+0x114;` on the by-value parameters
    // (ret 8, nothing written through them). Kept as a no-op.
    (void)send;
    (void)recv;
}

// Original: 0x40e976 CEcsPort::GetCommand
EcsCommand CEcsPort::GetCommand(int id) const
{
    // DEVIATION: original indexes the 64-entry table without a check (ids come from signed REG bytes,
    // so a byte >= 0x80 would index backwards). Out-of-range ids give an all-zero entry.
    if (id < 0 || id >= kEcsCmdTableSize) return EcsCommand();
    return m_cmds[id];
}

// Original: 0x40e94a CEcsPort::SetCommand (no callers in the original)
void CEcsPort::SetCommand(int id, const EcsCommand& entry)
{
    if (id < 0 || id >= kEcsCmdTableSize) return;   // DEVIATION: bounds guard
    m_cmds[id] = entry;
}

// Original: 0x40e740 CEcsPort::LoadCommands
// Section header: 4 ignored bytes ("===="), 4 ignored bytes ("FOR="), count, 4 ignored bytes ("====").
// Then count x 0x98-byte entries read straight into the table; a short read ends the loop and the count
// becomes the number of whole entries read. Both ECS-type branches of the original are identical.
int CEcsPort::LoadCommands(EcsFileReader& file)
{
    BYTE dummy[8];
    file.Read(dummy, 4);
    file.Read(dummy, 4);
    int result = static_cast<int>(EcsReadInt32(file, m_cmdCount));
    file.Read(dummy, 4);
    int i = 0;
    for (; i < m_cmdCount; ++i) {
        BYTE raw[kEcsCmdEntrySize];
        std::size_t n = file.Read(raw, kEcsCmdEntrySize);
        // DEVIATION: original writes entry i even when i >= 64 (heap overflow; no shipped file has more
        // than 57). We still consume the bytes, so the following sections stay aligned, but drop them.
        if (i < kEcsCmdTableSize) m_cmds[i].FromBytes(raw, n);
        result = static_cast<int>(n);
        if (n != kEcsCmdEntrySize) {
            result = 0;
            break;
        }
    }
    m_cmdCount = i;
    return result;
}

// Original: 0x40e833 CEcsPort::SaveCommands
// The markers are the 4-byte prefixes of the original's 8-byte literals (0x459afc "====",
// 0x459af4 "FOR="). Both g_ecsType branches of the original write the same 0x98 bytes.
int CEcsPort::SaveCommands(EcsFileWriter& file) const
{
    static const char kSep[8] = "====";   // 0x459afc
    static const char kFor[8] = "FOR=";   // 0x459af4
    file.Write(kSep, 4);
    file.Write(kFor, 4);
    BYTE cnt[4] = { BYTE(m_cmdCount), BYTE(m_cmdCount >> 8), BYTE(m_cmdCount >> 16), BYTE(m_cmdCount >> 24) };
    file.Write(cnt, 4);
    file.Write(kSep, 4);
    for (int i = 0; i < m_cmdCount; ++i) {
        BYTE raw[kEcsCmdEntrySize] = {};
        // DEVIATION: the original reads entries past the 64-entry table for a larger count; we write
        // zero entries there (LoadCommands never stores more than 64).
        if (i < kEcsCmdTableSize) m_cmds[i].ToBytes(raw);
        file.Write(raw, kEcsCmdEntrySize);
    }
    return 1;
}

// Original: 0x40dab2 CEcsPort::Transact
// Builds the packet from the send template into +0x14, sends it, receives the reply into +0x114 and
// checks it against the reply template (data bytes go to replyData).
int CEcsPort::Transact(int cmdId, BYTE argA, BYTE argB, const BYTE* sendData, BYTE* replyData)
{
    int result = ECS_OK;
    if (cmdId == 0) return 1;   // command 0 ("NON") is a no-op

    // DEVIATION: original has no range check on cmdId (see GetCommand); refuse instead of reading
    // outside the table.
    if (cmdId < 0 || cmdId >= kEcsCmdTableSize) return ECS_ERR_COMM;

    // The original walks the template inside a 38-dword stack copy of the entry and has no limit,
    // so a template without an end token runs into the reply template and then off the copy.
    // DEVIATION: we stop at the end of the copy, and also refuse packets that would overflow the
    // 0x100-byte send buffer or read past the caller's 0x100-byte data buffer (original: no checks).
    // Valid templates (all shipped files) never reach these limits.
    const int maxTokens = kEcsCmdDwords - EcsCommand::kSendOffset;   // 33
    bool overflow = false;
    int pos = 0;       // local_18
    int dataIdx = 0;   // local_28
    // (The original also counts arg tokens in local_2c; the count is never used.)
    auto put = [&](BYTE b) {
        if (pos < kEcsBufSize) m_sendBuf[pos] = b; else overflow = true;
        ++pos;
    };
    auto data = [&](int i) -> BYTE {
        if (i < kEcsBufSize) return sendData[i];
        overflow = true;
        return 0;
    };

    EcsCommand cmd = GetCommand(cmdId);
    const DWORD* tmpl = cmd.SendTemplate();

    if (g_ecsType == 1) {
        // ---- ECS (type 1): data as nibbles, 0xFF terminator, no checksum ----
        int i = 0;
        for (; i < maxTokens && tmpl[i] != ECS_TOK_END1; ++i) {
            DWORD tok = tmpl[i];
            if (static_cast<int>(tok) < 0x100) {
                put(static_cast<BYTE>(tok));
            } else if (tok == ECS_TOK_ARG_A) {
                put(argA);
            } else if (tok == ECS_TOK_ARG_B) {
                put(argB);
            } else if ((tok & ECS_TOK_DATA) == ECS_TOK_DATA) {
                // n wire bytes: each data byte becomes hi nibble, lo nibble; an odd n sends the last
                // data byte whole.
                DWORD n = tok & 0xffffdfff;
                for (int j = 0; j < static_cast<int>(n); j += 2) {
                    BYTE d = data(dataIdx);
                    if (static_cast<DWORD>(j) + 1U == n) {
                        // ORIGINAL BUG (not reached by shipped data): a whole byte of 0xFF here, or an
                        // argA/argB of 0xFF above, ends the packet early in SendPacketRaw.
                        put(d);
                    } else {
                        put(static_cast<BYTE>(d >> 4));
                        put(static_cast<BYTE>(d & 0xF));
                    }
                    ++dataIdx;
                }
            }
            // any other token is skipped without output
        }
        if (i >= maxTokens) overflow = true;
        put(0xFF);
        if (overflow) return ECS_ERR_COMM;

        if (SendPacket(m_sendBuf, kEcsBufSize) != 1) result = ECS_ERR_COMM;
        if (result == 1 && RecvPacket(m_recvBuf, kEcsBufSize) != 1) result = ECS_ERR_COMM;
        if (result == 1) {
            EcsCommand c = GetCommand(cmdId);
            if (EcsCheckReply1(c.ReplyTemplate(), kEcsCmdDwords - EcsCommand::kReplyOffset,
                               m_recvBuf, replyData) != 1)
                result = ECS_ERR_FORMAT;
        }
        if (result != 1) ReportError(result, GetCommand(cmdId));
        return result;
    }

    // ---- ECS2 (type 2): raw data, length literal in byte[1], 8-bit sum appended ----
    WORD sum = 0;   // local_30 (short)
    int i = 0;
    for (; i < maxTokens && tmpl[i] != ECS_TOK_END2; ++i) {
        DWORD tok = tmpl[i];
        if (static_cast<int>(tok) < 0x100) {
            put(static_cast<BYTE>(tok));
            sum = static_cast<WORD>(sum + static_cast<BYTE>(tok));
        } else if (tok == ECS_TOK_ARG_A) {
            put(argA);
            sum = static_cast<WORD>(sum + argA);
        } else if (tok == ECS_TOK_ARG_B) {
            put(argB);
            sum = static_cast<WORD>(sum + argB);
        } else if ((tok & ECS_TOK_DATA) == ECS_TOK_DATA) {
            int n = static_cast<int>(tok & 0xffffdfff);
            for (int j = 0; j < n; ++j) {
                BYTE d = data(dataIdx);
                put(d);
                sum = static_cast<WORD>(sum + d);
                ++dataIdx;
            }
        }
    }
    if (i >= maxTokens) overflow = true;
    put(static_cast<BYTE>(sum));
    if (overflow) return ECS_ERR_COMM;

    if (SendPacket(m_sendBuf, kEcsBufSize) != 1) result = ECS_ERR_COMM;
    if (result == 1 && RecvPacket(m_recvBuf, kEcsBufSize) != 1) result = ECS_ERR_COMM;
    if (result == 1) {
        EcsCommand c = GetCommand(cmdId);
        result = EcsCheckReply2(c.ReplyTemplate(), kEcsCmdDwords - EcsCommand::kReplyOffset,
                                m_recvBuf, replyData);
        if (result != 1) {
            if (result < static_cast<int>(ECS_ERR_NAK_BASE)) {
                result = ECS_ERR_FORMAT;
            }
            // else: the original formats "ECS2 ERROR Code :%02X" (0x459a70) with the NAK code into a
            // local CString and then discards it (dead code; nothing is shown here). The NAK code
            // stays in the result as 0x20001000 + code.
        }
    }
    if (result != 1) ReportError(result, GetCommand(cmdId));
    return result;
}

// Original: 0x40e3c5 CEcsPort::SendPacket
int CEcsPort::SendPacket(const BYTE* buf, int max)
{
    return SendPacketRaw(buf, max);
}

// Original: 0x40e52d CEcsPort::SendPacketRaw
// Purges, then writes one byte at a time: type 1 up to and including the 0xFF, type 2 up to index
// buf[1]-1 (buf[1] is the packet length). Each byte is logged before it is written; the end of the
// packet is logged as "=> " (0x459aac / 0x459ab0).
int CEcsPort::SendPacketRaw(const BYTE* buf, int max)
{
    Purge();   // result ignored, as in the original
    BYTE len = buf[1];
    for (int i = 0; i < max; ++i) {
        if (gEcsLoggingOn != 0) LogByte(buf[i]);
        int ok = WriteByte(buf[i]);
        if (ok != 1) return ok;
        if (g_ecsType == 1) {
            if (buf[i] == 0xFF) {
                if (gEcsLoggingOn != 0) LogWrite("=> ", 3);
                return 1;
            }
        } else if (i == static_cast<short>(len - 1)) {
            // A length byte of 0 never matches (-1): the whole max bytes are sent. Faithful.
            if (gEcsLoggingOn != 0) LogWrite("=> ", 3);
            return 1;
        }
    }
    return 1;   // max bytes written without reaching the end
}

// Original: 0x40e3ea CEcsPort::RecvPacket
// Reads one byte at a time: type 1 until 0xFF, type 2 until index byte[1]-1. Each byte is logged as it
// arrives (also on a failed read, where the log shows whatever was left in the buffer); a complete
// packet ends the log line with CRLF. Returns 1, or 0x20000003 if a read failed / timed out.
int CEcsPort::RecvPacket(BYTE* buf, int max)
{
    short endIdx = 0xff;   // local_1c
    int ok = 1;
    for (int i = 0; i < max; ++i) {
        ok = ReadByte(&buf[i]);
        if (i == 1) endIdx = static_cast<short>(buf[1] - 1);
        if (gEcsLoggingOn != 0) LogByte(buf[i]);
        if (ok != 1) break;
        if (g_ecsType == 1) {
            if (buf[i] == 0xFF) {
                if (gEcsLoggingOn != 0) LogWrite("\r\n", 2);
                break;
            }
        } else if (i == endIdx) {
            if (gEcsLoggingOn != 0) LogWrite("\r\n", 2);
            break;
        }
    }
    if (ok != 1) ok = ECS_ERR_TIMEOUT;
    return ok;
}

// Original: 0x40e673 CEcsPort::ShortPacketGet ("No use this command ... shortPacetGet in EcsFormat.cpp")
int CEcsPort::ShortPacketGet(BYTE* buf, int max)
{
    EcsMessageBox("No use this command .\n This is  shortPacetGet in EcsFormat.cpp");   // 0x459ab4
    int ok = 1;
    Configure(9600, 8, 0, 0, 100);
    for (int i = 0; i < max; ++i) {
        ok = ReadByte(&buf[i]);
        if (ok != 1 || buf[i] == 0xFF) break;
    }
    if (ok != 1) ok = ECS_ERR_TIMEOUT;
    Configure(9600, 8, 0, 0, 3000);
    return ok;
}

// ---------------------------------------------------------------------------------------------
// Reply checks
// ---------------------------------------------------------------------------------------------

// Original: 0x40e080 EcsCheckReply1
int EcsCheckReply1(const DWORD* tmpl, int tmplCount, const BYTE* reply, BYTE* out)
{
    int result = 1;
    int r = 0;   // reply index (local_8)
    int o = 0;   // out index (local_18)
    for (int t = 0;; ++t) {
        // DEVIATION: original has no token limit (reads off the end of the entry copy) and no buffer
        // checks; stop with a format error instead.
        if (t >= tmplCount || r >= kEcsBufSize) return ECS_ERR_FORMAT;
        DWORD tok = tmpl[t];
        if (tok == ECS_TOK_END1) {
            // The 0xFF that ended the reply must sit exactly here.
            if (static_cast<BYTE>(tok) != reply[r]) result = ECS_ERR_FORMAT;
            return result;
        }
        if (static_cast<int>(tok) < 0x100) {
            if (static_cast<BYTE>(tok) != reply[r]) {
                // The original jumps to the end-token compare, which compares the same (mismatching)
                // pair again, so the result is always a format error.
                return ECS_ERR_FORMAT;
            }
            ++r;
        }
        if ((tok & ECS_TOK_DATA) == ECS_TOK_DATA) {
            DWORD n = tok & 0xffffdfff;
            for (int j = 0; j < static_cast<int>(n); j += 2) {
                if (r + 1 >= kEcsBufSize || o >= kEcsBufSize) return ECS_ERR_FORMAT;   // DEVIATION: bounds
                if (static_cast<DWORD>(j) + 1U == n) {
                    // ORIGINAL BUG: the odd tail byte is copied but neither r nor o advances, so the
                    // next literal (normally the 0xFF) is compared with the data byte. No shipped reply
                    // template has an odd count, so this is never reached with real data.
                    out[o] = reply[r];
                } else {
                    out[o] = static_cast<BYTE>(reply[r] * 16 + (reply[r + 1] & 0xF));
                    r += 2;
                    ++o;
                }
            }
        }
        // 0x1000 / 0x4000 (and any other token) consume nothing
    }
}

// Original: 0x40e1d0 EcsCheckReply2
int EcsCheckReply2(const DWORD* tmpl, int tmplCount, const BYTE* reply, BYTE* out)
{
    WORD sum = 0;   // local_14
    int result = 1;
    int r = 0;      // local_1c
    int o = 0;      // local_2c
    if (reply[0] == '`') {
        // 0x60: the monitor rejected the command; byte 2 is its error code.
        return reply[2] + static_cast<int>(ECS_ERR_NAK_BASE);
    }
    for (int t = 0;; ++t) {
        // DEVIATION: the original only stops at token 16 (below); tmplCount is the rebuild's extra guard.
        if (t >= tmplCount) return ECS_ERR_FORMAT;
        if (tmpl[t] == ECS_TOK_END2) break;
        if (t > 0xF) return ECS_ERR_FORMAT;   // more than 16 tokens without an end
        DWORD tok = tmpl[t];
        if (r >= kEcsBufSize) return ECS_ERR_FORMAT;   // DEVIATION: bounds
        if (static_cast<int>(tok) < 0x100) {
            if (static_cast<BYTE>(tok) != reply[r]) {
                EcsMessageBox("Format FIX data is missing!");   // 0x459a88
                result = ECS_ERR_FORMAT;
                break;
            }
            sum = static_cast<WORD>(sum + reply[r]);
            ++r;
        }
        if ((tok & ECS_TOK_DATA) == ECS_TOK_DATA) {
            int n = static_cast<int>(tok & 0xffffdfff);
            for (int j = 0; j < n; ++j) {
                if (r >= kEcsBufSize || o >= kEcsBufSize) return ECS_ERR_FORMAT;   // DEVIATION: bounds
                out[o] = reply[r];
                sum = static_cast<WORD>(sum + reply[r]);
                ++r;
                ++o;
            }
        }
    }
    if (r >= kEcsBufSize) return ECS_ERR_FORMAT;   // DEVIATION: bounds
    // After the template: the checksum byte (also checked after a literal mismatch; the result is a
    // format error either way).
    if (static_cast<WORD>(reply[r]) != (sum & 0xFF)) result = ECS_ERR_FORMAT;
    return result;
}

} // namespace windas
