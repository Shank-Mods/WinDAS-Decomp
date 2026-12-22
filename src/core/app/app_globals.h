// Program-wide state of windas.exe (the globals in .data/.bss around 0x460550..0x4607a8) and CGlobals,
// the empty helper object (vtable 0x451ff8) whose methods set and read them.
//
// The original keeps raw pointers into the document's loaded data in globals so every dialog can reach
// them: g_pEcs (0x460690), DAT_00460674 (chs block) and the derived chs table pointers set by
// SetChassisGlobals 0x43d9a0, DAT_00460660 (std block), DAT_0046067c (mdl block). They are collected in
// AppGlobals here (one instance, g_app) with the original addresses in the comments. They are set from
// the document by CWINDASView::OnInitialUpdate (0x445e2a), see SetAppGlobalsFromDoc.
#pragma once
#include "app/app_host.h"
#include "common/settings.h"
#include "data/chs_data.h"
#include "data/mdl_data.h"
#include "data/std_data.h"
#include "ecs/ecs_bus.h"
#include <cstddef>
#include <string>

namespace windas {

class CWINDASDoc;

struct AppGlobals {
    // ---- objects ----
    CWINDASDoc*  pDoc = nullptr;          // 0x4607a8 g_pDoc (set in the CWINDASDoc ctor)
    CEcsMonitor* pEcs = nullptr;          // 0x460690 g_pEcs
    int          chsIndex = 0;            // 0x46068c (CGlobals::SetChsIndex; no reader found)
    CStdData*    pStd = nullptr;          // 0x460688
    StdBlock*    stdBlock = nullptr;      // 0x460660 = pStd->GetData()
    CChsData*    pChs = nullptr;          // 0x460684
    ChsBlock*    chsBlock = nullptr;      // 0x460674 = pChs->GetData()
    ChsTimingTable* chsTiming = nullptr;  // 0x460670 = chs + 0x14
    short*       chsItems = nullptr;      // 0x46066c = chs + 0x12c (item table, indexed by byte offset / 2)
    ChsFailure*  chsFailure = nullptr;    // 0x460664 = chs + 0x2b8
    short*       chsThunkRegs = nullptr;  // 0x460668 = chs + 0x81c (the 30 CContSgPatternDlg registers)
    CMdlData*    pMdl = nullptr;          // 0x460680
    MdlBlock*    mdlBlock = nullptr;      // 0x46067c = pMdl->GetData()
    MdlTiming*   mdlTimings = nullptr;    // 0x460678 = mdl + 0x18

    // ---- strings ----
    // The two global CStrings of Service.cpp; these members are the counterpart of their VC6
    // static-init glue ($E1 init = $E2 + $E3, $E2 CString::CString, $E3 atexit($E4), $E4 ~CString):
    // Original: 0x43d7c0 (compiler-generated: $E1 _StaticInit_g_strModelName)
    // Original: 0x43d7cf (compiler-generated: $E2 _StaticCtor_g_strModelName)
    // Original: 0x43d7de (compiler-generated: $E3 _StaticAtexit_g_strModelName)
    // Original: 0x43d7f0 (compiler-generated: $E4 _StaticDtor_g_strModelName)
    std::string strModelName;             // 0x46065c g_strModelName (registry PREV_KV)
    // Original: 0x43d7ff (compiler-generated: $E1 _StaticInit_g_strMdlFile)
    // Original: 0x43d80e (compiler-generated: $E2 _StaticCtor_g_strMdlFile)
    // Original: 0x43d81d (compiler-generated: $E3 _StaticAtexit_g_strMdlFile)
    // Original: 0x43d82f (compiler-generated: $E4 _StaticDtor_g_strMdlFile)
    std::string strMdlFile;               // 0x460658 g_strMdlFile   (registry PREV_file)

    // ---- flags ----
    short bExpert = 0;                    // 0x460694 g_bExpert
    short bDebug = 0;                     // 0x460696 g_bDebug (Debug ON/OFF button in the About box)
    short bEcsLinkFailed = 0;             // 0x460698 g_bEcsLinkFailed (set by MonitorEnterService)
    short unrelatedStateFlag = 0;         // 0x46058e gUnrelatedStateFlag (0 in the doc ctor)

    // ---- preset timing scratch ----
    int  groupCount = 0;                  // 0x46054c (GetGroupCount copy in 0x40b074 / 0x40f344)
    int  nUserModes = 0;                  // 0x460550 NEXT_U_MODE read by 0x40f344 (also 0x4264ea)
    int  presetValues[5][30] = {};        // 0x45f940 [register k][mode i] read by 0x40f344
    char savedTimingName[32] = {};        // 0x45f8f8 PRE timing 7 name saved by MdlEnterSgMode 0x43f69b

    // ---- environment (rebuild only) ----
    IAppHost*      host = nullptr;        // AfxMessageBox / Sleep / GetModuleFileName
    ISettingsStore* settings = nullptr;   // CWinApp::GetProfile* / WriteProfile*

    // Item table entry at byte offset `off` (the original's *(short*)(DAT_0046066c + off)).
    short Item(int off) const;
    // A short at byte offset `off` of the chs block. DEVIATION: 0 outside the block (the original reads
    // whatever follows; only reachable with a corrupt enter/exit-service list).
    short ChsShortAt(std::size_t off) const;
};

extern AppGlobals g_app;

// Helpers for the host calls (no-ops without a host).
void AppMessageBox(const std::string& text);
void AppSleep(unsigned ms);

// The register name the original gets with CString(CEcsBus::GetRegName(g_pEcs, handle)): the REG record's
// 16-byte name field up to its NUL.
std::string AppRegName(WORD handle);

class CGlobals {
public:
    // Original: 0x43d912 CGlobals::CGlobals
    CGlobals();
    // Original: 0x43d929 CGlobals::~CGlobals
    ~CGlobals();

    // Original: 0x43d93d CGlobals::SetEcs (g_pEcs = p; SetState(0))
    void SetEcs(CEcsMonitor* p);
    // Original: 0x43d95c FUN_0043d95c (proposed CGlobals::SetChsIndex: DAT_0046068c = v; SetState(0))
    void SetChsIndex(int v);
    // Original: 0x43d97b CGlobals::SetStd
    void SetStd(CStdData* p);
    // Original: 0x43da07 CGlobals::SetMdl
    void SetMdl(CMdlData* p);
    // Original: 0x43da3b FUN_0043da3b (proposed CGlobals::GetEcs)
    CEcsMonitor* GetEcs() const;
    // Original: 0x43da4b FUN_0043da4b (proposed CGlobals::GetChsIndex)
    int GetChsIndex() const;
    // Original: 0x43da5b FUN_0043da5b (proposed CGlobals::GetStd)
    CStdData* GetStd() const;
    // Original: 0x43da6b FUN_0043da6b (proposed CGlobals::GetChs)
    CChsData* GetChs() const;
    // Original: 0x43da7b FUN_0043da7b (proposed CGlobals::GetMdl)
    CMdlData* GetMdl() const;
    // Original: 0x43da8b FUN_0043da8b (proposed CGlobals::SetState: this+4 = v)
    void SetState(int v);
    // Original: 0x43daa1 FUN_0043daa1 (proposed CGlobals::GetState: return this+4)
    int GetState() const;

private:
    int m_state = 0;   // this+4 (uninitialised in the ctor; DEVIATION: 0)
};

// ---- static tables and objects defined in Service.cpp / ModelSelDlg.cpp (wave 3) ----
// VC6 emits $E1 _StaticInit / $E2 _StaticCtor / $E3 _StaticAtexit / $E4 _StaticDtor for each global with
// a constructor (see sg/sg_names.h); the rebuild's global definitions in app_globals.cpp carry the tags.

// g_regNameStrings (NAMES.md name, guess): CString[30] at 0x4605d8, default-constructed by the eh vector
// constructor iterator. Its only users are in CFactPresetDlg (0x411b39, 0x4122cb, 0x4137c0), which put
// "*" (0x45fbf8) or "" (0x45fbfc) beside each preset timing: proposed name g_factPresetMarks.
// The rebuilt CFactPresetDlg keeps its own copy (dlgpreset/fact_preset_dlg.h m_marks).
struct RegNameStrings {
    std::string s[30];
    // Original: 0x43d8cb _StaticCtor_g_regNameStrings
    RegNameStrings();
    // Original: 0x43d8fa _StaticDtor_g_regNameStrings
    ~RegNameStrings();
};
extern RegNameStrings g_regNameStrings;   // 0x4605d8

class CModelDisplayTable;
// The static CModelDisplayTable object at 0x45fef0 (vtable 0x45193c; ModelSelDlg.cpp). Empty helper
// object, never used apart from its construction and destruction.
CModelDisplayTable& ModelDisplayTableObject();

// Original: 0x43d9a0 SetChassisGlobals
void SetChassisGlobals(CChsData* chs);

// The CGlobals part of CWINDASView::OnInitialUpdate (0x445e2a): SetEcs(doc+0x54), SetStd(doc+0x60),
// SetChassisGlobals(doc+0x5c), SetMdl(doc+0x58). (Not tagged: the rest of 0x445e2a is window layout.)
void SetAppGlobalsFromDoc(CWINDASDoc& doc);

// Back to the initial state (tests).
void ResetAppGlobals();

} // namespace windas
