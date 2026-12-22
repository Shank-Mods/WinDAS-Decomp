// Final sweep: the explicit destructors of the three data holders (0x40497b, 0x41ea9b, 0x43fa1b; their
// scalar deleting destructors 0x405090, 0x4204e0, 0x43fe90 are what `delete p` runs in the original).
#include "minitest.h"
#include "data/chs_data.h"
#include "data/mdl_data.h"
#include "data/std_data.h"
#include <utility>

using namespace windas;

TEST(data_sweep_destructors_free_block_and_move_keeps_it) {
    // Heap object + delete: the original's `delete g_pChs` path (deleting dtor -> dtor -> free(block)).
    CChsData* chs = new CChsData;
    CHECK(chs->GetData() != nullptr);
    delete chs;
    CMdlData* mdl = new CMdlData;
    CHECK(mdl->GetData() != nullptr);
    delete mdl;
    CStdData* std = new CStdData;
    CHECK(std->GetData() != nullptr);
    delete std;

    // Moving hands the block over (the rebuild only; the original copies pointers around).
    CStdData a;
    a.SetCount(7);
    StdBlock* block = a.GetData();
    CStdData b(std::move(a));
    CHECK(b.GetData() == block);
    CHECK_EQ(b.GetCount(), 7);
    CMdlData m1;
    MdlBlock* mb = m1.GetData();
    CMdlData m2;
    m2 = std::move(m1);
    CHECK(m2.GetData() == mb);
    CChsData c1;
    ChsBlock* cb = c1.GetData();
    CChsData c2(std::move(c1));
    CHECK(c2.GetData() == cb);
}
