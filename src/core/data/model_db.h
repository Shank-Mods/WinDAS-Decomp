// The model selector database: mdlsel.ins (or mdlsel.sel with a service key) plus the id -> text
// lookup files mdlsel.cya / .cus / .cmm / .mai. See docs/notes_models.md section 1 and
// docs/rebuild_data.md.
//
// All functions take the program folder explicitly (the original uses GetModuleFileName's folder).
#pragma once
#include "common/types.h"
#include <functional>
#include <string>
#include <vector>

namespace windas {

// ---------------------------------------------------------------------------
// Text obfuscation: every byte has its nibbles swapped.

// Original: 0x4051cc NibbleSwapDecode
void NibbleSwapDecode(char* s, short n);
// Original: 0x4050eb NibbleSwapEncode
void NibbleSwapEncode(char* s, short n);

// ---------------------------------------------------------------------------
// Record layouts (on disk and in memory they are the same bytes).

// mdlsel.ins / mdlsel.sel record, 0x80 bytes. String fields are nibble-swapped on disk; after
// ModelDb_DecodeRecord they are plain NUL-terminated text (bytes after the NUL are stale junk).
struct ModelRecord {
    char  name[0x14];     // 0x00 product name, e.g. "CPD-G520"            (decode length 0x13)
    short cya;            // 0x14 chassis family id -> mdlsel.cya
    char  mdlFile[10];    // 0x16 .mdl base name, e.g. "3549"              (decode length 9)
    char  catsProc[10];   // 0x20 "CATS PROC" column, e.g. "3549"          (decode length 9)
    short cus;            // 0x2a customer id -> mdlsel.cus
    short comType;        // 0x2c COM type -> mdlsel.cmm; 1 = ECS, 2 = ECS2 (goes to EcsSetType)
    short mai;            // 0x2e version id -> mdlsel.mai
    char  desc[0x50];     // 0x30 description                              (decode length 0x27)

    std::string Name() const;
    std::string MdlFile() const;
    std::string CatsProc() const;
    std::string Desc() const;
};
static_assert(sizeof(ModelRecord) == 0x80, "ModelRecord must be 0x80 bytes");

// mdlsel.cya / .cmm / .mai record, 0x0C bytes (decode length 9).
struct LookupRecord {
    short id;
    char  text[10];
    std::string Text() const;
};
static_assert(sizeof(LookupRecord) == 0x0C, "LookupRecord must be 0x0C bytes");

// mdlsel.cus record, 0x16 bytes (decode length 0x13).
struct CustomerRecord {
    short id;
    char  text[20];
    std::string Text() const;
};
static_assert(sizeof(CustomerRecord) == 0x16, "CustomerRecord must be 0x16 bytes");

// One row of the display table DAT_0045feec (0xAA bytes), built by ModelDb_BuildDisplayTable.
struct ModelDisplayRow {
    char name[0x14];      // 0x00
    char chassis[10];     // 0x14 mdlsel.cya text
    char mdlFile[10];     // 0x1e
    char catsProc[10];    // 0x28
    char customer[0x14];  // 0x32 mdlsel.cus text
    char comType[10];     // 0x46 mdlsel.cmm text
    char version[10];     // 0x50 mdlsel.mai text
    char desc[0x50];      // 0x5a (strncpy 0x27)
};
static_assert(sizeof(ModelDisplayRow) == 0xAA, "ModelDisplayRow must be 0xAA bytes");

// ---------------------------------------------------------------------------
// Service key: X:\windows\system\srvkey.key on a fixed drive switches the DB to mdlsel.sel.
// Every OS call FindServiceKeyFile makes goes through this struct so tests never touch real drives.
struct ServiceKeyEnv {
    // GetLogicalDriveStringsA(0xff, buf): the buffer contents ("C:\\\0D:\\\0\0"). Empty = call returned 0.
    std::function<std::string()> logicalDriveStrings;
    // GetDriveTypeA(root), e.g. "C:\\". 3 = DRIVE_FIXED.
    std::function<unsigned(const std::string& root)> driveType;
    // CFileFind::FindFile(path) == 1.
    std::function<bool(const std::string& path)> findFile;
    // CFile(path, modeRead) + Read. Return false where the CFile constructor would throw.
    std::function<bool(const std::string& path, Bytes& data)> readFile;
};
// The real thing (Win32 calls). Off Windows it reports no drives.
ServiceKeyEnv DefaultServiceKeyEnv();
// No drives at all: FindServiceKeyFile always returns -1 (the shipped situation: no srvkey.key).
ServiceKeyEnv NoServiceKeyEnv();

// Original: 0x42a16b FindServiceKeyFile
// Returns 1 if a key file was found (out5 gets its 5 bytes, first 4 nibble-decoded + NUL), else -1.
short FindServiceKeyFile(char* out5, const ServiceKeyEnv& env);

struct ModelDbContext {
    std::string exeDir;   // folder holding mdlsel.* (the exe folder in the original)
    ServiceKeyEnv keyEnv = DefaultServiceKeyEnv();
};

// Original: 0x42475b ModelDb_GetCount
short ModelDb_GetCount(const ModelDbContext& ctx);
// Original: 0x424a68 ModelDb_Read
short ModelDb_Read(const ModelDbContext& ctx, ModelRecord* recs, short count);
// Original: 0x424da8 ModelDb_Write (no callers in the original)
short ModelDb_Write(const ModelDbContext& ctx, ModelRecord* recs, short count, short master);
// The four NibbleSwapDecode calls on each record (CModelSelDlg::CModelSelDlg 0x422a55, also 0x4258eb).
void ModelDb_DecodeRecord(ModelRecord& rec);

// Lookup files. GetCount returns file length / record size, or -1 if the file can't be opened.
// Read fills `count` records and decodes their text; false if the file can't be opened.
// Original: 0x40435b CyaDb_GetCount / 0x40453d CyaDb_Read   (mdlsel.cya, "CHASSIS")
short CyaDb_GetCount(const std::string& exeDir);
bool  CyaDb_Read(const std::string& exeDir, LookupRecord* recs, short count);
// Original: 0x40a04b CusDb_GetCount / 0x40a22d CusDb_Read   (mdlsel.cus, "CUSTOMER")
short CusDb_GetCount(const std::string& exeDir);
bool  CusDb_Read(const std::string& exeDir, CustomerRecord* recs, short count);
// Original: 0x40555b CmmDb_GetCount / 0x40573d CmmDb_Read   (mdlsel.cmm, "COMTYPE")
short CmmDb_GetCount(const std::string& exeDir);
bool  CmmDb_Read(const std::string& exeDir, LookupRecord* recs, short count);
// Original: 0x42237b MaiDb_GetCount / 0x42255d MaiDb_Read   (mdlsel.mai, "MiconVer")
short MaiDb_GetCount(const std::string& exeDir);
bool  MaiDb_Read(const std::string& exeDir, LookupRecord* recs, short count);

// Original: 0x4258eb ModelDb_BuildDisplayTable
// Returns the row count, or -1. `out` is resized to the record count before the read, as the original
// allocates the table before reading.
short ModelDb_BuildDisplayTable(const ModelDbContext& ctx, std::vector<ModelDisplayRow>& out);

// ---------------------------------------------------------------------------
// Rebuild helpers (not in the original as separate functions).

// GetCount + Read + DecodeRecord, the way CModelSelDlg::CModelSelDlg 0x422a55 fills dlg+0x60.
// Returns false if GetCount or Read failed.
bool ModelDb_LoadAll(const ModelDbContext& ctx, std::vector<ModelRecord>& out);
// First record whose MODEL FILE column equals mdlFile (case-sensitive, like strcmp). nullptr if none.
const ModelRecord* ModelDb_FindByMdlFile(const std::vector<ModelRecord>& recs, const std::string& mdlFile);

} // namespace windas
