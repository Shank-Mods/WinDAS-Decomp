// What the application layer needs from the program around it (MFC shell or tests).
// The original calls AfxMessageBox, Sleep, GetModuleFileNameA and CFile::Open directly.
#pragma once
#include <string>
#include <vector>

namespace windas {

class IAppHost {
public:
    virtual ~IAppHost() = default;
    // AfxMessageBox(text, 0, 0). Texts are the original's bytes.
    virtual void MessageBox(const std::string& text) = 0;
    // Win32 Sleep(ms).
    virtual void Sleep(unsigned ms) = 0;
    // Folder of windas.exe: GetModuleFileNameA(NULL) up to (not including) the last '\'.
    virtual std::string ModuleDir() = 0;
    // The current directory. The original opens windas.rls, serv.exp and mdlsel.cya/cmm/cus/mai with bare
    // relative names, so they are looked up there (normally the exe folder, when started from Explorer).
    virtual std::string CurrentDir() = 0;
    // CFile::Open(path, modeRead) succeeds. Only used for the absolute "C:\Windows\System\srvkey.key".
    virtual bool CanOpenFile(const std::string& path) = 0;
};

// Records everything instead of doing it (tests, headless use).
class RecordingAppHost : public IAppHost {
public:
    std::vector<std::string> messages;
    std::vector<unsigned> sleeps;
    std::string moduleDir = ".";
    std::string currentDir = ".";
    std::vector<std::string> openableFiles;   // paths CanOpenFile accepts

    void MessageBox(const std::string& text) override { messages.push_back(text); }
    void Sleep(unsigned ms) override { sleeps.push_back(ms); }
    std::string ModuleDir() override { return moduleDir; }
    std::string CurrentDir() override { return currentDir; }
    bool CanOpenFile(const std::string& path) override {
        for (const auto& p : openableFiles)
            if (p == path) return true;
        return false;
    }
    unsigned TotalSleepMs() const {
        unsigned t = 0;
        for (unsigned s : sleeps) t += s;
        return t;
    }
};

} // namespace windas
