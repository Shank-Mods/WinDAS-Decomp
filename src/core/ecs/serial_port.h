// CSerialPort: the original's one-byte-at-a-time serial wrapper (0x4052f7..0x4054da, vtable 0x44f6c4).
//
// In the original the class owns a Win32 COM handle. In the rebuild the handle lives behind ITransport
// (common/interfaces.h) so tests can run without a COM port: CSerialPort forwards to the transport and
// keeps the original's BOOL-style return values (1 = success, 0 = failure).
// Win32SerialTransport (below, _WIN32 only) is the real transport and does exactly the Win32 calls the
// original makes.
#pragma once
#include "common/interfaces.h"
#include "common/types.h"

namespace windas {

class CSerialPort {
public:
    // Original: 0x4052f7 CSerialPort::CSerialPort(int portNo)
    // The original formats "COM%d" and calls CreateFileA here; that part is Win32SerialTransport's ctor.
    // The transport is not owned and must outlive this object.
    explicit CSerialPort(ITransport* transport);
    // Original: 0x4052e0 (default ctor, only sets the vtable; no port is opened)
    CSerialPort();
    // Original: 0x405388 CSerialPort::Close (the destructor body: resets the vtable, CloseHandle).
    // Closing the handle is the transport's job in the rebuild (Win32SerialTransport::~).
    virtual ~CSerialPort();

    CSerialPort(const CSerialPort&) = delete;
    CSerialPort& operator=(const CSerialPort&) = delete;

    // Original: 0x4053a9 CSerialPort::Configure(baud, byteSize, parity, stopBits, timeoutMs)
    int Configure(DWORD baud, BYTE byteSize, BYTE parity, BYTE stopBits, DWORD timeoutMs);
    // Original: 0x405458 CSerialPort::ReadByte. On failure *p is left unchanged (as ReadFile leaves the
    // buffer when it reads 0 bytes); RecvPacket's log relies on that.
    int ReadByte(BYTE* p);
    // Original: 0x405499 CSerialPort::WriteByte
    int WriteByte(BYTE b);
    // Original: 0x4054da CSerialPort::Purge (PurgeComm(TXABORT|RXABORT))
    int Purge();

    ITransport* Transport() const { return m_transport; }

protected:
    ITransport* m_transport;   // original +4: HANDLE
};

#ifdef _WIN32
// The real COM-port transport: the Win32 half of the original CSerialPort.
// Never instantiated by the tests.
class Win32SerialTransport : public ITransport {
public:
    // Original: 0x4052f7. Formats "COM%d" (note: no "\\.\" prefix, so COM10 and above can't be opened,
    // same as the original) and opens it with CreateFileA(GENERIC_READ|GENERIC_WRITE, 0, NULL,
    // OPEN_EXISTING, 0, NULL).
    explicit Win32SerialTransport(int portNo);
    // Original: 0x405388 (CloseHandle)
    ~Win32SerialTransport() override;

    Win32SerialTransport(const Win32SerialTransport&) = delete;
    Win32SerialTransport& operator=(const Win32SerialTransport&) = delete;

    bool IsOpen() const;
    bool Configure(DWORD baud, BYTE byteSize, BYTE parity, BYTE stopBits, DWORD timeoutMs) override;
    bool WriteByte(BYTE b) override;
    bool ReadByte(BYTE& b) override;
    bool Purge() override;

private:
    void* m_handle;   // HANDLE (void* so this header doesn't need <windows.h>)
};
#endif

} // namespace windas
