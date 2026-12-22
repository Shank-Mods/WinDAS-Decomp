// CMsgFile (Message.cpp): windas_0.msg line reader and the "$<n>:" number list, on the shipped files.
#include "minitest.h"
#include "prc/MsgFile.h"
#include <cstring>
#include <string>
#include <vector>

using namespace windas::prc;

TEST(msgfile_names_table) {
    CHECK_EQ(MsgFileNames().size(), (std::size_t)26);
    CHECK(MsgFileNames()[0] == "windas_a.msg");
    CHECK(MsgFileNames()[25] == "windas_z.msg");
}

TEST(msgfile_read_all_lines_windas_0) {
    std::vector<std::string> boxes;
    CMsgFile f(WINDAS_ORIGINAL, [&](const std::string& s) { boxes.push_back(s); });
    std::vector<std::string> lines;
    short n = f.ReadAllLines(lines);
    CHECK_EQ(n, (short)23);
    CHECK_EQ(lines.size(), (std::size_t)23);
    if (lines.size() >= 3) {
        CHECK(lines[0] == "Prep");
        CHECK(lines[1] == "Geom");
        CHECK(lines[2] == "Geom_Spec");
    }
    CHECK(boxes.empty());
}

TEST(msgfile_find_line_numbers_table_a) {
    CMsgFile f(WINDAS_ORIGINAL);
    char buf[256];
    std::memset(buf, 0x7f, sizeof buf);
    short n = f.FindLine(0, buf, sizeof buf);
    CHECK_EQ(n, (short)10);
    // 4-byte slots: "0", "1", "2" ...
    CHECK(std::strcmp(buf + 0, "0") == 0);
    CHECK(std::strcmp(buf + 4, "1") == 0);
    CHECK(std::strcmp(buf + 8, "2") == 0);
    std::vector<std::string> nums = f.MessageNumbers(0);
    CHECK_EQ(nums.size(), (std::size_t)10);
    if (!nums.empty()) CHECK(nums[0] == "0");
}

TEST(msgfile_open_errors) {
    std::vector<std::string> boxes;
    CMsgFile f("no/such/dir", [&](const std::string& s) { boxes.push_back(s); });
    std::vector<std::string> lines;
    CHECK_EQ(f.ReadAllLines(lines), (short)0);
    char buf[16];
    CHECK_EQ(f.FindLine(1, buf, sizeof buf), (short)0);
    CHECK_EQ(boxes.size(), (std::size_t)2);
    if (boxes.size() == 2) {
        CHECK(boxes[0] == "File OPEN ERR(windas_0.msg)");
        CHECK(boxes[1].find("FILE OPEN ERR(") == 0);
        CHECK(boxes[1].find("windas_b.msg)") != std::string::npos);
    }
}
