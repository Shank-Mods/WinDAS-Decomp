// The real OS calls behind FindServiceKeyFile (0x42a16b), kept in their own file so model_db.cpp
// stays free of <windows.h>. Tests use NoServiceKeyEnv() or their own ServiceKeyEnv instead.
#include "model_db.h"
#include "data_io.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace windas {

ServiceKeyEnv DefaultServiceKeyEnv() {
#ifdef _WIN32
    ServiceKeyEnv env;
    env.logicalDriveStrings = [] {
        char buf[0x100] = {0};
        ::DWORD n = ::GetLogicalDriveStringsA(0xff, buf);
        if (n == 0) return std::string();
        return std::string(buf, sizeof(buf) - 1);
    };
    env.driveType = [](const std::string& root) { return static_cast<unsigned>(::GetDriveTypeA(root.c_str())); };
    env.findFile = [](const std::string& path) {
        // CFileFind::FindFile = FindFirstFile; the original only checks that something matches.
        ::WIN32_FIND_DATAA fd;
        ::HANDLE h = ::FindFirstFileA(path.c_str(), &fd);
        if (h == INVALID_HANDLE_VALUE) return false;
        ::FindClose(h);
        return true;
    };
    env.readFile = [](const std::string& path, Bytes& data) { return ReadWholeFile(path, data); };
    return env;
#else
    return NoServiceKeyEnv();
#endif
}

} // namespace windas
