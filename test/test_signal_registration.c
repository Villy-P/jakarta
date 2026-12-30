#include "test.h"
#include "core.h"
#include <signal.h>

void test_signal_registration(void) {
    struct sigaction original, installed;
    CHECK(sigaction(SIGSEGV, nullptr, &original) == 0);
    install_seg_fault_handler();
    CHECK(sigaction(SIGSEGV, nullptr, &installed) == 0);
    CHECK(sigaction(SIGSEGV, &original, nullptr) == 0);
    CHECK(installed.sa_flags & SA_SIGINFO);
    CHECK(installed.sa_sigaction == handle_seg_fault);
}
