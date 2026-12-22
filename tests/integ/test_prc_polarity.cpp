// Wave 3 (review finding T1): the polarity steps 0x1E/0x1F (JobPolaritySweep 0x437ea5 / JobPolarityShow
// 0x4383da) set arg B (+0x16) of every GRP whose +0x10 field is nonzero. No CR1/G1 procedure has such a
// step; they occur only in d1_hinv.prc (D1) and v3_hinv.prc (V3), steps 3 (0x1E) and 5 (0x1F). This runs both through
// the PRC hook, pins their traces in tests/integ/golden/prc/, and checks the GRP bytes afterwards.
//   WINDAS_UPDATE_GOLDEN  set: rewrite these goldens from this build. A missing golden is generated.
#include "minitest.h"
#include "integ/prc_hook.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace windas;
namespace fs = std::filesystem;

namespace {

std::string PolReadBin(const fs::path& p)
{
    std::ifstream f(p, std::ios::binary);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

const WORD kModeCountReg = 0x0271;   // R 0271 in the D1/V3 polarity steps (chs regModeCount)

struct PolRun {
    const char* chassis;
    const char* model;
    const char* prc;
};

} // namespace

TEST(prc_polarity_steps_set_group_argb)
{
    const std::string root = WINDAS_ORIGINAL;
    const PolRun runs[] = {
        {"D1", "3406", "d1_hinv.prc"},
        {"V3", "3445", "v3_hinv.prc"},
    };
    std::error_code ec;
    if (!fs::exists(fs::path(root) / "WinDAS" / "D1", ec)) { std::printf("  SKIP: originals missing\n"); return; }
    const bool update = std::getenv("WINDAS_UPDATE_GOLDEN") != nullptr;
    for (const PolRun& pr : runs) {
        SimSession s;
        if (!s.Open(root, pr.model)) {
            std::printf("  FAIL open %s: %s\n", pr.model, s.Error().c_str());
            ++minitest::Failures();
            continue;
        }
        // The simulated monitor answers every register with 0, so the mode count register (chs
        // regModeCount, 0x0271 on D1/V3) would make the sweep loop run zero times. Store 3 modes first
        // (this write is the first exchange in the golden log).
        int modes = -1;
        CHECK_EQ(s.Registers().WriteReg(kModeCountReg, 3, 1), 1);
        s.Bus().ClearCache();
        CHECK_EQ(s.Registers().ReadReg(kModeCountReg, modes, 1), 1);
        CHECK_EQ(modes, 3);
        s.Bus().ClearCache();
        // Group bytes before the run.
        std::vector<EcsGroup> before;
        for (int i = 0; i < s.Bus().GetGroupCount() && i < kEcsGroupTableSize; ++i) before.push_back(s.Bus().GetGroup(i));

        PrcRunOptions opt;
        opt.titlePath = std::string("C:\\WINDAS\\WinDAS\\") + pr.chassis + "\\" + pr.prc;
        std::string path = root + "/WinDAS/" + pr.chassis + "/" + pr.prc;
        PrcSimResult r = RunProcedureOnSim(s, path, opt);
        CHECK(r.status != PRC_RUN_LOAD_FAILED);
        CHECK(r.status != PRC_RUN_PRESS_LIMIT);
        CHECK(!r.writesCdcd);

        int lastMode = -1;
        for (const std::string& e : r.events)
            if (e.compare(0, 15, "HOST groupmode ") == 0) lastMode = std::atoi(e.c_str() + 15);
        std::printf("  %s on %s: status %d, last groupmode %d\n", pr.prc, pr.model, r.status, lastMode);
        CHECK(lastMode >= 0);   // the polarity step ran

        // +0x16 = last mode for groups with a nonzero +0x10; every other byte unchanged (+0x12 included).
        int touched = 0;
        for (int i = 0; i < (int)before.size(); ++i) {
            EcsGroup a = before[i], b = s.Bus().GetGroup(i);
            for (int k = 0; k < (int)sizeof(a.raw); ++k) {
                if (k == 0x16 && a.ArgBSource() != 0 && lastMode >= 0) {
                    CHECK_EQ((int)b.raw[k], lastMode & 0xFF);
                    ++touched;
                } else if (a.raw[k] != b.raw[k]) {
                    std::printf("  FAIL GRP %d byte +0x%02X changed %02X -> %02X\n", i, k, a.raw[k], b.raw[k]);
                    ++minitest::Failures();
                }
            }
        }
        std::printf("    groups with a nonzero +0x10: %d\n", touched);

        std::string text = PrcGoldenText(pr.prc, pr.model, opt, r, s.WinLog());
        fs::path gp = fs::path("tests/integ/golden/prc") / (fs::path(pr.prc).stem().string() + "_" + pr.model + ".txt");
        if (update || !fs::exists(gp, ec)) {
            std::ofstream f(gp, std::ios::binary | std::ios::trunc);
            f.write(text.data(), (std::streamsize)text.size());
            std::printf("  golden %s: generated\n", gp.string().c_str());
        } else if (PolReadBin(gp) != text) {
            std::printf("  FAIL golden %s differs\n", gp.string().c_str());
            ++minitest::Failures();
        }
    }
}
