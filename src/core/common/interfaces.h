// Interfaces between core layers, so each layer can be built and tested on its own.
#pragma once
#include "types.h"

namespace windas {

// Byte transport under CSerialPort. The real one wraps a Win32 COM handle; tests use a fake.
// Mirrors the original's one-byte-at-a-time I/O (CSerialPort::WriteByte/ReadByte, 0x405499/0x405458).
class ITransport {
public:
    virtual ~ITransport() = default;
    virtual bool Configure(DWORD baud, BYTE byteSize, BYTE parity, BYTE stopBits, DWORD timeoutMs) = 0;
    virtual bool WriteByte(BYTE b) = 0;
    virtual bool ReadByte(BYTE& b) = 0;      // false on timeout or error
    virtual bool Purge() = 0;                // PurgeComm(TXABORT|RXABORT)
};

// Register access as the procedure interpreter and UI see it (CEcsBus::ReadReg/WriteReg, 0x40b8d0/0x40ba83).
// handle = (block << 8) | index. Returns an ECS_* result code.
class IRegisterIO {
public:
    virtual ~IRegisterIO() = default;
    virtual int ReadReg(WORD handle, int& value, int flags) = 0;
    virtual int WriteReg(WORD handle, int value, int flags) = 0;
};

// Test-pattern generator control (CSgCtrl and the VG/QD/VTG DLLs). Home users have no generator,
// so the default implementation only logs.
class IPatternGenerator {
public:
    virtual ~IPatternGenerator() = default;
    virtual void SetSignal(int signal) = 0;
    virtual void SetPattern(int pattern) = 0;
    virtual void SetColor(int color) = 0;
};

} // namespace windas
