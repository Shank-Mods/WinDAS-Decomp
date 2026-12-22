// Wave 3 leftovers of the data area. (FindServiceKeyFile2 0x42a2d3 is the second loop of
// FindServiceKeyFile; tests/data/test_data.cpp service_key_* already walk it.)
#include "minitest.h"
#include "data/model_names.h"
#include <string>

using namespace windas;

TEST(data_wave3_unused_model_names) {
    CHECK(g_unusedModelNames.name[0] == "CPD-G200(U/C)  D99     Ver1.0  SONY ");
    CHECK(g_unusedModelNames.name[2] == "CPD-G500       G1      Ver1.0  SONY ");
    CHECK(g_unusedModelNames.name[4] == "END");
    CHECK(g_unusedModelNames.name[6] == "OEM-MODEL      D99     Ver1.0  OEM  ");
    CHECK(g_unusedModelNames.name[7] == "END");
    for (int i : {0, 1, 2, 3, 5, 6}) CHECK_EQ(g_unusedModelNames.name[i].size(), (size_t)36);
}
