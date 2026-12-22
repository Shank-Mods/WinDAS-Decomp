// CFactPresetDlg / CFactPresetSimpleDlg with real CR1 (3549, ECS2) and G1 (9186, ECS) model data.
#include "fakes.h"
using namespace dlgtest;

namespace {

Rig* Cr1() { return new Rig("3549.mdl", "CR1.chs", "CR1.std", "CR1.ec2"); }
Rig* G1() { return new Rig("9186.mdl", "G1.chs", "G1.std", "G1.bus"); }

std::vector<std::string> V(std::initializer_list<const char*> l) {
    std::vector<std::string> v;
    for (auto s : l) v.push_back(s);
    return v;
}

#define CHECK_STR(a, b) do { std::string _a = (a), _b = (b); if (_a != _b) { \
    std::printf("  FAIL %s:%d: '%s' != '%s'\n", __FILE__, __LINE__, _a.c_str(), _b.c_str()); \
    ++minitest::Failures(); } } while (0)

// CR1 monitor state used by most tests: S_SYNC 0x0504, S_H_FRE 0x0500, S_V_FRE 0x0501, UMT index 0x0505.
void SetCr1Monitor(Rig& r, int umtIndex) {
    r.io.values[0x0504] = 0x0d;    // hpol 1, vpol 0, sync bits 3 -> "Sync_G" (name has no '#')
    r.io.values[0x0500] = 315;     // 31.5 kHz
    r.io.values[0x0501] = 6000;    // 60.00 Hz
    r.io.values[0x0505] = umtIndex;
    for (int i = 0; i < 8; ++i) r.io.values[r.Handle(i)] = 100 + i;
}

} // namespace

TEST(fact_preset_cr1_open) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    CHECK(r->ok);
    SetCr1Monitor(*r, 0);
    FakeFactPresetView v(r->log);
    CFactPresetDlg dlg(r->Env(), v);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    const Log& L = r->log;
    // UI set-up before any register traffic.
    CHECK_EQ(L.Index("Font 0x03e9"), 0);
    CHECK_EQ(L.Index("Font 0x0418"), 1);
    CHECK(L.Has("Text 0x041b 'CPD-G520'"));
    CHECK(L.Has("ScrollRange 0x03ea 0..255"));
    CHECK(L.Has("ScrollRange 0x03f1 0..255"));
    // Service mode, then SG mode, UMT key, list.
    const int enter = L.Index("EnterService");
    CHECK(enter > L.Index("ScrollRange 0x03f1 0..255"));
    CHECK(L.Index("MdlEnterSgMode 0") > enter);
    CHECK(L.Index("UmtOnOffA") > L.Index("MdlEnterSgMode 0"));
    CHECK(v.st.lists[0x3e9] == V({" 1:VGA_60Hz       ", " 2:VESA_85Hz      ", " 3:GTF_85Hz       "}));
    CHECK_STR(v.st.text[0x3f3], "H_SIZE");
    CHECK_STR(v.st.text[0x401], "KEY_BAL");
    // ShowSignalInfo: four reads in the original order.
    CHECK(r->log.Regs() == V({"R 0x0504 f1", "R 0x0500 f1", "R 0x0501 f1", "R 0x0505 f1"}));
    CHECK_STR(v.st.text[0x428], "Sync_G");
    CHECK_STR(v.st.text[0x406], "-31.50[KHz]");
    CHECK_STR(v.st.text[0x407], "+60.00[Hz]");
    CHECK_STR(v.st.text[0x408], "1    ");
    CHECK_EQ(dlg.MonitorMode(), 1);
    CHECK_EQ(dlg.TimingIdx(), -1);
    CHECK_EQ(dlg.Sel(), -1);
}

TEST(fact_preset_cr1_select_edit_save_ok) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    SetCr1Monitor(*r, 0);
    FakeFactPresetView v(r->log);
    CFactPresetDlg dlg(r->Env(), v);
    dlg.OnInitDialog();
    r->log.Clear();

    // Double-click "1:VGA_60Hz".
    v.st.curSel[0x3e9] = 0;
    CHECK(dlg.OnCommand(0x3e9, kLBN_DBLCLK));
    const Log& L = r->log;
    CHECK_EQ(L.Index("BeginWait"), 0);
    CHECK(L.Has("SelectTiming 1"));
    CHECK_EQ(L.Count("Sleep 100"), 12);   // CR1 sgWait = 12 x 100 ms
    CHECK(!L.Has("DoModalManualSg"));
    CHECK(L.Index("EndWait") == (int)L.ev.size() - 1);
    // Signal info again, then the 8 slider registers (mode matches).
    std::vector<std::string> want = V({"R 0x0504 f1", "R 0x0500 f1", "R 0x0501 f1", "R 0x0505 f1"});
    for (int i = 0; i < 8; ++i) want.push_back("R " + Hex(r->Handle(i)) + " f1");
    CHECK(L.Regs() == want);
    CHECK_EQ(dlg.SelectedTiming(), 0);
    CHECK_EQ(dlg.State(), 1);
    CHECK_EQ(dlg.Sel(), 0);
    CHECK_EQ(v.st.focus, 0x3f2);
    CHECK_STR(dlg.Mark(0), "*");
    CHECK_STR(v.st.text[0x418], "*\n\n\n\n\n\n\n\n\n\n\n");
    CHECK_STR(v.st.text[0x404], "388*291 ");
    CHECK_STR(v.st.text[0x405], "1 ");
    CHECK_STR(v.st.text[0x3f2], "100  ");
    CHECK_STR(v.st.text[0x400], "107  ");
    CHECK_EQ(v.st.scrollPos[0x3eb], 101);
    CHECK_EQ(r->sgState.timingUnchanged, 0);
    CHECK_EQ(r->sgState.pattern.color, 3);

    // Scroll right on field 0: write 101 at once (flags 1).
    r->log.Clear();
    dlg.OnHScroll(kSB_LINERIGHT, 0, 0x3ea);
    CHECK(L.Regs() == V({"W 0x110d=101 f1"}));
    CHECK_EQ(dlg.Value(0), 101);
    CHECK_EQ(dlg.Modified(), 1);
    // Page left on field 2, clamped at the minimum 0.
    v.st.scrollPos[0x3ec] = 5;
    r->log.Clear();
    dlg.OnHScroll(kSB_PAGELEFT, 0, 0x3ec);
    CHECK(L.Regs() == V({"W 0x110c=0 f1"}));
    CHECK_EQ(dlg.Sel(), 2);
    // End-of-scroll is ignored.
    r->log.Clear();
    dlg.OnHScroll(kSB_ENDSCROLL, 0, 0x3ec);
    CHECK(L.ev.empty());

    // Keyboard: 'W' selects field 1, Down steps -1, Home = max, End = min.
    r->log.Clear();
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, 'W'), 1);
    CHECK_EQ(dlg.Sel(), 1);
    CHECK_EQ(v.st.focus, 0x3f4);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_DOWN);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_HOME);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_END);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_PRIOR);
    CHECK(L.Regs() == V({"W 0x110f=100 f1", "W 0x110f=255 f1", "W 0x110f=0 f1", "W 0x110f=20 f1"}));

    // Typed value + Enter.
    r->log.Clear();
    v.st.text[0x3f4] = "77";
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_RETURN);
    CHECK(L.Regs() == V({"W 0x110f=77 f1"}));
    // ORIGINAL BUG kept: a bare "0" is not written; "0    " (the dialog's own format) is.
    r->log.Clear();
    v.st.text[0x3f4] = "0";
    dlg.ApplyEditValue();
    CHECK(L.Regs().empty());
    v.st.text[0x3f4] = "0    ";
    dlg.ApplyEditValue();
    CHECK(L.Regs() == V({"W 0x110f=0 f1"}));
    // Out of range typed value is clamped.
    r->log.Clear();
    v.st.text[0x3f4] = "999";
    dlg.ApplyEditValue();
    CHECK(L.Regs() == V({"W 0x110f=255 f1"}));

    // OK with unsaved changes: prompt, yes -> User Save, then leave SG / service mode.
    r->log.Clear();
    dlg.OnOK();
    CHECK_STR(v.st.messages.back(), "Do you save previous mode ?");
    CHECK(L.Has("MsgBox Do you save previous mode ? /36"));
    want = V({"W 0x0301=0 f1"});
    for (int i = 0; i < 8; ++i) want.push_back("R " + Hex(r->Handle(i)) + " f1");
    CHECK(L.Regs() == want);
    CHECK(L.Index("MdlExitSgMode 0") > L.Index("W 0x0301=0 f1"));
    CHECK(L.Index("ExitService") > L.Index("MdlExitSgMode 0"));
    CHECK(L.Index("EndDialog 1") > L.Index("ExitService"));
    CHECK(L.Has("FlushKeys"));
    CHECK_EQ(v.st.ended, kIDOK);
    CHECK_EQ(dlg.Modified(), 0);
}

TEST(fact_preset_cr1_mode_mismatch) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    SetCr1Monitor(*r, 4);   // monitor reports mode 5
    FakeFactPresetView v(r->log);
    CFactPresetDlg dlg(r->Env(), v);
    dlg.OnInitDialog();
    v.st.text[0x3f2] = "x";
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, '1'), 1);   // digit key selects timing 1
    CHECK_STR(v.st.messages.back(), "The monitor has selected mode 5 instead of 1.");
    CHECK_EQ(dlg.TimingIdx(), -1);
    CHECK_EQ(dlg.SelectedTiming(), -1);
    CHECK_STR(v.st.text[0x3f2], "");
    // No slider register was read.
    for (auto& e : r->log.Regs()) CHECK(e != "R 0x110d f1");
}

TEST(fact_preset_cr1_restore_and_save_prompt) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    SetCr1Monitor(*r, 0);
    FakeFactPresetView v(r->log);
    CFactPresetDlg dlg(r->Env(), v);
    dlg.OnInitDialog();
    // Restore before any timing is selected does nothing.
    r->log.Clear();
    dlg.OnCommand(0x403, 0);
    CHECK(r->log.ev.empty());

    v.st.curSel[0x3e9] = 0;
    dlg.OnDblclkTiming();
    dlg.OnHScroll(kSB_LINERIGHT, 0, 0x3ea);
    r->log.Clear();
    dlg.OnCommand(0x403, 0);   // Restore (ECS2: power cycle)
    const Log& L = r->log;
    std::vector<std::string> want = V({"W 0x0303=0 f1"});
    for (int i = 0; i < 8; ++i) want.push_back("R " + Hex(r->Handle(i)) + " f1");
    CHECK(L.Regs() == want);
    const int w = L.Index("W 0x0303=0 f1");
    CHECK(L.Index("PowerOff") > w);
    CHECK(L.Index("Sleep 1000") > L.Index("PowerOff"));
    CHECK(L.Index("PowerOn") > L.Index("Sleep 1000"));
    CHECK_EQ(L.Count("Sleep 1000"), 2);
    CHECK_EQ(v.st.shown[0x433], kSW_SHOW);
    CHECK_EQ(dlg.State(), 10);
    CHECK_EQ(dlg.Modified(), 0);

    // Change, then pick another timing: "save previous mode?" -> no: nothing saved.
    dlg.OnHScroll(kSB_LINERIGHT, 0, 0x3ea);
    v.st.msgAnswers.push_back(7);   // IDNO
    v.st.curSel[0x3e9] = 1;
    r->io.values[0x0505] = 1;   // the monitor follows to mode 2
    r->log.Clear();
    dlg.OnDblclkTiming();
    CHECK(L.Has("MsgBox Do you save previous mode ? /36"));
    CHECK(!L.Has("W 0x0301=0 f1"));
    CHECK(L.Has("SelectTiming 2"));
    // Change again and answer yes: User Save before the new timing.
    dlg.OnHScroll(kSB_LINERIGHT, 0, 0x3ea);
    v.st.curSel[0x3e9] = 2;
    r->io.values[0x0505] = 2;
    r->log.Clear();
    dlg.OnDblclkTiming();
    CHECK(L.Index("W 0x0301=0 f1") >= 0);
    CHECK(L.Index("SelectTiming 3") > L.Index("W 0x0301=0 f1"));
    CHECK_EQ(v.st.shown[0x432], kSW_HIDE);   // the prompt path hides the "saved" label again
}

TEST(fact_preset_g1_keys_escape) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(G1());
    CHECK(r->ok);
    r->host.ecsType = 1;
    r->io.values[0x0806] = 1;   // UMT Index -> mode 2
    FakeFactPresetView v(r->log);
    CFactPresetDlg dlg(r->Env(), v);
    dlg.OnInitDialog();
    CHECK_EQ((int)v.st.lists[0x3e9].size(), 5);
    CHECK_STR(v.st.lists[0x3e9][1], " 2:VESA_91KHz     ");
    CHECK(r->log.Regs() == V({"R 0x0805 f1", "R 0x0801 f1", "R 0x0802 f1", "R 0x0806 f1"}));
    CHECK_STR(v.st.text[0x408], "2    ");

    // Keys other than digits/Tab/Enter/Esc/arrows are swallowed while no timing is selected.
    r->log.Clear();
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, 'Q'), 1);
    CHECK(r->log.ev.empty());
    // Numpad 2 selects timing 2.
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, 0x62), 1);
    CHECK(r->log.Has("SetCurSel 0x03e9 1"));
    CHECK(r->log.Has("SelectTiming 2"));
    CHECK_EQ(r->log.Count("Sleep 100"), 23);   // G1 sgWait
    CHECK(r->log.Has("R 0x0268 f1"));
    CHECK_STR(v.st.text[0x404], "364*291 ");
    CHECK_STR(dlg.Mark(1), "*");
    CHECK_STR(v.st.text[0x418], "\n*\n\n\n\n\n\n\n\n\n\n");

    // Restore on ECS (type 1): no power cycle.
    r->log.Clear();
    dlg.OnRestore();
    CHECK(r->log.Has("W 0x0103=0 f1"));
    CHECK(!r->log.Has("PowerOff"));

    // Esc closes without a prompt (nothing modified).
    r->log.Clear();
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_ESCAPE), 1);
    CHECK(v.st.messages.empty());
    CHECK(r->log.Has("MdlExitSgMode 0"));
    CHECK(r->log.Has("ExitService"));
    CHECK_EQ(v.st.ended, kIDOK);
}

TEST(fact_preset_link_failed_and_manual_sg) {
    if (!HaveOriginal()) return;
    {
        std::unique_ptr<Rig> r(Cr1());
        r->host.failOnEnter = true;
        FakeFactPresetView v(r->log);
        CFactPresetDlg dlg(r->Env(), v);
        CHECK_EQ(dlg.OnInitDialog(), 1);
        CHECK(r->log.Has("EnterService"));
        CHECK(!r->log.Has("MdlEnterSgMode 0"));
        CHECK(!r->log.Has("MdlExitSgMode 0"));
        CHECK(!r->log.Has("ListReset 0x03e9"));
        CHECK(r->log.Regs().empty());
        CHECK_EQ(v.st.ended, kIDOK);
    }
    {
        std::unique_ptr<Rig> r(Cr1());
        r->host.unrelated = true;   // 0x46058e set: no service enter / exit
        r->sgState.sgType = 8;      // MANUAL
        SetCr1Monitor(*r, 0);
        FakeFactPresetView v(r->log);
        CFactPresetDlg dlg(r->Env(), v);
        dlg.OnInitDialog();
        CHECK(!r->log.Has("EnterService"));
        v.st.curSel[0x3e9] = 0;
        dlg.OnDblclkTiming();
        CHECK(r->log.Index("DoModalManualSg") > r->log.Index("SelectTiming 1"));
        CHECK(r->log.Index("Sleep 100") > r->log.Index("DoModalManualSg"));
        dlg.OnOK();
        CHECK(!r->log.Has("ExitService"));
    }
}

TEST(fact_preset_tab_order) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    SetCr1Monitor(*r, 0);
    FakeFactPresetView v(r->log);
    CFactPresetDlg dlg(r->Env(), v);
    dlg.OnInitDialog();
    // No timing yet: Tab toggles between list and OK.
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
    CHECK_EQ(dlg.State(), 11);
    CHECK_EQ(v.st.focus, 1);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
    CHECK_EQ(dlg.State(), 0);
    CHECK_EQ(v.st.focus, 0x3e9);
    // Select timing 1, then walk all fields, Save, Restore, OK and back to the list.
    v.st.curSel[0x3e9] = 0;
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_RETURN);
    CHECK_EQ(dlg.SelectedTiming(), 0);
    for (int i = 1; i <= 7; ++i) {
        dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
        CHECK_EQ(dlg.Sel(), i);
        CHECK_EQ(v.st.focus, 0x3f2 + 2 * i);
    }
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
    CHECK_EQ(dlg.State(), 9);
    CHECK_EQ(v.st.focus, 0x402);
    CHECK_EQ(v.st.shown[0x432], kSW_SHOW);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
    CHECK_EQ(dlg.State(), 10);
    CHECK_EQ(v.st.focus, 0x403);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
    CHECK_EQ(dlg.State(), 11);
    CHECK_EQ(v.st.focus, 1);
    // Shift+Tab from OK goes to the Restore label static (ORIGINAL BUG kept).
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_SHIFT);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
    CHECK_EQ(dlg.State(), 10);
    CHECK_EQ(v.st.focus, 0x433);
    dlg.PreTranslateMessage(kWM_KEYUP, kVK_SHIFT);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
    CHECK_EQ(dlg.State(), 11);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
    CHECK_EQ(dlg.State(), 0);
    CHECK_EQ(v.st.focus, 0x3e9);
    // Up/Down in the list move the selection (clamped at 0).
    v.st.curSel[0x3e9] = 0;
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_UP);
    CHECK_EQ(v.st.curSel[0x3e9], 0);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_DOWN);
    CHECK_EQ(v.st.curSel[0x3e9], 1);
    // Enter in state 9 saves (User Save 0x0301).
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_SHIFT);
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);   // 0 -> 11
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);   // 11 -> 10
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);   // 10 -> 9
    CHECK_EQ(dlg.State(), 9);
    r->log.Clear();
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_RETURN);
    CHECK(r->log.Has("W 0x0301=0 f1"));
    // Alt+3 (WM_SYSKEYUP) selects timing 3.
    r->log.Clear();
    CHECK_EQ(dlg.PreTranslateMessage(kWM_SYSKEYUP, '3'), 1);
    CHECK(r->log.Has("SelectTiming 3"));
    // Other messages go to CDialog.
    CHECK_EQ(dlg.PreTranslateMessage(0x200, 0), 0);
}

TEST(fact_preset_ctlcolor_and_maps) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    FakeFactPresetView v(r->log);
    CFactPresetDlg dlg(r->Env(), v);
    CtlColorResult c = dlg.OnCtlColor(0, kCTLCOLOR_DLG);
    CHECK(c.custom && c.transparent && c.brushColor == 0xb4dcf0);
    c = dlg.OnCtlColor(0x436, kCTLCOLOR_STATIC);
    CHECK_EQ(c.brushColor, 0x6464faul);
    c = dlg.OnCtlColor(0x3ea, kCTLCOLOR_SCROLLBAR);
    CHECK(!c.custom);   // no field selected
    c = dlg.OnCtlColor(0x3e9, kCTLCOLOR_LISTBOX);
    CHECK(c.setTextColor && c.textColor == 0 && c.brushColor == 0xffffc8);
    const PresetMsgMap* m = CFactPresetDlg::GetMessageMap();
    int n = 0;
    for (const PresetMsgMapEntry* e = m->entries; e->handler; ++e) ++n;
    CHECK_EQ(n, 6);
    CHECK_EQ(m->entries[1].handler, 0x41280ful);
    CHECK_EQ((int)CFactPresetDlg::DoDataExchange().size(), 48);
    CHECK(dlg.OnChar('a', 1, 0));
}

// ---------------------------------------------------------------------------------------------
// CFactPresetSimpleDlg

TEST(fact_preset_simple_cr1) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    SetCr1Monitor(*r, 0);
    FakeFactPresetView v(r->log);
    CFactPresetSimpleDlg dlg(r->Env(), v);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    const Log& L = r->log;
    CHECK(L.Index("EnterService") > L.Index("ScrollRange 0x03f1 0..255"));
    CHECK(L.Index("MdlEnterSgMode 0") > L.Index("EnterService"));
    CHECK(!L.Has("UmtOnOffA"));
    std::vector<std::string> want;
    for (int i = 0; i < 8; ++i) want.push_back("R " + Hex(r->Handle(i)) + " f1");
    CHECK(L.Regs() == want);
    CHECK_STR(v.st.text[0x3f2], "100  ");
    CHECK_STR(v.st.text[0x3f3], "H_SIZE");

    // Scroll works without a timing selection; state 0.
    r->log.Clear();
    v.st.scrollPos[0x3ed] = 103;
    dlg.OnHScroll(kSB_PAGERIGHT, 0, 0x3ed);
    CHECK(L.Regs() == V({"W 0x110e=123 f1"}));
    CHECK_EQ(dlg.State(), 0);
    // Up arrow in state 0 steps the selected field.
    r->log.Clear();
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_UP);
    CHECK(L.Regs() == V({"W 0x110e=124 f1"}));
    // Letter keys set state 1 (ORIGINAL BUG): Up then does nothing here.
    dlg.PreTranslateMessage(kWM_KEYDOWN, 'T');
    CHECK_EQ(dlg.State(), 1);
    CHECK_EQ(dlg.Sel(), 4);
    r->log.Clear();
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_UP), 0);
    CHECK(L.Regs().empty());

    // Save / Restore buttons (no timing check in this dialog).
    r->log.Clear();
    dlg.OnCommand(0x402, 0);
    CHECK(L.Regs().front() == "W 0x0301=0 f1");
    CHECK_EQ(v.st.shown[0x432], kSW_SHOW);
    r->log.Clear();
    dlg.OnCommand(0x403, 0);
    CHECK(L.Regs().front() == "W 0x0303=0 f1");
    CHECK(L.Has("PowerOff"));

    // OK button (ID 2): prompt when modified, no SG / service exit.
    dlg.OnHScroll(kSB_LINELEFT, 0, 0x3ea);
    r->log.Clear();
    v.st.msgAnswers.push_back(7);
    dlg.OnCommand(2, 0);
    CHECK(L.Has("MsgBox Do you save previous mode ? /36"));
    CHECK(!L.Has("W 0x0301=0 f1"));
    CHECK(!L.Has("MdlExitSgMode 0"));
    CHECK(!L.Has("ExitService"));
    CHECK_EQ(v.st.ended, kIDOK);
}

TEST(fact_preset_simple_tab_escape_linkfail) {
    if (!HaveOriginal()) return;
    {
        std::unique_ptr<Rig> r(G1());
        FakeFactPresetView v(r->log);
        CFactPresetSimpleDlg dlg(r->Env(), v);
        dlg.OnInitDialog();
        dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);   // state 0, sel -1 -> default branch: ed7, sel 0
        CHECK_EQ(dlg.Sel(), 0);
        for (int i = 0; i < 7; ++i) dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
        CHECK_EQ(dlg.Sel(), 7);
        dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
        CHECK_EQ(dlg.State(), 8);
        CHECK_EQ(v.st.focus, 0x402);
        dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
        dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);
        CHECK_EQ(dlg.State(), 10);
        CHECK_EQ(v.st.focus, 2);
        // Enter on OK: CDialog::OnOK directly (no prompt even if modified).
        dlg.OnHScroll(kSB_LINERIGHT, 0, 0x3ea);
        dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_TAB);   // state 0 -> ... (scroll set state 0)
        r->log.Clear();
        dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_ESCAPE);
        CHECK(v.st.messages.empty());
        CHECK_EQ(v.st.ended, kIDOK);
    }
    {
        std::unique_ptr<Rig> r(Cr1());
        r->host.failOnEnter = true;
        FakeFactPresetView v(r->log);
        CFactPresetSimpleDlg dlg(r->Env(), v);
        dlg.OnInitDialog();
        // ORIGINAL BUG kept: the 8 registers are still read after the dialog was closed.
        CHECK(r->log.Index("EndDialog 1") >= 0);
        CHECK(r->log.Index("R 0x110d f1") > r->log.Index("EndDialog 1"));
        CHECK(!r->log.Has("MdlEnterSgMode 0"));
    }
}

// Final sweep: FactPresetSimpleDlg.cpp's own SignExtend8 copy (0x416e60) behaves like 0x413939.
TEST(fact_preset_simple_sign_extend8_copy) {
    for (int v : {0x00, 0x01, 0x7f, 0x80, 0x81, 0xff, 0x100, 0x17f, 0x180, 0x1ff, -1})
        CHECK_EQ(windas::fact_preset_simple::SignExtend8(v), windas::SignExtend8(v));
    CHECK_EQ(windas::fact_preset_simple::SignExtend8(0x80), -128);
    CHECK_EQ(windas::fact_preset_simple::SignExtend8(0xff), -1);
    CHECK_EQ(windas::fact_preset_simple::SignExtend8(0x17f), 0x17f);   // bit 7 clear: unchanged
    CHECK_EQ(windas::fact_preset_simple::SignExtend8(0x1ff), -1);      // bit 7 set: upper bits dropped
}
