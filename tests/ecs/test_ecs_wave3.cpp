// Wave 3 leftovers of the ECS area: the port name table, CEcsPort::GetBuffers and the static log CFile.
#include "minitest.h"
#include "ecs/ecs_names.h"
#include "ecs/ecs_port.h"
#include <string>

using namespace windas;

TEST(ecs_wave3_port_names) {
    CHECK(g_ecsPortNames.name[0] == "NON");
    CHECK(g_ecsPortNames.name[1] == "COM1");
    CHECK(g_ecsPortNames.name[5] == "COM5");
    CHECK(g_ecsPortNames.name[6] == "END");
    CHECK(g_ecsPortNames.name[7].empty());
    CHECK(g_ecsPortNames.name[9].empty());
}

TEST(ecs_wave3_get_buffers_has_no_effect) {
    CEcsPort port;
    BYTE* send = nullptr;
    BYTE* recv = nullptr;
    port.GetBuffers(send, recv);   // the original's by-value parameters: nothing comes back
    CHECK(send == nullptr);
    CHECK(recv == nullptr);
}

TEST(ecs_wave3_log_capture_still_works) {
    std::string sink = "old";
    EcsSetLogCapture(&sink);
    EcsOpenLog();
    CHECK(sink.empty());
    CHECK_EQ(EcsIsLogging(), 1);
    EcsCloseLog();
    CHECK_EQ(EcsIsLogging(), 0);
    EcsSetLogCapture(nullptr);
}
