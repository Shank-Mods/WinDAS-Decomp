#include "ecs/serial_port.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <cstdio>
#endif

namespace windas {

// Original: 0x4052f7 CSerialPort::CSerialPort
CSerialPort::CSerialPort(ITransport* transport) : m_transport(transport) {}

// Original: 0x4052e0 (default ctor)
// DEVIATION: original leaves the handle uninitialised; we use "no transport", and every I/O call then
// fails (returns 0) instead of touching a garbage handle.
CSerialPort::CSerialPort() : m_transport(nullptr) {}

// Original: 0x405388 CSerialPort::Close
// Original: 0x405500 (compiler-generated: CSerialPort scalar deleting destructor; calls Close, then operator delete if flag&1)
CSerialPort::~CSerialPort() = default;

// Original: 0x4053a9 CSerialPort::Configure
int CSerialPort::Configure(DWORD baud, BYTE byteSize, BYTE parity, BYTE stopBits, DWORD timeoutMs)
{
    if (!m_transport) return 0;
    return m_transport->Configure(baud, byteSize, parity, stopBits, timeoutMs) ? 1 : 0;
}

// Original: 0x405458 CSerialPort::ReadByte
int CSerialPort::ReadByte(BYTE* p)
{
    if (!m_transport) return 0;
    BYTE b = 0;
    if (!m_transport->ReadByte(b)) return 0;   // timeout / error: buffer untouched
    *p = b;
    return 1;
}

// Original: 0x405499 CSerialPort::WriteByte
int CSerialPort::WriteByte(BYTE b)
{
    if (!m_transport) return 0;
    return m_transport->WriteByte(b) ? 1 : 0;
}

// Original: 0x4054da CSerialPort::Purge
int CSerialPort::Purge()
{
    if (!m_transport) return 0;
    return m_transport->Purge() ? 1 : 0;
}

#ifdef _WIN32

// Original: 0x4052f7 CSerialPort::CSerialPort (the CreateFileA half)
Win32SerialTransport::Win32SerialTransport(int portNo)
{
    char name[32];
    std::snprintf(name, sizeof name, "COM%d", portNo);   // format string 0x459508
    m_handle = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
}

// Original: 0x405388 CSerialPort::Close
Win32SerialTransport::~Win32SerialTransport()
{
    // The original calls CloseHandle unconditionally (also on INVALID_HANDLE_VALUE).
    CloseHandle(static_cast<HANDLE>(m_handle));
}

bool Win32SerialTransport::IsOpen() const
{
    return m_handle != INVALID_HANDLE_VALUE;
}

// Original: 0x4053a9 CSerialPort::Configure
bool Win32SerialTransport::Configure(DWORD baud, BYTE byteSize, BYTE parity, BYTE stopBits, DWORD timeoutMs)
{
    HANDLE h = static_cast<HANDLE>(m_handle);
    DCB dcb;
    BOOL ok = GetCommState(h, &dcb);
    if (ok == 1) {
        dcb.BaudRate = baud;
        dcb.ByteSize = byteSize;
        dcb.Parity = parity;
        dcb.StopBits = stopBits;
        ok = SetCommState(h, &dcb);
    }
    if (ok == 1) {
        // UNSURE: baud 0 would divide by zero in the original too; every caller passes 9600.
        COMMTIMEOUTS t;
        t.ReadIntervalTimeout = timeoutMs;
        t.ReadTotalTimeoutMultiplier = static_cast<::DWORD>((10000 / baud) * 2 + 2);   // 4 ms at 9600
        t.ReadTotalTimeoutConstant = timeoutMs;
        t.WriteTotalTimeoutMultiplier = static_cast<::DWORD>((10000 / baud) * 2 + 2);
        t.WriteTotalTimeoutConstant = timeoutMs / 100;
        ok = SetCommTimeouts(h, &t);
    }
    return ok == 1;
}

// Original: 0x405499 CSerialPort::WriteByte
bool Win32SerialTransport::WriteByte(BYTE b)
{
    ::DWORD written = 0;   // Win32 DWORD, not windas::DWORD
    BOOL ok = WriteFile(static_cast<HANDLE>(m_handle), &b, 1, &written, nullptr);
    if (ok == 1 && written != 1) ok = 0;
    return ok == 1;
}

// Original: 0x405458 CSerialPort::ReadByte
bool Win32SerialTransport::ReadByte(BYTE& b)
{
    ::DWORD got = 0;
    BOOL ok = ReadFile(static_cast<HANDLE>(m_handle), &b, 1, &got, nullptr);
    if (ok == 1 && got != 1) ok = 0;   // timeout: ReadFile succeeds with 0 bytes
    return ok == 1;
}

// Original: 0x4054da CSerialPort::Purge
bool Win32SerialTransport::Purge()
{
    return PurgeComm(static_cast<HANDLE>(m_handle), PURGE_TXABORT | PURGE_RXABORT) != 0;   // = 3
}

#endif // _WIN32

} // namespace windas
