// Wave 3 leftovers of the app area: the Service.cpp / ModelSelDlg.cpp static objects and
// CSgModeGuard's empty loop.
#include "minitest.h"
#include "app/app_files.h"
#include "app/app_globals.h"
#include "app/monitor_ops.h"
#include <string>

using namespace windas;

TEST(app_wave3_static_objects) {
    for (const std::string& m : g_regNameStrings.s) CHECK(m.empty());
    CModelDisplayTable& t = ModelDisplayTableObject();
    CHECK(&t == &ModelDisplayTableObject());
    CSgModeGuard guard;
    guard.EmptyLoop15(0);   // no effect, no crash
}
