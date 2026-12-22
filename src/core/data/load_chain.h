// The data part of model loading: .mdl -> .chs -> .std -> name of the .bus/.ec2 command file.
//
// LoadModelData is CWINDASDoc::LoadModel (0x44559e) up to, but not including, the
// CEcsBus::LoadFile call on the command file (the ECS layer owns that). SelectModel adds what
// CModelSelDlg's double-click handler (0x4244b8) does first: take the ECS type from the model DB.
#pragma once
#include "chs_data.h"
#include "mdl_data.h"
#include "model_db.h"
#include "std_data.h"
#include <string>

namespace windas {

// The four CStrings LoadModel fills in the document.
struct ModelFiles {
    std::string mdlFile;   // doc+0x68 e.g. "3549.mdl"
    std::string chsFile;   // doc+0x6c e.g. "CR1.chs"  (from mdl block +0x000)
    std::string stdFile;   // doc+0x74 e.g. "CR1.std"  (from chs block +0x000)
    std::string busFile;   // doc+0x70 e.g. "CR1.ec2"  (from std block +0x3fec)
};

enum LoadModelStatus : int {
    LOAD_MODEL_OK     = 0,   // mdl, chs and std loaded; busFile/busPath are ready for CEcsBus::LoadFile
    LOAD_MODEL_NO_MDL = 1,   // "No mdl Files"
    LOAD_MODEL_NO_CHS = 2,   // "No chs Files "
    LOAD_MODEL_NO_STD = 3,   // "No std Files "
};

// <root>\data\ (the original: GetModuleFileName folder + "\\data\\").
std::string ModelDataDir(const std::string& rootDir);

// Original: 0x44559e CWINDASDoc::LoadModel (data part)
// mdlFile is the document's model file name including ".mdl" (g_strMdlFile, PREV_file).
// On success busPath = <root>/data/<busFile>; the caller then does CEcsBus::LoadFile(busPath) and on
// failure shows "No bus Files" and clears files.busFile (as the original does), else UpdateAllViews.
int LoadModelData(const std::string& rootDir, const std::string& mdlFile, CMdlData& mdl, CChsData& chs,
                  CStdData& stdData, ModelFiles& files, std::string& busPath);

struct SelectModelResult {
    int status = LOAD_MODEL_NO_MDL;   // LoadModelStatus
    bool inDb = false;                // a DB record with this MODEL FILE was found
    short comType = 0;                // record +0x2c (what EcsSetType gets); 0 if not in the DB
    EcsType ecsType = EcsType::ECS;   // the packet format the rest of the program will use
    ModelFiles files;
    std::string busPath;
};

// Model selection by .mdl base name ("3549"), as a double-click on the Model Sel grid does
// (0x4244b8): ECS type from the first DB row with that MODEL FILE, mdlFile = name + ".mdl",
// then LoadModel. If no row matches, the type stays `fallback` (the registry ECS_TYPE in the
// original, used when a model is opened with File > Open or restored at startup).
SelectModelResult SelectModel(const ModelDbContext& db, const std::string& mdlBase, CMdlData& mdl,
                              CChsData& chs, CStdData& stdData, EcsType fallback = EcsType::ECS);

} // namespace windas
