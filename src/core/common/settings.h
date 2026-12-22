// Settings store, standing in for CWinApp::GetProfileInt/GetProfileString/WriteProfile* (registry
// HKCU\Software\<company>\WINDAS\<section>). The MFC layer implements it over the real registry;
// tests use MemorySettings. Section/key names must be the original's strings (e.g. "WINDAS", "ECS_TYPE").
#pragma once
#include <map>
#include <string>

namespace windas {

class ISettingsStore {
public:
    virtual ~ISettingsStore() = default;
    virtual int GetInt(const std::string& section, const std::string& key, int def) = 0;
    virtual std::string GetString(const std::string& section, const std::string& key, const std::string& def) = 0;
    virtual void WriteInt(const std::string& section, const std::string& key, int value) = 0;
    virtual void WriteString(const std::string& section, const std::string& key, const std::string& value) = 0;
};

class MemorySettings : public ISettingsStore {
public:
    std::map<std::string, std::string> values;   // key "section\\key"
    int GetInt(const std::string& s, const std::string& k, int def) override {
        auto it = values.find(s + "\\" + k);
        return it == values.end() ? def : std::stoi(it->second);
    }
    std::string GetString(const std::string& s, const std::string& k, const std::string& def) override {
        auto it = values.find(s + "\\" + k);
        return it == values.end() ? def : it->second;
    }
    void WriteInt(const std::string& s, const std::string& k, int v) override { values[s + "\\" + k] = std::to_string(v); }
    void WriteString(const std::string& s, const std::string& k, const std::string& v) override { values[s + "\\" + k] = v; }
};

} // namespace windas
