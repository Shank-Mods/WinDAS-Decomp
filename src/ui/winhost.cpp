#include "stdafx.h"
#include "winhost.h"

// The core's virtual is called MessageBox; keep the Win32 macro out of this file.
#undef MessageBox

UiOptions g_uiOptions;

void ParseUiOptions(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        const char* a = argv[i];
        if (!a || (a[0] != '/' && a[0] != '-')) continue;
        if (_stricmp(a + 1, "noport") == 0) g_uiOptions.noPort = true;
        else if (_strnicmp(a + 1, "root:", 5) == 0) {
            char full[MAX_PATH] = {};
            // Absolute, because InitInstance makes it the current folder afterwards.
            if (GetFullPathNameA(a + 6, MAX_PATH, full, NULL) == 0) lstrcpynA(full, a + 6, MAX_PATH);
            g_uiOptions.root = full;
            while (!g_uiOptions.root.empty() &&
                   (g_uiOptions.root.back() == '\\' || g_uiOptions.root.back() == '/'))
                g_uiOptions.root.pop_back();
        }
    }
}

int UiMessageBox(const std::string& text, unsigned type) {
    return AfxMessageBox(text.c_str(), type, 0);
}

// ---- registry: CWinApp profile functions (registry because the app calls SetRegistryKey) ----

int CRegistrySettings::GetInt(const std::string& section, const std::string& key, int def) {
    return (int)AfxGetApp()->GetProfileInt(section.c_str(), key.c_str(), def);
}

std::string CRegistrySettings::GetString(const std::string& section, const std::string& key,
                                         const std::string& def) {
    CString v = AfxGetApp()->GetProfileString(section.c_str(), key.c_str(), def.c_str());
    return std::string((LPCSTR)v);
}

void CRegistrySettings::WriteInt(const std::string& section, const std::string& key, int value) {
    AfxGetApp()->WriteProfileInt(section.c_str(), key.c_str(), value);
}

void CRegistrySettings::WriteString(const std::string& section, const std::string& key,
                                    const std::string& value) {
    AfxGetApp()->WriteProfileString(section.c_str(), key.c_str(), value.c_str());
}

// ---- hosts ----

std::string UiModuleDir() {
    if (!g_uiOptions.root.empty()) return g_uiOptions.root;
    char buf[MAX_PATH] = {};
    GetModuleFileNameA(NULL, buf, sizeof buf - 1);
    std::string p(buf);
    const std::size_t k = p.find_last_of('\\');
    return k == std::string::npos ? std::string(".") : p.substr(0, k);
}

class CMfcAppHost : public windas::IAppHost {
public:
    void MessageBox(const std::string& text) override { UiMessageBox(text, 0); }
    void Sleep(unsigned ms) override { ::Sleep(ms); }
    std::string ModuleDir() override { return UiModuleDir(); }
    std::string CurrentDir() override {
        char buf[MAX_PATH] = {};
        GetCurrentDirectoryA(sizeof buf - 1, buf);
        return std::string(buf);
    }
    bool CanOpenFile(const std::string& path) override {
        CFile f;
        CFileException e;
        if (!f.Open(path.c_str(), CFile::modeRead, &e)) return false;
        f.Close();
        return true;
    }
};

class CMfcSgHost : public windas::ISgHost {
public:
    void MessageBox(const std::string& text) override { UiMessageBox(text, 0); }
    void Sleep(unsigned ms) override { ::Sleep(ms); }
    std::string ModuleDir() override { return UiModuleDir(); }
};

CMfcAppHost* NewAppHost() { return new CMfcAppHost(); }
CMfcSgHost* NewSgHost() { return new CMfcSgHost(); }
windas::IAppHost* AsAppHost(CMfcAppHost* p) { return p; }
windas::ISgHost* AsSgHost(CMfcSgHost* p) { return p; }
void DeleteHosts(CMfcAppHost* a, CMfcSgHost* s) {
    delete a;
    delete s;
}

std::unique_ptr<windas::ITransport> MakeEcsTransport(int portNo) {
    if (g_uiOptions.noPort) return std::unique_ptr<windas::ITransport>(new CNullTransport());
    // Same as the original's new CEcsMonitor(ECS_PORT): CreateFileA("COM<n>") at startup and after
    // Configuration OK. Nothing is sent until a dialog talks to the monitor.
    return std::unique_ptr<windas::ITransport>(new windas::Win32SerialTransport(portNo));
}

void InstallCoreMessageBoxes() {
    windas::EcsSetMessageBoxHandler([](const std::string& t) { UiMessageBox(t, 0); });
    windas::SetDataMessageBox([](const std::string& t) { UiMessageBox(t, 0); });
}
