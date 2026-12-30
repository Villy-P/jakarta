#include "test.h"
#include "logging.h"
#include <string.h>
#include <unistd.h>

static void check_log(const char* path, const char* message) {
    FILE* file = fopen(path, "r");
    CHECK(file);
    char line[256];
    CHECK(fgets(line, sizeof(line), file));
    CHECK(strstr(line, message));
    CHECK(fgetc(file) == EOF && feof(file));
    CHECK(fclose(file) == 0);
    CHECK(remove(path) == 0);
}

void test_logging(void) {
    setup_logs();
    CHECK(logs.main && logs.ast);
    log_msg(logs.main, LOG_INFO, "reading %s", "input.jk");
    log_msg(logs.ast, LOG_DEBUG, "nodes: %d", 42);
    cleanup_logs();
    CHECK(!logs.main && !logs.ast);
    log_msg(logs.main, LOG_ERROR, "ignored");
    cleanup_logs();
    check_log("logs/main.log", "[INFO] reading input.jk\n");
    check_log("logs/ast.log", "[DEBUG] nodes: 42\n");
    CHECK(rmdir("logs") == 0);
}
