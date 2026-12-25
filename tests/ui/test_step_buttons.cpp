// The F1..F5 buttons of the real MFC procedure window (src/ui/StepDlg.cpp), driven by the real
// CProcedureRunner with fake registers. Runs on its own invisible desktop; opens no port.
// Build and run: powershell -ExecutionPolicy Bypass -File tests\ui\run.ps1
#include "stdafx.h"
#include "WINDAS.h"
#include "dialogs.h"
#include "../prc/prc_fakes.h"
#include "minitest.h"
#include <memory>
#define private public      // the test reaches into CStepDlg; everything else is included above
#include "StepDlg.h"
#undef private

using namespace prctest;

namespace {

struct Window {
    Rig rig;
    CStepDlg dlg;
    Window() { CHECK(dlg.Create(CStepDlg::IDD, nullptr) != 0); }
    ~Window() { if (dlg.m_hWnd) dlg.DestroyWindow(); }
    void Start(PrcBuilder& pb) {
        dlg.m_runner.reset(new CProcedureRunner(rig.regs, rig.pg, rig.host, dlg, rig.msgs, rig.g, rig.chs));
        dlg.m_runner->OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    }
    static std::string Shown(CWnd& w) {
        if (!(w.GetStyle() & WS_VISIBLE)) return "-";
        CString s;
        w.GetWindowText(s);
        return std::string((LPCSTR)s);
    }
    std::string Buttons() {
        std::string r;
        for (int i = 0; i < 5; ++i) r += (i ? "|" : "") + Shown(*dlg.m_btn[i]);
        return r;
    }
    std::string Labels() {
        std::string r;
        for (int i = 0; i < 5; ++i) r += (i ? "|" : "") + Shown(*dlg.m_jump[i]);
        return r;
    }
    void Click(int f) { dlg.SendMessage(WM_COMMAND, (WPARAM)(0x80 + f) /* BN_CLICKED = 0 */, (LPARAM)dlg.m_btn[f - 1]->m_hWnd); }
};

void Expect(const std::string& got, const char* want) {
    if (got != want) std::printf("  shown \"%s\", expected \"%s\"\n", got.c_str(), want);
    CHECK(got == want);
}

} // namespace

TEST(step_window_button_labels) {
    Window w;
    PrcBuilder pb;
    pb.Screen(pb.Add(STEP_MESSAGE), {}, {1, 2}, {});
    pb.Screen(pb.Add(STEP_MESSAGE), {}, {5, 6, 2}, {3, 4});
    pb.Screen(pb.Add(STEP_MESSAGE), {}, {1}, {});
    pb.Screen(pb.Add(STEP_MESSAGE), {}, {1, 3, 6, 7, 2}, {});
    w.Start(pb);
    Expect(w.Buttons(), "OK|CANCEL|-|-|-");
    Expect(w.Labels(), "-|-|-|-|-");
    w.Click(1);                                     // OK: next step
    CHECK_EQ(w.rig.g.cur, 2);
    Expect(w.Buttons(), "TEST|BYPASS|CANCEL|-|-");
    w.Click(1);                                     // TEST: jump to 3
    CHECK_EQ(w.rig.g.cur, 3);
    Expect(w.Buttons(), "OK|-|-|-|-");
    w.Click(1);
    Expect(w.Buttons(), "OK|READJUST|BYPASS|CONTINUE|CANCEL");
}

TEST(step_window_debug_jump_labels) {
    Window w;
    w.rig.chs.debug = true;
    PrcBuilder pb;
    pb.Screen(pb.Add(STEP_MESSAGE), {}, {1, 2}, {});
    w.Start(pb);
    Expect(w.Buttons(), "OK|CANCEL|-|-|-");
    Expect(w.Labels(), "2    |0    |-|-|-");
}

int main() {
    HDESK desk = ::CreateDesktopA("windas_ui_test", nullptr, nullptr, 0, GENERIC_ALL, nullptr);
    if (!desk || !::SetThreadDesktop(desk)) { std::printf("no test desktop\n"); return 2; }
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0)) return 2;
    AfxEnableControlContainer();
    int bad = 0;
    for (const minitest::Case& c : minitest::Registry()) {
        const int before = minitest::Failures();
        c.fn();
        const bool ok = minitest::Failures() == before;
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", c.name);
        if (!ok) ++bad;
    }
    std::fflush(stdout);
    ::ExitProcess(bad ? 1 : 0);
}
