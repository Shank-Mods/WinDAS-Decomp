// RecordingSgDriver: logs each generator-DLL call and returns success (same values as stubs/).
#include "sg/sg_driver.h"
#include <cstdio>

namespace windas {

std::string SgHexBytes(const void* data, std::size_t size) {
    std::string s = "[";
    const BYTE* p = static_cast<const BYTE*>(data);
    char b[4];
    for (std::size_t i = 0; i < size; ++i) {
        std::snprintf(b, sizeof b, i ? " %02X" : "%02X", p ? p[i] : 0);
        s += b;
    }
    return s + "]";
}

namespace {
std::string Fmt(const char* f, int a) { char b[96]; std::snprintf(b, sizeof b, f, a); return b; }
std::string Fmt2(const char* f, int a, int b2) { char b[96]; std::snprintf(b, sizeof b, f, a, b2); return b; }
std::string Ptn(const char* name, int no, const void* d, std::size_t n) {
    return std::string(name) + "(" + std::to_string(no) + ", " + SgHexBytes(d, n) + ")";
}
} // namespace

int RecordingSgDriver::VG_Open() { calls.push_back("VG_Open()"); return 0; }
int RecordingSgDriver::VG_Close() { calls.push_back("VG_Close()"); return 0; }
int RecordingSgDriver::VG_SelectDevice(int d, int r) { calls.push_back(Fmt2("VG_SelectDevice(%d, %d)", d, r)); return 0; }
int RecordingSgDriver::VG_SelectSeriConfig(int baud, int bits, int par, int stop, int port) {
    char b[128];
    std::snprintf(b, sizeof b, "VG_SelectSeriConfig(%d, %d, %d, %d, %d)", baud, bits, par, stop, port);
    calls.push_back(b);
    return 0;
}
int RecordingSgDriver::VG_SelectTransWay(int w) { calls.push_back(Fmt("VG_SelectTransWay(%d)", w)); return 0; }
int RecordingSgDriver::VG_ExeBufRAM() { calls.push_back("VG_ExeBufRAM()"); return 0; }
int RecordingSgDriver::VG_SetPtnSelect(int no, const void* d, std::size_t n) { calls.push_back(Ptn("VG_SetPtnSelect", no, d, n)); return 0; }
int RecordingSgDriver::VG_SetPtnColorBar(int no, const void* d, std::size_t n) { calls.push_back(Ptn("VG_SetPtnColorBar", no, d, n)); return 0; }
int RecordingSgDriver::VG_SetPtnDot(int no, const void* d, std::size_t n) { calls.push_back(Ptn("VG_SetPtnDot", no, d, n)); return 0; }
int RecordingSgDriver::VG_SetPtnWindow(int no, const void* d, std::size_t n) { calls.push_back(Ptn("VG_SetPtnWindow", no, d, n)); return 0; }
int RecordingSgDriver::VG_SetPtnGrayScale(int no, const void* d, std::size_t n) { calls.push_back(Ptn("VG_SetPtnGrayScale", no, d, n)); return 0; }
int RecordingSgDriver::VG_SetPtnCharacter(int no, const void* d, std::size_t n) { calls.push_back(Ptn("VG_SetPtnCharacter", no, d, n)); return 0; }
int RecordingSgDriver::VG_SetPtnCrossHatch(int no, const void* d, std::size_t n) { calls.push_back(Ptn("VG_SetPtnCrossHatch", no, d, n)); return 0; }
int RecordingSgDriver::VG_SetPtnSignOn(const BYTE* keys, int count) {
    calls.push_back("VG_SetPtnSignOn(" + SgHexBytes(keys, count < 0 ? 0 : (std::size_t)count) + ", " + std::to_string(count) + ")");
    return 0;
}
int RecordingSgDriver::VG_SetUserCharacter(int code, const void* d, std::size_t n) { calls.push_back(Ptn("VG_SetUserCharacter", code, d, n)); return 0; }
int RecordingSgDriver::VG2_SetProgram(int no, const void* d, std::size_t n) { calls.push_back(Ptn("VG2_SetProgram", no, d, n)); return 0; }
int RecordingSgDriver::VG2_SetExeProgram(const void* d, std::size_t n) { calls.push_back("VG2_SetExeProgram(" + SgHexBytes(d, n) + ")"); return 0; }
int RecordingSgDriver::port_open(const char* name) { calls.push_back(std::string("port_open(\"") + (name ? name : "") + "\")"); return 0; }
int RecordingSgDriver::port_close() { calls.push_back("port_close()"); return 0; }
int RecordingSgDriver::port_command(const char* cmd, std::string& reply) {
    calls.push_back(std::string("port_command(\"") + (cmd ? cmd : "") + "\")");
    reply = qdReply;
    return 0;
}
int RecordingSgDriver::VTG_OpenCard(int card) { calls.push_back(Fmt("VTG_OpenCard(%d)", card)); return card; }
int RecordingSgDriver::VTG_CloseCard(int card) { calls.push_back(Fmt("VTG_CloseCard(%d)", card)); return card; }
short RecordingSgDriver::VTGFile_tim(int card, const char* p) { calls.push_back(Fmt("VTGFile_tim(%d, \"", card) + (p ? p : "") + "\")"); return 0; }
short RecordingSgDriver::VTGFile_pic(int card, const char* p) { calls.push_back(Fmt("VTGFile_pic(%d, \"", card) + (p ? p : "") + "\")"); return 0; }
short RecordingSgDriver::VTGFile_col(int card, const char* p) { calls.push_back(Fmt("VTGFile_col(%d, \"", card) + (p ? p : "") + "\")"); return 0; }

} // namespace windas
