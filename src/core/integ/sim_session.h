// SimSession: the finished layers wired together against a simulated monitor (test bench).
//
//   SelectModel (model DB -> .mdl -> .chs -> .std, ECS type)  ->  EcsSetType
//   SimMonitor::LoadCommandFile(bus file)                      (the monitor side)
//   CEcsMonitor(transport) + LoadFile(bus file)                (the WinDAS side)
//   EcsSetLogCapture + EcsOpenLog                              (WinDAS's ecs.log / ecs2.log, in memory)
//
// The transport is the session's SimMonitor unless another ITransport (e.g. a ReplayTransport) is
// given. The ECS layer keeps global state (type, log, message box hook); only one SimSession may be
// open at a time, and its destructor restores the globals.
#pragma once
#include "data/load_chain.h"
#include "ecs/ecs_bus.h"
#include "integ/sim_monitor.h"
#include <memory>
#include <string>
#include <vector>

namespace windas {

class SimSession {
public:
    SimSession() = default;
    ~SimSession();
    SimSession(const SimSession&) = delete;
    SimSession& operator=(const SimSession&) = delete;

    // root = the original program folder (holds mdlsel.ins and data\). mdlBase = "3549".
    // Returns false and sets Error() if any step fails.
    bool Open(const std::string& root, const std::string& mdlBase, ITransport* transport = nullptr);

    const std::string& Error() const { return m_error; }
    CEcsMonitor& Bus() { return *m_bus; }
    IRegisterIO& Registers() { return *m_bus; }
    SimMonitor& Monitor() { return m_sim; }
    const SelectModelResult& Model() const { return m_sel; }
    CMdlData& Mdl() { return m_mdl; }
    CChsData& Chs() { return m_chs; }
    CStdData& Std() { return m_std; }

    // WinDAS-side byte log (what CEcsPort writes to ecs.log / ecs2.log).
    const std::string& WinLog() const { return m_winLog; }
    // Message boxes shown by the ECS layer, in order.
    const std::vector<std::string>& Boxes() const { return m_boxes; }

    // Register handle by name (match without trailing blanks, over every block of the loaded bus file), or by a number
    // ("0x1128"). Returns false if not found.
    bool FindReg(const std::string& nameOrHandle, WORD& handle) const;
    // Space of the command that writes / reads a register (SimMonitor cell key part).
    std::string WriteSpace(WORD handle) const;
    std::string ReadSpace(WORD handle) const;
    int GroupArgB(WORD handle) const;   // arg B (block) the register uses

private:
    std::string m_error;
    CMdlData m_mdl;
    CChsData m_chs;
    CStdData m_std;
    SelectModelResult m_sel;
    SimMonitor m_sim;
    std::unique_ptr<CEcsMonitor> m_bus;
    std::string m_winLog;
    std::vector<std::string> m_boxes;
    bool m_open = false;
};

} // namespace windas
