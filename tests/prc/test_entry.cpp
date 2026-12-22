// Session 5 wave 2: CStepDlg entry points that are logic, not MFC plumbing (ctor/dtor state,
// OnButton1..5, OnOK, OnCancel, OnTimer).
#include "minitest.h"
#include "prc_fakes.h"
#include <cstdio>

using namespace prctest;

TEST(entry_ctor_dtor_set_and_clear_proc_open)
{
    Rig rig;
    CHECK_EQ(rig.g.procOpen, 0);
    {
        CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
        CHECK_EQ(rig.g.procOpen, 1);                 // 0x42d584: gUnrelatedStateFlag = 1
        CHECK(rig.g.activeRunner == &run);           // DAT_004604f8 = this
        rig.g.vars.V[5] = 77;                        // interpreter globals survive the dialog
    }
    CHECK_EQ(rig.g.procOpen, 0);                     // 0x42dd67: flag cleared
    CHECK(rig.g.activeRunner == nullptr);
    CHECK_EQ(rig.g.vars.V[5], 77);
    CProcedureRunner again(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    CHECK_EQ(rig.g.vars.V[5], 77);                   // ctor does not reset them
}

TEST(entry_onok_oncancel_ontimer_buttons)
{
    Rig rig;
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnCancel();                                  // empty in the original
    run.OnTimer(1);                                  // default handling only
    CHECK(!rig.ui.closed);
    run.OnOK();
    CHECK(rig.ui.closed);
    // OnButtonN -> OnStepButton(N): with no button ids set, every slot answers "Can't use F-X key!".
    size_t from = rig.log.ev.size();
    run.OnButton1(); run.OnButton2(); run.OnButton3(); run.OnButton4(); run.OnButton5();
    int boxes = 0;
    for (size_t i = from; i < rig.log.ev.size(); ++i)
        if (rig.log.ev[i].find("Can't use F-X key!") != std::string::npos) ++boxes;
    CHECK_EQ(boxes, 5);
}
