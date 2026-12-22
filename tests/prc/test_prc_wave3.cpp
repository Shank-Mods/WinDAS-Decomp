// Wave 3 leftovers of the prc area: the button label table and SignExtend8 (copy 3).
#include "minitest.h"
#include "prc/PrcButtonLabels.h"
#include "prc/ProcedureRunner.h"
#include <string>

using namespace windas::prc;

TEST(prc_wave3_button_labels) {
    CHECK(g_prcButtonLabels.label[0] == "NON");
    CHECK(g_prcButtonLabels.label[3] == "READJUST");
    CHECK(g_prcButtonLabels.label[4] == "FAIL_INFO");
    CHECK(g_prcButtonLabels.label[23] == "LOW");
    CHECK(CProcedureRunner::ButtonLabel(1) == "OK");
    CHECK(CProcedureRunner::ButtonLabel(21) == "NEXT");
    CHECK(CProcedureRunner::ButtonLabel(24).empty());   // rebuild guard (the original does not check)
}

TEST(prc_wave3_sign_extend8) {
    CHECK_EQ(SignExtend8(0x00u), 0u);
    CHECK_EQ(SignExtend8(0x7fu), 0x7fu);
    CHECK_EQ((int)SignExtend8(0x80u), -128);
    CHECK_EQ((int)SignExtend8(0xffu), -1);
    CHECK_EQ(SignExtend8(0x17fu), 0x17fu);          // bit 7 clear: unchanged
    CHECK_EQ((int)SignExtend8(0x1ffu), -1);         // bit 7 set: upper bits dropped
}
