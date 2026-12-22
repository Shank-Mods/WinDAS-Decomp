#include "dlgpreset/preset_dlg_common.h"
#include "data/chs_data.h"
#include "data/mdl_data.h"
#include "ecs/ecs_bus.h"
#include <cstdarg>
#include <cstdio>

namespace windas {

MdlBlock* PresetDlgEnv::Mdl() const { return mdl ? mdl->GetData() : nullptr; }
ChsBlock* PresetDlgEnv::Chs() const { return chs ? chs->GetData() : nullptr; }

short PresetDlgEnv::Item(int off) const {
    const ChsBlock* c = Chs();
    if (!c || off < 0 || off / 2 >= 70) return 0;
    return c->items[off / 2];
}

short PresetDlgEnv::TimingHandle(int i) const {
    const ChsBlock* c = Chs();
    if (!c || i < 0 || i >= 30) return 0;
    return c->timing.handles[i];
}

std::string PresetDlgEnv::RegName(int handle) const {
    if (!bus) return std::string();
    const char* n = bus->GetRegName(static_cast<WORD>(handle));
    return n ? std::string(n) : std::string();
}

std::string PFmt(const char* fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    return buf;
}

// Original: 0x413939 SignExtend8
int SignExtend8(int v) {
    if (v & 0x80) v = (v & 0x7f) - 0x80;
    return v;
}

} // namespace windas
