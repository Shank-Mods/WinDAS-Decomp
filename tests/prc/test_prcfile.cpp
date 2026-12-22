// .prc loader and message-table tests.
#include "minitest.h"
#include "prc/MsgTable.h"
#include "prc/PrcFile.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <set>

using namespace windas;
using namespace windas::prc;
namespace fs = std::filesystem;

namespace {
std::vector<std::string> AllPrcFiles() {
    std::vector<std::string> out;
    std::error_code ec;
    fs::path root = fs::path(WINDAS_ORIGINAL) / "WinDAS";
    if (!fs::exists(root, ec)) return out;
    for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        std::string ext = it->path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), [](char c) { return (char)std::tolower((unsigned char)c); });
        if (ext == ".prc") out.push_back(it->path().string());
    }
    std::sort(out.begin(), out.end());
    return out;
}

bool KnownCode(BYTE c) {
    return (c >= 0x01 && c <= 0x1f && c != 0x00) || c == STEP_END;
}
} // namespace

TEST(prc_load_all_501_files) {
    std::vector<std::string> files = AllPrcFiles();
    if (files.empty()) { std::printf("  (skipped: no %s/WinDAS)\n", WINDAS_ORIGINAL); return; }
    CHECK_EQ((int)files.size(), 501);
    int bad = 0;
    size_t longestExpr = 0;
    std::set<int> codes;
    for (const std::string& f : files) {
        CPrcFile prc;
        prc.PresetSlots();
        if (!prc.LoadPrc(f)) { ++bad; std::printf("  cannot load %s\n", f.c_str()); continue; }
        Bytes raw;
        ReadWholeFile(f, raw);
        short n = prc.Header().StepCount();
        bool ok = raw.size() % kRecordSize == 0 && prc.TrailingBytes() == 0 &&
                  prc.RecordsRead() == (int)raw.size() / kRecordSize - 1 &&
                  n >= 1 && n <= kMaxSteps && n <= prc.RecordsRead() &&
                  prc.Record(n).Code() == STEP_END;
        for (int s = 1; ok && s < n; ++s) {
            BYTE c = prc.Record(s).Code();
            codes.insert(c);
            if (!KnownCode(c) || c == STEP_END) ok = false;
            if (c == JOB_MATH) longestExpr = std::max(longestExpr, PrcMathParams::Decode(prc.Record(s)).expr.size());
        }
        if (!ok) { ++bad; std::printf("  bad layout %s\n", f.c_str()); }
    }
    CHECK_EQ(bad, 0);
    CHECK(longestExpr > 0 && longestExpr < 60);   // JobMath's char[60] is never overrun
    CHECK(codes.count(JOB_MATH) && codes.count(STEP_DCNV_ADJUST) && codes.count(STEP_POLARITY_SHOW));
}

TEST(prc_decode_cr1_19wb) {
    std::string f = std::string(WINDAS_ORIGINAL) + "/WinDAS/CR1/cr1_19wb.prc";
    CPrcFile prc;
    prc.PresetSlots();
    if (!prc.LoadPrc(f)) { std::printf("  (skipped: %s missing)\n", f.c_str()); return; }
    CHECK(prc.Header().ChassisName() == "CR1.chs");
    CHECK(prc.Header().Title() == "White Balance Adjustment");
    CHECK_EQ(prc.Header().StepCount(), 255);
    const PrcRecord& s2 = prc.Record(2);
    CHECK(s2.Name() == "Screen Size");
    CHECK_EQ(s2.Code(), STEP_ADJUST);
    CHECK_EQ(s2.Signal(), 201);
    CHECK_EQ(s2.Pattern(), 3);
    CHECK_EQ(s2.Rgb(), 3);
    PrcAdjustParams a = PrcAdjustParams::Decode(s2);
    CHECK_EQ(a.screen.msgIds[0], ('I' << 8) | 1);
    CHECK_EQ(a.screen.msgIds[5], 0xFFFF);
    CHECK_EQ(a.screen.btnIds[0], 1);
    CHECK_EQ(a.screen.btnIds[1], 2);
    CHECK_EQ(a.adjRegs[0], 0x110D);
    CHECK_EQ(a.adjRegs[3], 0x110E);
    PrcRgbJumpParams j = PrcRgbJumpParams::Decode(prc.Record(35));
    CHECK_EQ(j.regs[0], 0x1104);
    CHECK_EQ(j.regs[2], 0x1108);
    CHECK_EQ(j.jumps[0], 36);
    CHECK_EQ(j.jumps[1], 100);
    CHECK_EQ(j.jumps[2], 164);
    CHECK(PrcMathParams::Decode(prc.Record(37)).expr == "V2=(V1*10+110*127)/137");
    PrcRegVarParams w = PrcRegVarParams::Decode(prc.Record(38));
    CHECK_EQ(w.regs[0], 0x1103);
    CHECK_EQ(w.vIndex[0], 2);
    CHECK_EQ(w.regs[1], 0xFFFF);
    CHECK_EQ(PrcAblParams::Decode(prc.Record(49)).vIndex, 100);
    PrcMaxMinParams mm = PrcMaxMinParams::Decode(prc.Record(60));
    CHECK_EQ(mm.mode, 2);
    CHECK_EQ(mm.vList[0], 13);
    CHECK_EQ(mm.vList[1], 15);
}

TEST(prc_loader_short_and_preset) {
    Bytes data(0x80 * 3 + 0x10, 0);
    data[0x2A] = 3;
    data[0x80 + REC_CODE] = JOB_MATH;
    data[0x100 + REC_CODE] = JOB_READ;
    data[0x180 + 5] = 0x77;            // partial 4th record (16 bytes) still copied
    CPrcFile prc;
    prc.PresetSlots();
    prc.LoadFromBytes(data);
    CHECK_EQ(prc.RecordsRead(), 2);
    CHECK_EQ(prc.TrailingBytes(), 0x10);
    CHECK_EQ(prc.Record(1).Code(), JOB_MATH);
    CHECK_EQ(prc.Record(3).U8(5), 0x77);     // bytes of the short read
    CHECK_EQ(prc.Record(3).Code(), STEP_EMPTY); // offset 0x19 not reached by the short read
    CHECK_EQ(prc.Record(200).Code(), STEP_EMPTY);
}

TEST(msg_find_in_text) {
    std::string t =
        "#----\r\n# WINDAS_B.MSG\r\n$0:\r\n$1:Increase G2 to be visible the raster.\r\n"
        "$2:Adjust H size and V size to following\\n\r\nspec.\r\n$12: twelve\r\n#tail\r\n";
    CHECK(FindMessageInText(t, 1) == "$1:Increase G2 to be visible the raster.");
    CHECK(FindMessageInText(t, 2) == "$2:Adjust H size and V size to following\\nspec.");
    CHECK(FindMessageInText(t, 12) == "$12: twelve#tail");   // '#' lines are not special here
    CHECK(FindMessageInText(t, 0) == "$0:");
    CHECK(FindMessageInText(t, 3) == "");
    // number field is read with %d after up to 8 characters; a colon past index 9 is no header
    CHECK(FindMessageInText("$ 7:x\n", 7) == "$ 7:x");
    CHECK(FindMessageInText("$123456789:x\n", 123456789 & 0xffff) == "");
    // 0x1A ends a text-mode file
    CHECK(FindMessageInText("$1:a\x1a$2:b\n", 2) == "");
    // a match compares the low 16 bits (the original keeps the number in a short)
    CHECK(FindMessageInText("$65537:wrap\n", 1) == "$65537:wrap");
}

TEST(msg_table_files) {
    std::string dir = std::string(WINDAS_ORIGINAL) + "/WinDAS/Msg";
    std::error_code ec;
    if (!fs::exists(dir, ec)) { std::printf("  (skipped: %s missing)\n", dir.c_str()); return; }
    CMsgTable t(dir);
    CHECK(CMsgTable::FileName(0) == "windas_a.msg");
    CHECK(CMsgTable::FileName(25) == "windas_z.msg");
    CHECK(CMsgTable::FileName(26) == "");
    std::string text, path;
    CHECK(t.LoadMsg('B' - 'A', 2, text, &path));
    CHECK(text == "$2:Adjust H size and V size to following\\nspec.");
    // windas_r.MSG has an upper-case extension on disk
    CHECK(t.LoadMsg('R' - 'A', 1, text, &path));
    CHECK(!text.empty());
    // windas_x.msg does not exist: open failure
    CHECK(!t.LoadMsg('X' - 'A', 1, text, &path));
    CHECK(text.empty());
    // ids outside 'A'..'Z' (DEVIATION guard): empty, no open attempt
    CHECK(t.LoadMsg(-1, 1, text, &path));
    CHECK(text.empty());
}
