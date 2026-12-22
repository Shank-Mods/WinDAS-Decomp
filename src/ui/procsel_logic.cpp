#include "procsel_logic.h"
#include "core_inc.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>

short g_procMode = 0;
// static-init glue of g_strPrcDir ($E1 init = $E2 + $E3, $E2 CString::CString (0x460650), $E3 atexit($E4), $E4 CString::~CString):
// Original: 0x43d87d (compiler-generated: $E1 _StaticInit_g_strPrcDir)
// Original: 0x43d88c (compiler-generated: $E2 _StaticCtor_g_strPrcDir)
// Original: 0x43d89b (compiler-generated: $E3 _StaticAtexit_g_strPrcDir)
// Original: 0x43d8ad (compiler-generated: $E4 _StaticDtor_g_strPrcDir)
std::string g_strPrcDir;
// static-init glue of g_strPrcPath ($E1 init = $E2 + $E3, $E2 CString::CString (0x460654), $E3 atexit($E4), $E4 CString::~CString):
// Original: 0x43d83e (compiler-generated: $E1 _StaticInit_g_strPrcPath)
// Original: 0x43d84d (compiler-generated: $E2 _StaticCtor_g_strPrcPath)
// Original: 0x43d85c (compiler-generated: $E3 _StaticAtexit_g_strPrcPath)
// Original: 0x43d86e (compiler-generated: $E4 _StaticDtor_g_strPrcPath)
std::string g_strPrcPath;

namespace {

std::string Fmt(const char* fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    return buf;
}

std::string Right8(const std::string& s) { return s.size() <= 8 ? s : s.substr(s.size() - 8); }

bool IsDcnv(const std::string& path) { return Right8(path) == "dcnv.PRC"; }

const char* const kSep = "----------------------------------------------";

} // namespace

std::string CProcSelLogic::Name(int i) const {
    const windas::MdlBlock* m = windas::g_app.mdlBlock;
    if (!m) return std::string();
    if (g_procMode == 1) return windas::FieldString(m->prc[i], 16);
    return windas::FieldString(m->tup[i], 16);
}

int CProcSelLogic::Count() const {
    const windas::MdlBlock* m = windas::g_app.mdlBlock;
    if (!m) return 0;
    // DEVIATION: capped at the table sizes (30 procedures / 5 touch-ups); the original trusts the file.
    if (g_procMode == 1) return m->nPrc < 0 ? 0 : (m->nPrc > 30 ? 30 : m->nPrc);
    return m->nTup < 0 ? 0 : (m->nTup > 5 ? 5 : m->nTup);
}

// The 0x80-byte .PRC header; the title is the string at +0x0c, shown as "%-30s".
bool CProcSelLogic::ReadTitle(const std::string& path, std::string& title) const {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
    char hdr[0x81] = {};
    const size_t got = std::fread(hdr, 1, 0x80, f);
    std::fclose(f);
    (void)got;   // UNSURE: a short file is not checked by the original either (CFile::Read result unused)
    title = Fmt("%-30s", hdr + 0x0c);
    return true;
}

void CProcSelLogic::SetIndex(int row, int value) {
    // DEVIATION: the original's tables (0x45ff20 / 0x45ffac) are written without a bound; with 30
    // procedures plus 4 separator rows the list needs 35 entries, which is what is reserved here.
    if (row >= 0 && row < kSlots) index[row] = value;
}

// Original: 0x42abbe CProcSelDlg::OnInitDialog
void CProcSelLogic::OnInitDialog(const std::string& exeDir) {
    for (int i = 0; i < kSlots; ++i) { index[i] = -1; status[i] = 0; }
    // The original: Left(GetModuleFileName, len - 10) + "WINDAS\\" + chassis name, i.e. it assumes the
    // exe is called "windas.exe" (10 characters). DEVIATION: we use the exe's folder whatever its name.
    const windas::ChsBlock* chs = windas::g_app.chsBlock;
    g_strPrcDir = exeDir + "\\WINDAS\\" + (chs ? windas::FieldString(chs->name, 16) : std::string());

    windas::MonitorEnterService();
    if (windas::g_app.bEcsLinkFailed != 0) {
        m_view.Cancel();
        return;
    }
    m_view.ResetContent();

    std::string title;
    if (g_procMode == 1) {
        for (int i = 0; i < Count(); ++i) {
            const std::string name = Fmt("%s", Name(i).c_str());
            g_strPrcPath = g_strPrcDir + "\\" + name + ".PRC";
            if (ReadTitle(g_strPrcPath, title)) {
                m_view.AddLine(Fmt("%2d:%-12s:", i + 1, name.c_str()) + title);
                status[i] = 0;
            } else {
                m_view.MessageBox(Fmt("%s file is not opend.\n\n Please check file and directory!",
                                      g_strPrcPath.c_str()));
                m_view.AddLine(Fmt("%2d: [ %s.prc file is nothing ! ]", i + 1, name.c_str()));
                status[i] = -1;
            }
            SetIndex(i, i);
        }
        m_view.SetCurSel(0);
    } else if (g_procMode == 2 || g_procMode == 3) {
        const bool dcnv = g_procMode == 3;
        if (Count() == 0) {
            m_view.AddLine(" [ Touch up procedure is nothing ! ]");
        }
        int k = dcnv ? 0 : -1;
        for (int i = 0; i < Count(); ++i) {
            const std::string name = Fmt("%s", Name(i).c_str());
            const std::string path = g_strPrcDir + "\\" + name + ".PRC";
            if (IsDcnv(path) != dcnv) continue;
            if (!dcnv) ++k;
            g_strPrcPath = path;
            if (ReadTitle(g_strPrcPath, title)) {
                m_view.AddLine(Fmt("%2d:%-12s:", k + 1, name.c_str()) + title);
                if (k >= 0 && k < kSlots) status[k] = 0;
            } else {
                m_view.MessageBox(Fmt("%s.prc file is not opend.\n\n Please check file and directory!",
                                      g_strPrcPath.c_str()));
                m_view.AddLine(Fmt("%2d: [ %s.prc file is nothing ! ]", i + 1, name.c_str()));
                if (k >= 0 && k < kSlots) status[k] = -1;
            }
            SetIndex(k, i);
            if (dcnv) break;
        }
        m_view.SetCurSel(0);
    } else {
        m_view.MessageBox("PRC_index is not selected !");
    }
}

// Original: 0x42b8f2 CProcSelDlg::RunSelectedProcedure
void CProcSelLogic::RunSelectedProcedure() {
    const int sel = m_view.GetCurSel();
    if (sel < 0 || sel >= kSlots) return;   // DEVIATION: the original indexes the table with LB_ERR (-1)
    const int idx = index[sel];
    if (idx == -1) return;
    m_view.BeginWaitCursor();
    std::string title;

    if (g_procMode == 1) {
        g_strPrcPath = g_strPrcDir + "\\" + Fmt("%s", Name(idx).c_str()) + ".PRC";
        m_view.RunStepDialog();
        status[idx] = 1;
        m_view.ResetContent();
        int n = 0;
        for (int i = 0; i < Count(); ++i) {
            if (status[i] == 1) continue;
            const std::string name = Fmt("%s", Name(i).c_str());
            g_strPrcPath = g_strPrcDir + "\\" + name + ".PRC";
            if (ReadTitle(g_strPrcPath, title))
                m_view.AddLine(Fmt("%2d:%-12s:", i + 1, name.c_str()) + title);
            else
                m_view.AddLine(Fmt("%2d: [ %s.prc file is nothing ! ]", i + 1, name.c_str()));
            SetIndex(n++, i);
        }
        SetIndex(n++, -1); m_view.AddLine("");
        SetIndex(n++, -1); m_view.AddLine(kSep);
        SetIndex(n++, -1); m_view.AddLine("              Adjusted procedure              ");
        SetIndex(n++, -1); m_view.AddLine(kSep);
        for (int i = 0; i < Count(); ++i) {
            if (status[i] != 1) continue;
            const std::string name = Fmt("%s", Name(i).c_str());
            g_strPrcPath = g_strPrcDir + "\\" + name + ".PRC";
            if (ReadTitle(g_strPrcPath, title))
                m_view.AddLine(Fmt("%2d:%-12s:", i + 1, name.c_str()) + title);
            SetIndex(n++, i);   // even when the file does not open (no line added: rows shift)
        }
        m_view.SetCurSel(0);
    } else if (g_procMode == 2 || g_procMode == 3) {
        const bool dcnv = g_procMode == 3;
        g_strPrcPath = g_strPrcDir + "\\" + Fmt("%s", Name(idx).c_str()) + ".PRC";
        m_view.RunStepDialog();
        status[idx] = 1;
        m_view.ResetContent();
        int n = 0;
        // The status test comes first (0x42c2c7 touch up, 0x42ca94 DCnv); only an entry that passes it
        // builds g_strPrcPath and is tested against "dcnv.PRC" (operator!= for touch up, operator== for
        // DCnv). DCnv stops at the first entry that passes both, so with two dcnv files the second is
        // listed once the first is adjusted.
        for (int i = 0; i < Count(); ++i) {
            if (status[i] == 1) continue;
            const std::string name = Fmt("%s", Name(i).c_str());
            g_strPrcPath = g_strPrcDir + "\\" + name + ".PRC";
            if (IsDcnv(g_strPrcPath) != dcnv) continue;
            // Rows are numbered i + 1 here in both modes (0x42c49f / 0x42c543); the DCnv title row uses
            // the counter that is fixed at 1 (0x42ca59, 0x42cc66), its "nothing" row i + 1 (0x42cd0e).
            if (ReadTitle(g_strPrcPath, title))
                m_view.AddLine(Fmt("%2d:%-12s:", dcnv ? 1 : i + 1, name.c_str()) + title);
            else
                m_view.AddLine(Fmt("%2d: [ %s.prc file is nothing ! ]", i + 1, name.c_str()));
            SetIndex(n++, i);
            if (dcnv) break;
        }
        SetIndex(n++, -1); m_view.AddLine("");
        SetIndex(n++, -1); m_view.AddLine(kSep);
        SetIndex(n++, -1);
        m_view.AddLine(dcnv ? "             Adjusted DCnv                "
                            : "             Adjusted touch up                ");
        SetIndex(n++, -1); m_view.AddLine(kSep);
        // Same order as above (0x42c6a5 touch up, 0x42ce72 DCnv): status == 1 first, then the name test.
        for (int i = 0; i < Count(); ++i) {
            if (status[i] != 1) continue;
            const std::string name = Fmt("%s", Name(i).c_str());
            g_strPrcPath = g_strPrcDir + "\\" + name + ".PRC";
            if (IsDcnv(g_strPrcPath) != dcnv) continue;
            // Touch up: i + 1 (0x42c876); DCnv: the counter fixed at 1 (0x42d043).
            const int no = dcnv ? 1 : i + 1;
            if (ReadTitle(g_strPrcPath, title))
                m_view.AddLine(Fmt("%2d:%-12s:", no, name.c_str()) + title);
            SetIndex(n++, i);   // even when the file does not open (no line added: rows shift)
            if (dcnv) break;
        }
        m_view.SetCurSel(0);
    } else {
        m_view.MessageBox("PRC_index is not selected !");
    }
    m_view.EndWaitCursor();
}

// Original: 0x42d197 CProcSelDlg::OnOK
void CProcSelLogic::OnOK() {
    if (m_view.GetCurSel() != -1) RunSelectedProcedure();
}

// Original: 0x42d1bc CProcSelDlg::OnCancel (first part)
void CProcSelLogic::OnCancelExitService() {
    if (windas::g_app.bEcsLinkFailed == 0) windas::MonitorExitService();
}
