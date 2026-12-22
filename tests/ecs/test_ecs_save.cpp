// Session 5 wave 2: SaveCommands / SaveTables / SaveFile round trip and the remaining accessors.
// Every shipped command file (24: *.ec2 and *.bus in original/windas/data) is loaded, saved, and must
// come back byte-identical.
#include "minitest.h"
#include "ecs/ecs_bus.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

using namespace windas;

namespace {

const std::string kData = std::string(WINDAS_ORIGINAL) + "/data/";

const char* const kCmdFiles[] = {
    "19N3P.bus", "19VC.ec2", "AiVt.ec2", "CR1.ec2", "CRV.ec2", "D1.bus", "D1Q.bus", "D98.bus",
    "D99.bus", "EL1.ec2", "F99.bus", "G1.bus", "G1W.bus", "LCD.bus", "LCDTV.ec2", "M1.ec2",
    "M1_Box.ec2", "N3.bus", "N3P.bus", "SLM1.ec2", "ST21.bus", "V3.bus", "VC.ec2", "nt1.bus",
};

std::string TempDir()
{
    const char* t = std::getenv("TEMP");
    if (!t) t = std::getenv("TMP");
    return t ? std::string(t) : std::string(".");
}

} // namespace

TEST(save_tables_round_trip_all_24_command_files)
{
    int checked = 0;
    for (const char* name : kCmdFiles) {
        Bytes orig;
        if (!ReadWholeFile(kData + name, orig)) {
            std::printf("  SKIP: %s%s not found\n", kData.c_str(), name);
            continue;
        }
        EcsSetType(name[std::string(name).size() - 1] == '2' ? 2 : 1);
        std::unique_ptr<CEcsMonitor> bus(new CEcsMonitor());
        CHECK(bus->LoadFile(kData + name) != 0);
        Bytes out;
        EcsFileWriter w(out);
        CHECK_EQ(bus->SaveTables(w), 1);
        bool same = out == orig;
        if (!same) {
            std::size_t i = 0;
            while (i < out.size() && i < orig.size() && out[i] == orig[i]) ++i;
            std::printf("  %s: differs at byte %zu (sizes %zu vs %zu)\n", name, i, out.size(), orig.size());
        }
        CHECK(same);
        ++checked;
    }
    std::printf("  %d command files round-tripped\n", checked);
}

TEST(save_file_writes_dir_backslash_name)
{
    EcsSetType(2);
    std::unique_ptr<CEcsMonitor> bus(new CEcsMonitor());
    if (!bus->LoadFile(kData + "CR1.ec2")) { std::printf("  SKIP: CR1.ec2 missing\n"); return; }
    const std::string dir = TempDir();
    bus->SetFileName(dir);                         // 0x40bd93 -> 0x40d4a5
    CHECK(bus->GetFileName() == dir);
    CHECK(bus->SaveFile("windas_ecs_save_test.ec2") != 0);
    Bytes a, b;
    CHECK(ReadWholeFile(dir + "\\windas_ecs_save_test.ec2", a));
    CHECK(ReadWholeFile(kData + "CR1.ec2", b));
    CHECK(a == b);
    std::remove((dir + "\\windas_ecs_save_test.ec2").c_str());
    // A directory that does not exist: CFile::Open fails -> 0.
    bus->SetFileName(dir + "\\no_such_dir_windas_xyz");
    CHECK_EQ(bus->SaveFile("x.ec2"), 0);
}

TEST(save_commands_header_and_empty_tables)
{
    std::unique_ptr<CEcsMonitor> bus(new CEcsMonitor());
    bus->SetCommandCount(0);
    bus->SetGroupCount(0);
    bus->SetBlockCount(0);
    bus->SetRegCount(0);
    Bytes out;
    EcsFileWriter w(out);
    bus->SaveTables(w);
    const std::string expect =
        std::string("====FOR=\0\0\0\0====", 16) + std::string("====GRP=\0\0\0\0====", 16) +
        std::string("====R_B=\0\0\0\0====", 16) + std::string("====REG=\0\0\0\0====", 16);
    CHECK(std::string(out.begin(), out.end()) == expect);
}

TEST(block_and_aux_accessors)
{
    std::unique_ptr<CEcsBus> bus(new CEcsBus());
    EcsBlock b;
    b.raw[0] = 7;
    std::snprintf(reinterpret_cast<char*>(b.raw + 1), 15, "BLK");
    bus->SetBlock(3, b);
    CHECK_EQ(bus->GetBlockRec(3).Count(), 7);
    CHECK(std::string(bus->GetBlockRec(3).Name()) == "BLK");
    CHECK_EQ(bus->GetBlock(3)->Count(), 7);
    CHECK_EQ(bus->GetBlockRec(999).Count(), 0);   // DEVIATION guard
    bus->SetBlock(-1, b);                           // ignored

    BYTE rec[0x24];
    for (int i = 0; i < 0x24; ++i) rec[i] = BYTE(i + 1);
    bus->SetAux(5, rec);
    BYTE out[0x24] = {};
    bus->GetAux(5, out);
    CHECK(std::memcmp(out, rec, 0x24) == 0);
    CHECK_EQ(bus->GetAuxPtr(5)[0x23], 0x24);
    CHECK_EQ(bus->GetAuxPtr(0x100)[0], 0);
    CHECK_EQ(bus->GetAuxCount(), 1);
    bus->SetAuxCount(9);
    CHECK_EQ(bus->GetAuxCount(), 9);
    bus->SetGroupCount(4);
    bus->SetBlockCount(5);
    bus->SetRegCount(6);
    CHECK_EQ(bus->GetGroupCount(), 4);
    CHECK_EQ(bus->GetBlockCount(), 5);
    CHECK_EQ(bus->GetRegCount(), 6);
}
