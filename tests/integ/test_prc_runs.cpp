// Session 5 wave 2: every CR1 and G1 procedure end to end through CProcedureRunner -> CEcsBus ->
// SimMonitor (prc_hook.h), with golden traces in tests/integ/golden/prc/<prc>_<model>.txt.
//   WINDAS_UPDATE_GOLDEN  set: rewrite the procedure goldens from this build.
// A missing golden is generated (and reported). The run summary (status per procedure, register
// writes per chassis, safety flags) is written to build/prc_runs_summary.txt.
#include "minitest.h"
#include "integ/prc_hook.h"
#include "prc/PrcFormat.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace windas;
using windas::prc::Fmt;
namespace fs = std::filesystem;

namespace {

const std::string kRoot = WINDAS_ORIGINAL;
const std::string kPrcGolden = "tests/integ/golden/prc";

std::string ReadBin(const fs::path& p)
{
    std::ifstream f(p, std::ios::binary);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void WriteBin(const fs::path& p, const std::string& s)
{
    std::ofstream f(p, std::ios::binary | std::ios::trunc);
    f.write(s.data(), (std::streamsize)s.size());
}

std::vector<std::string> PrcFiles(const std::string& chassis)
{
    std::vector<std::string> out;
    std::error_code ec;
    fs::path dir = fs::path(kRoot) / "WinDAS" / chassis;
    if (!fs::exists(dir, ec)) return out;
    for (const auto& e : fs::directory_iterator(dir)) {
        std::string ext = e.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (ext == ".prc") out.push_back(e.path().filename().string());
    }
    std::sort(out.begin(), out.end());
    return out;
}

// Procedures the owner is likely to run: final setting, touch-up, white balance.
bool OwnerRelevant(const std::string& name)
{
    return name.find("_fin") != std::string::npos || name.find("tup") != std::string::npos ||
           name.find("_wb") != std::string::npos;
}

const char* StatusName(int s)
{
    static const char* const k[] = {"completed", "loop_guard", "step_limit", "press_limit", "load_failed"};
    return (s >= 0 && s <= 4) ? k[s] : "?";
}

std::string RegLabel(SimSession& s, WORD h)
{
    const char* p = s.Bus().GetRegName(h);
    std::size_t n = 0;
    while (n < 16 && p[n]) ++n;
    while (n > 0 && p[n - 1] == ' ') --n;
    char buf[64];
    std::snprintf(buf, sizeof buf, "%04X %s", h, std::string(p, n).c_str());
    return buf;
}

struct ChassisRun {
    const char* chassis;
    const char* model;
};

void Variants(const ChassisRun& cr, const std::string& name, const std::string& path, const PrcRunOptions& base,
              const std::vector<std::pair<int, int>>& mainWrites, const std::vector<std::string>& firstButtons,
              std::ostringstream& out)
{
    // C: every other button of the first screen (not OK / CANCEL), then the default operator.
    std::vector<int> extraSlots;
    std::vector<std::string> extraLabels;
    for (const std::string& b : firstButtons) {
        int slot0 = std::atoi(b.c_str());
        std::string label = b.substr(b.find(' ') + 1);
        if (label == "OK" || label == "CANCEL") continue;
        extraSlots.push_back(slot0 + 1);
        extraLabels.push_back(label);
    }
    for (int v = 0; v < 2 + (int)extraSlots.size(); ++v) {
        SimSession s;
        if (!s.Open(kRoot, cr.model)) return;
        PrcRunOptions o = base;
        if (v == 0) o.cancelFirstScreen = true;
        else if (v == 1) o.sgType = 9;
        else o.buttons = {extraSlots[v - 2]};
        PrcSimResult r = RunProcedureOnSim(s, path, o);
        CHECK(r.status != PRC_RUN_PRESS_LIMIT && r.status != PRC_RUN_LOAD_FAILED);
        CHECK(!r.writesCdcd);
        std::map<std::string, int> w;
        std::vector<std::pair<int, int>> seq;
        int n = 0;
        for (const PrcRegAccess& a : r.regs) {
            if (a.kind != 'W') continue;
            seq.push_back({a.handle, a.value});
            if (v == 0 && a.cause == "init") continue;   // same as the main run
            ++n;
            ++w[a.cause + " " + RegLabel(s, a.handle) + Fmt(" (code 0x%02X)", a.code)];
        }
        if (v == 0) {
            out << "  " << name << " A: " << StatusName(r.status) << ", " << n << " writes after the CANCEL/Esc press\n";
            for (const auto& e : w) out << "      " << e.first << (e.second > 1 ? Fmt(" x%d", e.second) : "") << "\n";
        } else if (v >= 2) {
            out << "  " << name << " C(" << extraLabels[v - 2] << " first): " << StatusName(r.status) << ", "
                << seq.size() << " writes\n";
            for (const auto& e : w) out << "      " << e.first << (e.second > 1 ? Fmt(" x%d", e.second) : "") << "\n";
        } else if (seq == mainWrites) {
            out << "  " << name << " B: " << StatusName(r.status) << ", same " << seq.size()
                << " writes (handle and value, in order) as with SG type 8\n";
        } else {
            out << "  " << name << " B: " << StatusName(r.status) << ", " << seq.size()
                << " writes, DIFFERENT from SG type 8 (" << mainWrites.size() << "):\n";
            for (const auto& e : w) out << "      " << e.first << (e.second > 1 ? Fmt(" x%d", e.second) : "") << "\n";
        }
    }
}

} // namespace

TEST(prc_all_cr1_g1_procedures_on_sim)
{
    const ChassisRun runs[] = {{"CR1", "3549"}, {"G1", "9186"}};
    if (PrcFiles("CR1").empty()) { std::printf("  SKIP: originals missing\n"); return; }
    const bool update = std::getenv("WINDAS_UPDATE_GOLDEN") != nullptr;
    std::error_code ec;
    fs::create_directories(kPrcGolden, ec);

    std::ostringstream sum;
    sum << "Procedure runs (SimMonitor, SG type 8 MANUAL, scripted operator; see docs/rebuild_integ.md)\n";
    int total = 0, generated = 0, mismatched = 0;
    for (const ChassisRun& cr : runs) {
        std::map<WORD, int> writes, writesInit, writesAuto;
        std::map<WORD, std::string> labels;
        std::ostringstream flags, statusLines;
        std::set<std::string> missingLines;
        std::ostringstream variants;
        struct OwnerRun { std::string name, path; PrcRunOptions opt; std::vector<std::pair<int, int>> writes; std::vector<std::string> firstButtons; };
        std::vector<OwnerRun> owner;
        for (const std::string& name : PrcFiles(cr.chassis)) {
            SimSession s;
            if (!s.Open(kRoot, cr.model)) {
                std::printf("  FAIL open %s: %s\n", cr.model, s.Error().c_str());
                ++minitest::Failures();
                break;
            }
            PrcRunOptions opt;
            opt.titlePath = std::string("C:\\WINDAS\\WinDAS\\") + cr.chassis + "\\" + name;
            std::string path = kRoot + "/WinDAS/" + cr.chassis + "/" + name;
            PrcSimResult r = RunProcedureOnSim(s, path, opt);
            ++total;
            CHECK(r.status != PRC_RUN_LOAD_FAILED);
            CHECK(r.status != PRC_RUN_PRESS_LIMIT);
            CHECK(!r.writesCdcd);

            std::string base = fs::path(name).stem().string();
            std::string text = PrcGoldenText(name, cr.model, opt, r, s.WinLog());
            fs::path gp = fs::path(kPrcGolden) / (base + "_" + cr.model + ".txt");
            if (update || !fs::exists(gp, ec)) {
                WriteBin(gp, text);
                ++generated;
            } else if (ReadBin(gp) != text) {
                std::string old = ReadBin(gp);
                std::size_t i = 0;
                while (i < old.size() && i < text.size() && old[i] == text[i]) ++i;
                std::printf("  FAIL golden %s differs at byte %zu\n", gp.string().c_str(), i);
                ++minitest::Failures();
                ++mismatched;
            }

            // ---- summary
            int nW = 0, nR = 0;
            for (const PrcRegAccess& a : r.regs) {
                if (a.missing)
                    missingLines.insert(Fmt("  %-16s %c %04X (step %d code 0x%02X)", name.c_str(), a.kind, a.handle,
                                            a.step, a.code));
                if (a.kind != 'W') { ++nR; continue; }
                ++nW;
                ++writes[a.handle];
                labels[a.handle] = RegLabel(s, a.handle);
                if (a.cause == "init") ++writesInit[a.handle];
                else if (a.cause != "slider") ++writesAuto[a.handle];
            }
            char line[256];
            std::snprintf(line, sizeof line, "  %-16s %-11s presses %3d steps %4d R %5d W %4d boxes %2d  %s\n",
                          name.c_str(), StatusName(r.status), r.presses, r.stepsRun, nR, nW, (int)r.messages.size(),
                          r.status == PRC_RUN_COMPLETED ? "" : r.stopReason.c_str());
            statusLines << line;

            if (OwnerRelevant(name)) {
                // Writes with no operator action before them (cause "init"), and writes after
                // CANCEL / Esc (the dialog was asked to close).
                std::map<std::string, int> grouped;
                for (const PrcRegAccess& a : r.regs) {
                    if (a.kind != 'W') continue;
                    if (a.cause == "init" || a.cause == "CANCEL" || a.cause == "esc" || a.cause == "teardown")
                        ++grouped[Fmt("%s %s step %d code 0x%02X", a.cause.c_str(),
                                      RegLabel(s, a.handle).c_str(), a.step, a.code)];
                }
                for (const auto& g : grouped)
                    flags << "  " << name << ": " << g.first << (g.second > 1 ? Fmt(" x%d", g.second) : "") << "\n";
                std::vector<std::pair<int, int>> mw;
                for (const PrcRegAccess& a : r.regs)
                    if (a.kind == 'W') mw.push_back({a.handle, a.value});
                std::vector<std::string> fb;   // "BTN <slot0> <label>" lines before the first operator action
                for (const std::string& e : r.events) {
                    if (e.compare(0, 2, "> ") == 0) break;
                    if (e.compare(0, 4, "BTN ") == 0) fb.push_back(e.substr(4));
                }
                owner.push_back({name, path, opt, mw, fb});
            }
        }
        for (const OwnerRun& o : owner) Variants(cr, o.name, o.path, o.opt, o.writes, o.firstButtons, variants);   // sessions closed by now
        sum << "\n== " << cr.chassis << " (model " << cr.model << ")\n" << statusLines.str();
        sum << "\n-- registers written (total / with no operator action yet / auto after a button)\n";
        for (const auto& w : writes) {
            char line[160];
            std::snprintf(line, sizeof line, "  %-24s %5d %5d %5d\n", labels[w.first].c_str(), w.second,
                          writesInit[w.first], writesAuto[w.first]);
            sum << line;
        }
        sum << "\n-- registers accessed that are not in the command file\n";
        if (missingLines.empty()) sum << "  none\n";
        for (const std::string& m : missingLines) sum << m << "\n";
        sum << "\n-- owner-relevant procedures (fin/tup/wb): writes before any operator action, or after CANCEL/Esc\n";
        sum << (flags.str().empty() ? std::string("  none\n") : flags.str());
        sum << "\n-- owner-relevant procedures, variants (not golden): A = CANCEL at the first screen (SG 8);\n"
               "   B = default operator with SG type 9 (eVilla / internal pattern); C(X first) = press first-screen button X,\n"
               "   then the default operator. Writes are listed as <last operator action> <register> (step code).\n";
        sum << variants.str();
    }
    fs::create_directories("build", ec);
    WriteBin("build/prc_runs_summary.txt", sum.str());
    std::printf("  %d procedures run, %d goldens generated, %d mismatched; summary in build/prc_runs_summary.txt\n",
                total, generated, mismatched);
    CHECK(total >= 80);
}
