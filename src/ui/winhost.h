// Windows implementations of the core's environment interfaces (rebuild-only glue, no original
// counterpart):
//   CRegistrySettings  ISettingsStore over CWinApp::GetProfile* / WriteProfile*, i.e. exactly where the
//                      original reads and writes: HKCU\Software\WINDAS\WINDAS\<section> (SetRegistryKey
//                      "WINDAS", application name "WINDAS" from string AFX_IDS_APP_TITLE 0xE000).
//   CMfcAppHost        IAppHost (AfxMessageBox, Sleep, program folder, current folder, CFile::Open test)
//   CMfcSgHost         ISgHost (same, for the SG layer)
//   MakeEcsTransport   the TransportFactory CWINDASDoc uses for ECS_PORT: Win32SerialTransport
//                      (the ecs area's real COM transport), or CNullTransport with /noport.
#pragma once
#include "core_inc.h"
#include <memory>
#include <string>

// Command-line options of the rebuild (none exist in the original; see docs/rebuild_ui.md):
//   /noport       never open a COM port: CWINDASDoc gets a transport that fails every call.
//   /root:<dir>   program folder (data\, WINDAS\, windas.rls, ...) when the exe is not in it.
struct UiOptions {
    bool noPort = false;
    std::string root;       // "" = folder of the exe (the original's GetModuleFileName folder)
};
extern UiOptions g_uiOptions;
void ParseUiOptions(int argc, char** argv);

class CRegistrySettings : public windas::ISettingsStore {
public:
    int GetInt(const std::string& section, const std::string& key, int def) override;
    std::string GetString(const std::string& section, const std::string& key, const std::string& def) override;
    void WriteInt(const std::string& section, const std::string& key, int value) override;
    void WriteString(const std::string& section, const std::string& key, const std::string& value) override;
};

// Folder of the running exe, up to (not including) the last '\' (or g_uiOptions.root).
std::string UiModuleDir();

class CMfcAppHost;
class CMfcSgHost;
CMfcAppHost* NewAppHost();
CMfcSgHost* NewSgHost();
windas::IAppHost* AsAppHost(CMfcAppHost* p);
windas::ISgHost* AsSgHost(CMfcSgHost* p);
void DeleteHosts(CMfcAppHost* a, CMfcSgHost* s);

// An ITransport that does nothing and fails every call (used with /noport).
class CNullTransport : public windas::ITransport {
public:
    bool Configure(windas::DWORD, windas::BYTE, windas::BYTE, windas::BYTE, windas::DWORD) override { return false; }
    bool WriteByte(windas::BYTE) override { return false; }
    bool ReadByte(windas::BYTE&) override { return false; }
    bool Purge() override { return false; }
};

std::unique_ptr<windas::ITransport> MakeEcsTransport(int portNo);

// Routes the core's AfxMessageBox replacements (ECS layer, data layer) to AfxMessageBox(text, 0, 0).
void InstallCoreMessageBoxes();

// AfxMessageBox(text, type, 0) with the original's bytes (MBCS build: no conversion).
int UiMessageBox(const std::string& text, unsigned type = 0);
