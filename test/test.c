#include "test.h"

#include <fcntl.h>
#include <unistd.h>

int main(void) {
    // Isolate generated source files and logs from the developer's working tree.
    int cwd = open(".", O_RDONLY | O_DIRECTORY);
    CHECK(cwd >= 0);
    char directory[] = "/tmp/jakarta-test-XXXXXX";
    CHECK(mkdtemp(directory));
    CHECK(chdir(directory) == 0);

    test_cli();
    test_source();
    test_diagnostics();
    test_logging();
    test_signal_registration();

    CHECK(fchdir(cwd) == 0);
    CHECK(close(cwd) == 0);
    CHECK(rmdir(directory) == 0);
    puts("Passed CLI, source loading, diagnostics, logging and signal registration tests.");
    return EXIT_SUCCESS;
}
