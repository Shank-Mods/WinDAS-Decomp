// Pattern-generator driver interface: one virtual per DLL import that windas.exe uses.
//
// windas.exe links TRANSDLL.DLL (Astro/Sony VG boxes, 17 imports by ordinal), QDMGEN32.dll (Quantum Data,
// 3 by ordinal) and VTG32.DLL (VG-516/530 VTG card, 5 by name). Every import is __stdcall (each export ends
// in `ret N` with N = 4 * argument count, and no caller cleans the stack). See docs/rebuild_sg.md for the
// per-function evidence. The C stubs in stubs/ implement the same functions as real DLL exports.
//
// Differences from the raw DLL ABI (all DEVIATION, for testability only):
//  - Struct arguments are passed as (pointer, size). The DLLs only get the pointer; the size is what
//    windas.exe allocates on its stack for that call, so a recording driver can dump the bytes.
//  - port_command's reply is a std::string. The real DLL copies up to 10000 bytes into the caller's buffer
//    (qdmgen32 0x100057a0: count limit 0x2710) while windas.exe passes 52-byte stack buffers.
//    ORIGINAL BUG: a long reply would overflow windas.exe's stack buffer.
#pragma once
#include "common/types.h"
#include <cstddef>
#include <string>
#include <vector>

namespace windas {

class ISgDriver {
public:
    virtual ~ISgDriver() = default;

    // ---- TRANSDLL.DLL (Astro VG). Return: windas.exe only tests the low byte, 0 = OK. ----
    virtual int VG_Open() = 0;                                                       // ord 101
    virtual int VG_Close() = 0;                                                      // ord 58
    virtual int VG_SelectDevice(int device, int panelRom) = 0;                       // ord 103
    virtual int VG_SelectSeriConfig(int baud, int dataBits, int parity, int stopBits, int port) = 0; // ord 210
    virtual int VG_SelectTransWay(int way) = 0;                                      // ord 209
    virtual int VG_ExeBufRAM() = 0;                                                  // ord 74
    virtual int VG_SetPtnSelect(int no, const void* data, std::size_t size) = 0;     // ord 125
    virtual int VG_SetPtnColorBar(int no, const void* data, std::size_t size) = 0;   // ord 117
    virtual int VG_SetPtnDot(int no, const void* data, std::size_t size) = 0;        // ord 119
    virtual int VG_SetPtnWindow(int no, const void* data, std::size_t size) = 0;     // ord 128
    virtual int VG_SetPtnGrayScale(int no, const void* data, std::size_t size) = 0;  // ord 121
    virtual int VG_SetPtnCharacter(int no, const void* data, std::size_t size) = 0;  // ord 115
    virtual int VG_SetPtnCrossHatch(int no, const void* data, std::size_t size) = 0; // ord 118
    virtual int VG_SetPtnSignOn(const BYTE* keys, int count) = 0;                    // ord 127
    virtual int VG_SetUserCharacter(int code, const void* bitmap, std::size_t size) = 0; // ord 129
    virtual int VG2_SetProgram(int no, const void* program, std::size_t size) = 0;   // ord 5
    virtual int VG2_SetExeProgram(const void* program, std::size_t size) = 0;        // ord 4

    // ---- QDMGEN32.dll (Quantum Data 801/802). port_open: 0 = OK (PCI: < 1 = OK). ----
    virtual int port_open(const char* name) = 0;                                     // ord 102
    virtual int port_close() = 0;                                                    // ord 103
    virtual int port_command(const char* cmd, std::string& reply) = 0;               // ord 110

    // ---- VTG32.DLL (VG-516/530 card). VTGFile_*: windas.exe treats 1 as failure. ----
    virtual int VTG_OpenCard(int card) = 0;          // windas.exe keeps (signed char)result; -1 = failure
    virtual int VTG_CloseCard(int card) = 0;         // windas.exe stores the result as the new card handle
    virtual short VTGFile_tim(int card, const char* path) = 0;
    virtual short VTGFile_pic(int card, const char* path) = 0;
    virtual short VTGFile_col(int card, const char* path) = 0;
};

// Driver that records every call as one text line and returns the stubs' "success" values.
// This is the default for the owner, who has no pattern generator.
class RecordingSgDriver : public ISgDriver {
public:
    std::vector<std::string> calls;   // one line per call, e.g. "VG_SetPtnDot(0, [19 00 00 00 19 00 00 00])"
    std::string qdReply;              // reply text returned by every port_command (default "")

    int VG_Open() override;
    int VG_Close() override;
    int VG_SelectDevice(int device, int panelRom) override;
    int VG_SelectSeriConfig(int baud, int dataBits, int parity, int stopBits, int port) override;
    int VG_SelectTransWay(int way) override;
    int VG_ExeBufRAM() override;
    int VG_SetPtnSelect(int no, const void* data, std::size_t size) override;
    int VG_SetPtnColorBar(int no, const void* data, std::size_t size) override;
    int VG_SetPtnDot(int no, const void* data, std::size_t size) override;
    int VG_SetPtnWindow(int no, const void* data, std::size_t size) override;
    int VG_SetPtnGrayScale(int no, const void* data, std::size_t size) override;
    int VG_SetPtnCharacter(int no, const void* data, std::size_t size) override;
    int VG_SetPtnCrossHatch(int no, const void* data, std::size_t size) override;
    int VG_SetPtnSignOn(const BYTE* keys, int count) override;
    int VG_SetUserCharacter(int code, const void* bitmap, std::size_t size) override;
    int VG2_SetProgram(int no, const void* program, std::size_t size) override;
    int VG2_SetExeProgram(const void* program, std::size_t size) override;
    int port_open(const char* name) override;
    int port_close() override;
    int port_command(const char* cmd, std::string& reply) override;
    int VTG_OpenCard(int card) override;
    int VTG_CloseCard(int card) override;
    short VTGFile_tim(int card, const char* path) override;
    short VTGFile_pic(int card, const char* path) override;
    short VTGFile_col(int card, const char* path) override;
};

// "[01 00 00 00 ...]" hex dump used by the recording driver (and handy in tests).
std::string SgHexBytes(const void* data, std::size_t size);

} // namespace windas
