// Shared basic types for the WinDAS rebuild core.
// The core is portable C++17 (builds with MinGW g++ and MSVC). It keeps the original class
// structure and names (see NAMES.md) but uses std:: types instead of MFC. The MFC UI layer
// (src/ui, later) adapts these to CString/CFile.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace windas {

using BYTE  = std::uint8_t;
using WORD  = std::uint16_t;
using DWORD = std::uint32_t;
using Bytes = std::vector<BYTE>;

// Result codes exactly as the original returns them (docs/protocol.md "Error codes").
enum : int {
    ECS_OK            = 1,
    ECS_ERR_COMM      = 0x20000001,  // send failed / no reply
    ECS_ERR_FORMAT    = 0x20000002,  // reply mismatch or bad checksum
    ECS_ERR_TIMEOUT   = 0x20000003,  // raw receive failed / timed out
    ECS_ERR_NAK_BASE  = 0x20001000,  // + monitor error code (ECS2 0x60 reply)
};

// ECS packet format ("COM TYPE" in mdlsel.cmm): 1 = ECS (nibbles, 0xFF end), 2 = ECS2 (len byte, 8-bit sum).
enum class EcsType : int { ECS = 1, ECS2 = 2 };

// Read a whole file into memory. Returns false if it can't be opened.
bool ReadWholeFile(const std::string& path, Bytes& out);

} // namespace windas
