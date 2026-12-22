// CEcsPort: ECS / ECS2 packet layer (source file name in the original: EcsFormat.cpp).
// Original ctor 0x40d96f, vtable 0x4506a0. See docs/protocol.md and docs/notes_cmdtable.md.
//
// Global state kept as in the original (behind the accessor functions below):
//   g_ecsType      (0x45f930)  packet format: 1 = ECS, anything else = ECS2 (initial value 0 acts as ECS2)
//   gEcsLoggingOn  (0x45f918)  byte log on/off
//   the log CFile  (0x45f920)  ecs.log / ecs2.log
#pragma once
#include "ecs/serial_port.h"
#include <cstddef>
#include <functional>
#include <string>

namespace windas {

constexpr int kEcsCmdTableSize = 0x40;    // calloc(0x40, 0x98) in 0x40d96f
constexpr int kEcsCmdEntrySize = 0x98;
constexpr int kEcsCmdDwords    = 0x26;    // 38 dwords per entry
constexpr int kEcsBufSize      = 0x100;   // send buffer +0x14, receive buffer +0x114, register buffers

// One command-table entry, as stored on disk and in memory (0x98 bytes = 38 little-endian dwords):
//   dw[0..4]     name, char[20]
//   dw[5..0x14]  send template  (16 tokens)
//   dw[0x15..0x24] reply template (16 tokens)
//   dw[0x25]     transfer mode (0 byte, 1 block, 2 word)
struct EcsCommand {
    DWORD dw[kEcsCmdDwords] = {};

    static constexpr int kSendOffset  = 5;
    static constexpr int kReplyOffset = 0x15;
    static constexpr int kModeIndex   = 0x25;

    const DWORD* SendTemplate() const  { return dw + kSendOffset; }
    const DWORD* ReplyTemplate() const { return dw + kReplyOffset; }
    DWORD Mode() const { return dw[kModeIndex]; }
    std::string Name() const;                           // up to the first NUL of the 20 name bytes
    void FromBytes(const BYTE* raw, std::size_t n);     // overwrite the first n bytes (LE)
    void ToBytes(BYTE* raw) const;                      // 0x98 bytes
};

// Template tokens (docs/protocol.md)
enum : DWORD {
    ECS_TOK_ARG_A = 0x1000,
    ECS_TOK_DATA  = 0x2000,   // | n
    ECS_TOK_ARG_B = 0x4000,
    ECS_TOK_END1  = 0xFF,     // type 1 end
    ECS_TOK_END2  = 0x8000,   // type 2 end
};

// Stand-in for the MFC CFile the loaders read from: Read() has CFile::Read semantics (copies up to n
// bytes, returns how many it copied, short at end of file).
class EcsFileReader {
public:
    explicit EcsFileReader(const Bytes& data) : m_data(data) {}
    std::size_t Read(void* dst, std::size_t n);
    std::size_t Position() const { return m_pos; }
private:
    const Bytes& m_data;
    std::size_t m_pos = 0;
};
// Stand-in for the MFC CFile the savers write to: Write() appends (CFile::Write semantics, no return).
class EcsFileWriter {
public:
    explicit EcsFileWriter(Bytes& out) : m_out(out) {}
    void Write(const void* src, std::size_t n);
private:
    Bytes& m_out;
};
// Reads 4 bytes into a little-endian int the way the original reads straight into the member
// (a short read only overwrites the bytes that were read). Returns the byte count.
std::size_t EcsReadInt32(EcsFileReader& f, int& field);

class CEcsPort : public CSerialPort {
public:
    // Original: 0x40d96f CEcsPort::CEcsPort(int portNo)
    // Allocates the command table, Configure(9600, 8, 0 (no parity), 0 (1 stop bit), 3000), EcsSetLogging(0).
    explicit CEcsPort(ITransport* transport);
    // Original: 0x40da06 CEcsPort::CEcsPort() (no port, no Configure, no EcsSetLogging)
    CEcsPort();
    // Original: 0x40da48 (destructor: closes the log if logging is on, frees the table, CSerialPort dtor)
    ~CEcsPort() override;

    // Original: 0x40dab2 CEcsPort::Transact(cmdId, argA, argB, sendData, replyData)
    // sendData and replyData must each point to at least kEcsBufSize bytes.
    int Transact(int cmdId, BYTE argA, BYTE argB, const BYTE* sendData, BYTE* replyData);

    // Original: 0x40e3c5 CEcsPort::SendPacket
    int SendPacket(const BYTE* buf, int max);
    // Original: 0x40e52d CEcsPort::SendPacketRaw
    int SendPacketRaw(const BYTE* buf, int max);
    // Original: 0x40e3ea CEcsPort::RecvPacket
    int RecvPacket(BYTE* buf, int max);
    // Original: 0x40e673 CEcsPort::ShortPacketGet (unused debug path in the original)
    int ShortPacketGet(BYTE* buf, int max);
    // Original: 0x40e721 CEcsPort::ReportError
    void ReportError(int code, const EcsCommand& cmd);

    // Original: 0x40e740 CEcsPort::LoadCommands(CFile*)
    int LoadCommands(EcsFileReader& file);
    // Original: 0x40e833 CEcsPort::SaveCommands(CFile*): "====", "FOR=", count, "====", then count
    // 0x98-byte entries. Mirror of LoadCommands. Returns 1.
    int SaveCommands(EcsFileWriter& file) const;
    // Original: 0x40e928 EcsFormat_EmptyStub (proposed CEcsPort::GetBuffers(BYTE* send, BYTE* recv)).
    // No callers. ORIGINAL BUG: it stores this+0x14 / this+0x114 into its own by-value parameters, so the
    // caller never sees the buffer addresses; the function has no effect.
    void GetBuffers(BYTE* send, BYTE* recv) const;
    // Original: 0x40e976 CEcsPort::GetCommand(out, id) (returns a copy, like the original)
    EcsCommand GetCommand(int id) const;
    // Original: 0x40e94a CEcsPort::SetCommand(id, entry)
    void SetCommand(int id, const EcsCommand& entry);
    // Original: 0x40e9a5 CEcsPort::SetCommandCount
    void SetCommandCount(int n) { m_cmdCount = n; }
    // Original: 0x40e9be CEcsPort::GetCommandCount
    int GetCommandCount() const { return m_cmdCount; }

    // Rebuild-only accessors for what ReportError stores (+0xc / +0x10). No reader found in the original.
    int LastErrorCode() const { return m_lastError; }
    const EcsCommand& LastErrorCommand() const { return m_lastErrorCmd; }
    // Rebuild-only: the last packet built / received (+0x14 / +0x114), for tests and the UI.
    const BYTE* SendBuffer() const { return m_sendBuf; }
    const BYTE* RecvBuffer() const { return m_recvBuf; }

protected:
    EcsCommand m_cmds[kEcsCmdTableSize];   // +0x8  (pointer to the calloc'd table in the original)
    int m_lastError = 0;                   // +0xc
    EcsCommand m_lastErrorCmd;             // +0x10 (a pointer to a stack copy in the original, see ReportError)
    BYTE m_sendBuf[kEcsBufSize] = {};      // +0x14
    BYTE m_recvBuf[kEcsBufSize] = {};      // +0x114
    int m_cmdCount = 0;                    // +0x214
};

// Original: 0x40e080 EcsCheckReply1(tmpl, reply, out). Type 1 reply check with nibble rebuild.
// tmplCount (rebuild-only) = how many dwords tmpl may be read (the rest of the 38-dword entry).
// reply and out must each point to at least kEcsBufSize bytes.
int EcsCheckReply1(const DWORD* tmpl, int tmplCount, const BYTE* reply, BYTE* out);
// Original: 0x40e1d0 EcsCheckReply2(tmpl, reply, out). Type 2 reply check: 0x60 NAK, literals, 8-bit sum.
int EcsCheckReply2(const DWORD* tmpl, int tmplCount, const BYTE* reply, BYTE* out);

// Original: 0x40eaac EcsSetType
void EcsSetType(int type);
inline void EcsSetType(EcsType type) { EcsSetType(static_cast<int>(type)); }
// Original: 0x40eac1 EcsGetType
int EcsGetType();
// Original: 0x40e9d2 EcsIsLogging
int EcsIsLogging();
// Original: 0x40e9e2 EcsSetLogging (sets the flag only; does not open or close the file)
void EcsSetLogging(int on);
// Original: 0x40e9f7 EcsOpenLog: creates/truncates "ecs.log" (type 1) or "ecs2.log" in the current
// directory and turns logging on.
void EcsOpenLog();
// Original: 0x40ea8d EcsCloseLog
void EcsCloseLog();

// Rebuild-only hooks (the original calls MFC directly):
// Log capture for tests: while set, EcsOpenLog/the packet log write into *sink instead of a file
// (EcsOpenLog clears it, like the file's truncation). nullptr = back to the real file.
void EcsSetLogCapture(std::string* sink);
// AfxMessageBox replacement. Texts are passed as the original's raw bytes (some are Shift-JIS).
// Default: no handler (message dropped). The UI layer installs one that shows a box.
void EcsSetMessageBoxHandler(std::function<void(const std::string&)> handler);
void EcsMessageBox(const std::string& text);

} // namespace windas
