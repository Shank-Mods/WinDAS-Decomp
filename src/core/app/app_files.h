// Small file helpers of windas.exe that the data layer left out: the help-text file (CHelpTextFile,
// dashlp.txt / catshlp.txt), the mdlsel lookup-file writers (used only by the lookup editor 0x423acc),
// and the empty helper objects (vtable only) the original constructs around data-file calls.
#pragma once
#include "app/app_globals.h"
#include "data/model_db.h"
#include <string>
#include <vector>

namespace windas {

// ---- help text: <exe dir>\dashlp.txt (kind 1) or \catshlp.txt, records of 0x96 bytes ----
// Each record: short kind + char model[20] + char text[128] (e.g. 0x15 / "GDM-FW9010" / "Please execute
// FactoryPreset within Procedure."). CMainFrame's ctor 0x41cb9b loads them; OnFactPreset 0x41cf98 shows
// the text (rec+0x16) instead of the preset dialog when kind == 0x15 and model (rec+2) == g_strModelName.
constexpr int kHelpRecSize = 0x96;

struct HelpTextRecord {
    short kind;       // +0x00 0x15 = Factory Preset help (the only kind OnFactPreset tests)
    char model[20];   // +0x02
    char text[128];   // +0x16
};
static_assert(sizeof(HelpTextRecord) == kHelpRecSize, "HelpTextRecord must be 0x96 bytes");

class CHelpTextFile {
public:
    // Original: 0x4192f0 CHelpTextFile::CHelpTextFile
    CHelpTextFile();
    // Original: 0x419307 CHelpTextFile::~CHelpTextFile
    ~CHelpTextFile();
};

// Original: 0x419513 CHelpTextFile::GetCount(short kind): record count, or -1 with a message box.
short HelpText_GetCount(short kind);
// Original: 0x41931b CHelpTextFile::Read(buf, count, kind)
// DEVIATION: the original uses the throwing CFile constructor (an unhandled CFileException if the file
// vanished after GetCount); we return false.
bool HelpText_Read(HelpTextRecord* buf, short count, short kind);

// ---- mdlsel lookup writers ----
// Each opens a bare relative "mdlsel.xxx" (current directory) with CFile(name, modeWrite): the file
// must exist (else the constructor throws; DEVIATION: we return false) and is NOT truncated, so a
// shorter table leaves the old tail. Each record is nibble-encoded IN PLACE before it is written
// (ORIGINAL BUG, kept: the caller's table stays encoded afterwards).
class CMdlSelCya { public:
    // Original: 0x404330 CMdlSelCya::CMdlSelCya
    CMdlSelCya();
    // Original: 0x404347 CMdlSelCya::~CMdlSelCya
    ~CMdlSelCya();
};
class CMdlSelCmm { public:
    // Original: 0x405530 CMdlSelCmm::CMdlSelCmm
    CMdlSelCmm();
    // Original: 0x405547 CMdlSelCmm::~CMdlSelCmm
    ~CMdlSelCmm();
};
class CMdlSelCus { public:
    // Original: 0x40a020 CMdlSelCus::CMdlSelCus
    CMdlSelCus();
    // Original: 0x40a037 CMdlSelCus::~CMdlSelCus
    ~CMdlSelCus();
};
class CMdlSelMai { public:
    // Original: 0x422350 CMdlSelMai::CMdlSelMai
    CMdlSelMai();
    // Original: 0x422367 CMdlSelMai::~CMdlSelMai
    ~CMdlSelMai();
};

// Original: 0x40479a CMdlSelCya::Write(recs, count)  (mdlsel.cya, 0x0C-byte records, encode 9 bytes at +2)
bool CyaDb_Write(LookupRecord* recs, short count);
// Original: 0x40599a CMdlSelCmm::Write(recs, count)  (mdlsel.cmm)
bool CmmDb_Write(LookupRecord* recs, short count);
// Original: 0x40a48a CMdlSelCus::Write(recs, count)  (mdlsel.cus, 0x16-byte records, encode 0x13 bytes)
bool CusDb_Write(CustomerRecord* recs, short count);
// Original: 0x4227ba CMdlSelMai::Write(recs, count)  (mdlsel.mai)
bool MaiDb_Write(LookupRecord* recs, short count);

// ---- other empty helper objects (vtable only) ----
class CNibbleCodec { public:
    // Original: 0x4050c0 CNibbleCodec::CNibbleCodec
    CNibbleCodec();
    // Original: 0x4050d7 CNibbleCodec::~CNibbleCodec
    ~CNibbleCodec();
};
class CModelDb { public:
    // Original: 0x424730 CModelDb::CModelDb
    CModelDb();
    // Original: 0x424747 CModelDb::~CModelDb
    ~CModelDb();
};
class CModelDisplayTable { public:
    // Original: 0x4258a0 CModelDisplayTable::CModelDisplayTable
    CModelDisplayTable();
    // Original: 0x4258b7 CModelDisplayTable::~CModelDisplayTable
    ~CModelDisplayTable();
};
class CServiceKey { public:
    // Original: 0x42a140 CServiceKey::CServiceKey
    CServiceKey();
    // Original: 0x42a157 CServiceKey::~CServiceKey
    ~CServiceKey();
};

// Original: 0x4258cb ModelDb_FreeDisplayTable(p): if (p) free(p) (the display table DAT_0045feec)
void ModelDb_FreeDisplayTable(std::vector<ModelDisplayRow>& table);

} // namespace windas
