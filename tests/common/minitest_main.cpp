#include "minitest.h"
int main() {
    int n = 0;
    for (auto& c : minitest::Registry()) {
        int before = minitest::Failures();
        c.fn();
        std::printf("%s %s\n", minitest::Failures() == before ? "ok  " : "FAIL", c.name);
        ++n;
    }
    std::printf("%d tests, %d failed checks\n", n, minitest::Failures());
    return minitest::Failures() ? 1 : 0;
}
