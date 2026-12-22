#include "app/app_globals.h"
#include "app/app_files.h"
#include "app/windas_doc.h"
#include <cstring>

namespace windas {

AppGlobals g_app;

short AppGlobals::Item(int off) const {
    return ChsShortAt(0x12c + static_cast<std::size_t>(off));
}

short AppGlobals::ChsShortAt(std::size_t off) const {
    if (!chsBlock || off + 2 > sizeof(ChsBlock)) return 0;   // DEVIATION: see header
    short v;
    std::memcpy(&v, reinterpret_cast<const BYTE*>(chsBlock) + off, 2);
    return v;
}

void AppMessageBox(const std::string& text) {
    if (g_app.host) g_app.host->MessageBox(text);
}

void AppSleep(unsigned ms) {
    if (g_app.host) g_app.host->Sleep(ms);
}

std::string AppRegName(WORD handle) {
    if (!g_app.pEcs) return std::string();
    const char* p = g_app.pEcs->GetRegName(handle);
    if (!p) return std::string();
    // UNSURE (edge case): CString copies up to the NUL with no limit; a 16-character name would run on
    // into the command bytes. No shipped .bus/.ec2 has one; we stop at the field.
    std::size_t n = 0;
    while (n < 16 && p[n]) ++n;
    return std::string(p, n);
}

// Original: 0x43d912 CGlobals::CGlobals
CGlobals::CGlobals() {}

// Original: 0x43d929 CGlobals::~CGlobals
// Original: 0x43eb10 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CGlobals; if (flags & 1) operator delete)
CGlobals::~CGlobals() {}

// Original: 0x43d93d CGlobals::SetEcs
void CGlobals::SetEcs(CEcsMonitor* p) {
    g_app.pEcs = p;
    SetState(0);
}

// Original: 0x43d95c FUN_0043d95c
void CGlobals::SetChsIndex(int v) {
    g_app.chsIndex = v;
    SetState(0);
}

// Original: 0x43d97b CGlobals::SetStd
void CGlobals::SetStd(CStdData* p) {
    g_app.pStd = p;
    g_app.stdBlock = p ? p->GetData() : nullptr;
}

// Original: 0x43da07 CGlobals::SetMdl
void CGlobals::SetMdl(CMdlData* p) {
    g_app.pMdl = p;
    g_app.mdlBlock = p ? p->GetData() : nullptr;
    g_app.mdlTimings = g_app.mdlBlock ? g_app.mdlBlock->pre : nullptr;   // mdl + 0x18
}

// Original: 0x43da3b FUN_0043da3b
CEcsMonitor* CGlobals::GetEcs() const { return g_app.pEcs; }
// Original: 0x43da4b FUN_0043da4b
int CGlobals::GetChsIndex() const { return g_app.chsIndex; }
// Original: 0x43da5b FUN_0043da5b
CStdData* CGlobals::GetStd() const { return g_app.pStd; }
// Original: 0x43da6b FUN_0043da6b
CChsData* CGlobals::GetChs() const { return g_app.pChs; }
// Original: 0x43da7b FUN_0043da7b
CMdlData* CGlobals::GetMdl() const { return g_app.pMdl; }
// Original: 0x43da8b FUN_0043da8b
void CGlobals::SetState(int v) { m_state = v; }
// Original: 0x43daa1 FUN_0043daa1
int CGlobals::GetState() const { return m_state; }

// Original: 0x43d9a0 SetChassisGlobals
void SetChassisGlobals(CChsData* chs) {
    g_app.pChs = chs;
    ChsBlock* b = chs ? chs->GetData() : nullptr;
    g_app.chsBlock = b;
    g_app.chsTiming = b ? &b->timing : nullptr;         // +0x14
    g_app.chsItems = b ? b->items : nullptr;            // +0x12c
    g_app.chsFailure = b ? b->failure : nullptr;        // +0x2b8
    g_app.chsThunkRegs = b ? b->thunkRegs : nullptr;    // +0x81c
}

// Original: 0x43d8cb _StaticCtor_g_regNameStrings (30 empty CStrings)
RegNameStrings::RegNameStrings() {}
// Original: 0x43d8fa _StaticDtor_g_regNameStrings
RegNameStrings::~RegNameStrings() {}

// Original: 0x43d8bc _StaticInit_g_regNameStrings
// Original: 0x43d8e8 _StaticAtexit_g_regNameStrings
RegNameStrings g_regNameStrings;

namespace {
// $E2 0x422a25 calls CModelDisplayTable::CModelDisplayTable (0x4258a0) on 0x45fef0 and $E4 0x422a46 its
// destructor (0x4258b7); the definition below is the counterpart of all four functions.
// Original: 0x422a16 _StaticInit_g_modelDisplayTable
// Original: 0x422a25 _StaticCtor_g_modelDisplayTable
// Original: 0x422a34 _StaticAtexit_g_modelDisplayTable
// Original: 0x422a46 _StaticDtor_g_modelDisplayTable
CModelDisplayTable g_modelDisplayTableObj;
} // namespace

CModelDisplayTable& ModelDisplayTableObject() { return g_modelDisplayTableObj; }

void SetAppGlobalsFromDoc(CWINDASDoc& doc) {
    CGlobals g;
    g.SetEcs(doc.Ecs());
    g.SetStd(doc.Std());
    SetChassisGlobals(doc.Chs());
    g.SetMdl(doc.Mdl());
}

void ResetAppGlobals() {
    IAppHost* host = g_app.host;
    ISettingsStore* settings = g_app.settings;
    g_app = AppGlobals();
    g_app.host = host;
    g_app.settings = settings;
}

} // namespace windas
