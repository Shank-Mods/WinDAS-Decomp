#include "load_chain.h"

namespace windas {

std::string ModelDataDir(const std::string& rootDir) {
    return JoinPath(rootDir, "data/");
}

// Original: 0x44559e CWINDASDoc::LoadModel (data part)
int LoadModelData(const std::string& rootDir, const std::string& mdlFile, CMdlData& mdl, CChsData& chs,
                  CStdData& stdData, ModelFiles& files, std::string& busPath) {
    const std::string dataDir = ModelDataDir(rootDir);
    files.mdlFile = mdlFile;   // doc+0x68 is set by the caller (SaveLastModelToRegistry) before LoadModel
    busPath.clear();

    if (mdl.Load(dataDir + mdlFile) == 0) {
        DataMessageBox("No mdl Files");
        files.mdlFile.clear();
        files.chsFile.clear();
        return LOAD_MODEL_NO_MDL;
    }
    // CString(GetData()): the chassis name is the C string at the start of the mdl block.
    // UNSURE (edge case): CString reads up to the first NUL with no length limit; a name filling all
    // 16 bytes would run on into the counts. We stop at the 16-byte field like every shipped file does.
    files.chsFile = mdl.ChsFile();
    if (chs.Load(dataDir + files.chsFile) == 0) {
        DataMessageBox("No chs Files ");
        files.chsFile.clear();
        return LOAD_MODEL_NO_CHS;
    }
    files.stdFile = chs.StdFile();
    if (stdData.Load(dataDir + files.stdFile) == 0) {
        DataMessageBox("No std Files ");
        files.stdFile.clear();
        return LOAD_MODEL_NO_STD;
    }
    files.busFile = stdData.BusFile();
    busPath = dataDir + files.busFile;
    return LOAD_MODEL_OK;
}

// Rebuild of CModelSelDlg::OnDblClickGrid 0x4244b8 (named ECS_TYPE in decomp/raw) without the UI:
// type = rec.+0x2c; EcsSetType(type); WriteProfileInt(WINDAS, ECS_TYPE, type);
// g_strMdlFile = rec.mdlFile + ".mdl"; SaveLastModelToRegistry; ReloadCurrentModel -> LoadModel.
SelectModelResult SelectModel(const ModelDbContext& db, const std::string& mdlBase, CMdlData& mdl,
                              CChsData& chs, CStdData& stdData, EcsType fallback) {
    SelectModelResult res;
    res.ecsType = fallback;
    std::vector<ModelRecord> recs;
    if (ModelDb_LoadAll(db, recs)) {
        const ModelRecord* rec = ModelDb_FindByMdlFile(recs, mdlBase);
        if (rec) {
            res.inDb = true;
            res.comType = rec->comType;
            // EcsSetType gets the raw value. The packet code knows only 1 (ECS) and 2 (ECS2).
            // UNSURE: 3 (IIC, in mdlsel.cmm but used by no record) would reach EcsSetType as 3;
            // CWINDASDoc's constructor maps any stored value other than 1 to 2 on the next start,
            // so we treat everything other than 1 as ECS2.
            res.ecsType = rec->comType == 1 ? EcsType::ECS : EcsType::ECS2;
        }
    }
    res.status = LoadModelData(db.exeDir, mdlBase + ".mdl", mdl, chs, stdData, res.files, res.busPath);
    return res;
}

} // namespace windas
