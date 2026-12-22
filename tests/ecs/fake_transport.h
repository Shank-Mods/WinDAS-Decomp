// FakeTransport: records every byte written and replays scripted reply bytes. No real port involved.
#pragma once
#include "common/interfaces.h"
#include <deque>
#include <vector>

namespace windas_test {

using windas::BYTE;
using windas::DWORD;
using windas::Bytes;

struct ConfigureCall {
    DWORD baud;
    BYTE byteSize, parity, stopBits;
    DWORD timeoutMs;
};

class FakeTransport : public windas::ITransport {
public:
    std::vector<Bytes> packets;              // bytes written, split at each Purge (one per SendPacketRaw)
    Bytes written;                           // every byte written, in order
    std::deque<BYTE> rx;                     // bytes the "monitor" will return; empty = timeout
    std::vector<ConfigureCall> configures;
    int purges = 0;
    int reads = 0;
    bool failWrites = false;

    void Reply(const Bytes& b) { rx.insert(rx.end(), b.begin(), b.end()); }
    void ClearLog() { packets.clear(); written.clear(); configures.clear(); purges = 0; reads = 0; }

    bool Configure(DWORD baud, BYTE byteSize, BYTE parity, BYTE stopBits, DWORD timeoutMs) override {
        configures.push_back({baud, byteSize, parity, stopBits, timeoutMs});
        return true;
    }
    bool WriteByte(BYTE b) override {
        if (failWrites) return false;
        if (packets.empty()) packets.emplace_back();
        packets.back().push_back(b);
        written.push_back(b);
        return true;
    }
    bool ReadByte(BYTE& b) override {
        ++reads;
        if (rx.empty()) return false;
        b = rx.front();
        rx.pop_front();
        return true;
    }
    bool Purge() override {
        ++purges;
        packets.emplace_back();
        return true;
    }
};

} // namespace windas_test
