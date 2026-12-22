// SimSession: see sim_session.h. Rebuild-only test bench code (no original functions).
#include "integ/sim_session.h"
#include "data/model_db.h"
#include <cstdlib>

namespace windas {

SimSession::~SimSession()
{
    if (!m_open) return;
    EcsSetLogging(0);           // so ~CEcsPort does not try to close a log file
    m_bus.reset();
    EcsSetLogCapture(nullptr);
    EcsSetMessageBoxHandler(nullptr);
}

bool SimSession::Open(const std::string& root, const std::string& mdlBase, ITransport* transport)
{
    m_open = true;
    ModelDbContext ctx;
    ctx.exeDir = root;
    ctx.keyEnv = NoServiceKeyEnv();   // never look at the real \windows\system
    m_sel = SelectModel(ctx, mdlBase, m_mdl, m_chs, m_std, EcsType::ECS2);
    if (m_sel.status != LOAD_MODEL_OK) {
        m_error = "SelectModel(" + mdlBase + ") failed with status " + std::to_string(m_sel.status);
        return false;
    }
    if (!m_sel.inDb) {
        m_error = "model " + mdlBase + " is not in the model DB";
        return false;
    }
    EcsSetType(m_sel.ecsType);
    EcsSetMessageBoxHandler([this](const std::string& s) { m_boxes.push_back(s); });

    if (!m_sim.LoadCommandFile(m_sel.busPath, static_cast<int>(m_sel.ecsType))) {
        m_error = "SimMonitor cannot load " + m_sel.busPath;
        return false;
    }
    m_bus.reset(new CEcsMonitor(transport ? transport : &m_sim));
    if (!m_bus->LoadFile(m_sel.busPath)) {
        m_error = "No bus Files: " + m_sel.busPath;
        return false;
    }
    EcsSetLogCapture(&m_winLog);
    EcsOpenLog();
    return true;
}

namespace {
// char[16] name field, may lack a NUL. Shipped names are often padded with blanks ("SCAP19 ",
// "COL 03  "); those are dropped so steps can name the register without them.
std::string FixedName(const char* p)
{
    std::size_t n = 0;
    while (n < 16 && p[n]) ++n;
    while (n > 0 && p[n - 1] == ' ') --n;
    return std::string(p, n);
}
} // namespace

bool SimSession::FindReg(const std::string& nameOrHandle, WORD& handle) const
{
    if (!m_bus) return false;
    if (!nameOrHandle.empty() && nameOrHandle[0] >= '0' && nameOrHandle[0] <= '9') {
        char* end = nullptr;
        long v = std::strtol(nameOrHandle.c_str(), &end, 0);
        if (end && *end == '\0' && v >= 0 && v <= 0xFFFF) {
            handle = static_cast<WORD>(v);
            return true;
        }
    }
    for (int b = 0; b < m_bus->GetBlockCount() && b < kEcsBlockTableSize; ++b) {
        const EcsBlock* blk = m_bus->GetBlock(b);
        int n = blk ? blk->Count() : 0;
        for (int i = 0; i < n; ++i) {
            const char* name = m_bus->GetRegNameByBlock(b, i);
            if (name && FixedName(name) == nameOrHandle) {
                handle = static_cast<WORD>((b << 8) | i);
                return true;
            }
        }
    }
    return false;
}

namespace {
const EcsReg* RegOf(const CEcsMonitor& bus, WORD handle)
{
    int idx = bus.GetBlockStart(handle >> 8) + (handle & 0xFF);
    return bus.GetRegPtr(idx);
}
} // namespace

std::string SimSession::WriteSpace(WORD handle) const
{
    const EcsReg* r = m_bus ? RegOf(*m_bus, handle) : nullptr;
    return r ? m_sim.SpaceOf(r->WCmd()) : std::string();
}

std::string SimSession::ReadSpace(WORD handle) const
{
    const EcsReg* r = m_bus ? RegOf(*m_bus, handle) : nullptr;
    return r ? m_sim.SpaceOf(r->RCmd()) : std::string();
}

int SimSession::GroupArgB(WORD handle) const
{
    const EcsReg* r = m_bus ? RegOf(*m_bus, handle) : nullptr;
    if (!r) return 0;
    return m_bus->GetGroup(static_cast<signed char>(r->Group())).ArgB();
}

} // namespace windas
