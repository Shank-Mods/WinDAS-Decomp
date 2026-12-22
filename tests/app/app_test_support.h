// Test doubles for the app area: a fake monitor that answers every packet from the loaded command
// table (no real port), and a fixture that builds a CWINDASDoc on the shipped data files.
#pragma once
#include "app/app_globals.h"
#include "app/windas_doc.h"
#include "data/data_io.h"
#include "ecs/ecs_port.h"
#include "minitest.h"
#include "sg/sg_driver.h"
#include <cstdio>
#include <deque>
#include <memory>
#include <string>
#include <vector>

namespace app_test {

using windas::BYTE;
using windas::Bytes;
using windas::DWORD;

// Answers each packet the way a monitor that accepts everything would: it finds the command whose send
// template matches the bytes written (literals exact, A/B one byte, data token n bytes, then 0xFF for ECS
// or the checksum for ECS2) and builds the reply from that command's reply template (data bytes from
// `replyData`, default zeros). `scripted` replies are used first, as raw bytes, to inject bad replies.
class FakeMonitor : public windas::ITransport {
public:
    const windas::CEcsPort* port = nullptr;   // set once the document has built the monitor
    std::vector<Bytes> packets;               // complete packets sent, in order
    std::vector<int> packetCmds;              // matched command id per packet (-1 = no match)
    std::deque<Bytes> scripted;               // raw replies used before generated ones (empty Bytes = no reply)
    Bytes replyData;                          // data bytes for generated replies (zero-padded)
    int configures = 0;

    bool Configure(DWORD, BYTE, BYTE, BYTE, DWORD) override { ++configures; return true; }
    bool WriteByte(BYTE b) override { m_pending.push_back(b); return true; }
    bool Purge() override { return true; }
    bool ReadByte(BYTE& b) override {
        if (!m_pending.empty()) Answer();
        if (m_rx.empty()) return false;
        b = m_rx.front();
        m_rx.pop_front();
        return true;
    }
    void Clear() { packets.clear(); packetCmds.clear(); }

private:
    static bool IsEcs1() { return windas::EcsGetType() == 1; }

    // Wire bytes of a template; returns false if `sent` does not fit it.
    static bool Matches(const DWORD* t, const Bytes& sent) {
        std::size_t pos = 0;
        const bool e1 = IsEcs1();
        for (int k = 0; k < 16; ++k) {
            DWORD tok = t[k];
            if ((e1 && tok == windas::ECS_TOK_END1) || (!e1 && tok == windas::ECS_TOK_END2)) {
                if (e1) return pos + 1 == sent.size() && sent[pos] == 0xFF;
                if (pos + 1 != sent.size()) return false;
                BYTE sum = 0;
                for (std::size_t i = 0; i < pos; ++i) sum = static_cast<BYTE>(sum + sent[i]);
                return sent[pos] == sum;
            }
            if (tok < 0x100) {
                if (pos >= sent.size() || sent[pos] != tok) return false;
                ++pos;
            } else if (tok == windas::ECS_TOK_ARG_A || tok == windas::ECS_TOK_ARG_B) {
                ++pos;
            } else if ((tok & 0xF000) == windas::ECS_TOK_DATA) {
                pos += tok & 0xFFF;
            } else {
                return false;
            }
            if (pos > sent.size()) return false;
        }
        return false;
    }

    Bytes Build(const DWORD* t) const {
        Bytes r;
        const bool e1 = IsEcs1();
        std::size_t d = 0;
        for (int k = 0; k < 16; ++k) {
            DWORD tok = t[k];
            if ((e1 && tok == windas::ECS_TOK_END1) || (!e1 && tok == windas::ECS_TOK_END2)) break;
            if (tok < 0x100) r.push_back(static_cast<BYTE>(tok));
            else if ((tok & 0xF000) == windas::ECS_TOK_DATA)
                for (DWORD n = 0; n < (tok & 0xFFF); ++n, ++d) r.push_back(d < replyData.size() ? replyData[d] : 0);
            else r.push_back(0);
        }
        if (e1) {
            r.push_back(0xFF);
        } else {
            BYTE sum = 0;
            for (BYTE x : r) sum = static_cast<BYTE>(sum + x);
            r.push_back(sum);
        }
        return r;
    }

    void Answer() {
        Bytes sent;
        sent.swap(m_pending);
        packets.push_back(sent);
        int found = -1;
        if (port) {
            for (int id = 1; id < port->GetCommandCount() && found < 0; ++id)
                if (Matches(port->GetCommand(id).SendTemplate(), sent)) found = id;
        }
        packetCmds.push_back(found);
        Bytes reply;
        if (!scripted.empty()) {
            reply = scripted.front();
            scripted.pop_front();
        } else if (found >= 0) {
            reply = Build(port->GetCommand(found).ReplyTemplate());
        }
        m_rx.assign(reply.begin(), reply.end());
    }

    Bytes m_pending;
    std::deque<BYTE> m_rx;
};

inline std::string Hex(const Bytes& b) {
    std::string s;
    char t[4];
    for (std::size_t i = 0; i < b.size(); ++i) {
        std::snprintf(t, sizeof t, i ? " %02X" : "%02X", b[i]);
        s += t;
    }
    return s;
}

inline bool HaveOriginal() {
    windas::CFileReader f;
    return f.Open(std::string(WINDAS_ORIGINAL) + "/data/3549.mdl");
}

// A document on the shipped data, with settings that pick the model, ECS type and port.
struct DocFixture {
    windas::MemorySettings settings;
    windas::RecordingAppHost host;
    windas::SgState sgState;
    windas::RecordingSgDriver sgDriver;
    windas::RecordingSgHost sgHost;
    FakeMonitor* mon = nullptr;          // owned by the document
    int openedPort = -1;
    std::unique_ptr<windas::CWINDASDoc> doc;
    std::vector<std::string> dataMessages;

    DocFixture(const std::string& mdlFile, int ecsType) {
        windas::ResetAppGlobals();
        host.moduleDir = WINDAS_ORIGINAL;
        host.currentDir = WINDAS_ORIGINAL;
        windas::g_app.host = &host;
        windas::g_app.settings = &settings;
        windas::SetDataMessageBox([this](const std::string& m) { dataMessages.push_back(m); });
        settings.WriteString("WINDAS", "INIT", "INIT_OK");
        settings.WriteInt("WINDAS", "ECS_TYPE", ecsType);
        settings.WriteInt("WINDAS", "ECS_PORT", 1);
        settings.WriteInt("WINDAS", "SG_NAME", 0);
        settings.WriteInt("WINDAS", "SG_PORT", 0);
        settings.WriteInt("WINDAS", "SG_ISANO", 0);
        settings.WriteString("WINDAS", "PREV_KV", "TEST");
        settings.WriteString("WINDAS", "PREV_file", mdlFile);
        windas::DocEnv env;
        env.makeTransport = [this](int portNo) -> std::unique_ptr<windas::ITransport> {
            openedPort = portNo;
            auto m = std::make_unique<FakeMonitor>();
            mon = m.get();
            return m;
        };
        env.sgState = &sgState;
        env.sgDriver = &sgDriver;
        env.sgHost = &sgHost;
        doc = std::make_unique<windas::CWINDASDoc>(env);
        mon->port = doc->Ecs();
        windas::SetAppGlobalsFromDoc(*doc);
        mon->Clear();
    }
    ~DocFixture() {
        doc.reset();
        windas::SetDataMessageBox(nullptr);
        windas::g_app.host = nullptr;
        windas::g_app.settings = nullptr;
        windas::ResetAppGlobals();
    }
    std::vector<std::string> Sent() const {
        std::vector<std::string> v;
        for (const auto& p : mon->packets) v.push_back(Hex(p));
        return v;
    }
};

inline void CheckPackets(const std::vector<std::string>& got, const std::vector<std::string>& want,
                         const char* file, int line) {
    bool ok = got.size() == want.size();
    for (std::size_t i = 0; ok && i < got.size(); ++i) ok = got[i] == want[i];
    if (!ok) {
        std::printf("  FAIL %s:%d: packet sequence differs\n", file, line);
        std::size_t n = got.size() > want.size() ? got.size() : want.size();
        for (std::size_t i = 0; i < n; ++i)
            std::printf("    [%zu] got  %-40s want %s\n", i, i < got.size() ? got[i].c_str() : "-",
                        i < want.size() ? want[i].c_str() : "-");
        ++minitest::Failures();
    }
}
#define CHECK_PACKETS(got, want) app_test::CheckPackets((got), (want), __FILE__, __LINE__)

} // namespace app_test
