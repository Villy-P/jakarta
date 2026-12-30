#include "test.h"
#include "error-handling.h"
#include <string.h>
#include <unistd.h>

void test_diagnostics(void) {
    Token token = {.line = 3, .col = 7};
    ds_string flag;
    CHECK(ds_string_init(&token.file_name, "missing.jk") == DS_STATUS_OK);
    CHECK(ds_string_init(&flag, "-x") == DS_STATUS_OK);
    CompileError* missing = error_invalid_file_name(&token.file_name);
    CompileError* unexpected = error_unexpected_cli_argument(&flag);
    CompileError* location = error_invalid_file_location(&flag);
    CHECK(missing->kind == ERR_INVALID_FILE_NAME);
    CHECK(unexpected->kind == ERR_UNEXPECTED_CLI_ARGUMENT);
    CHECK(unexpected->severity == SEVERITY_ERROR);
    unexpected->token = &token;

    ds_compile_error_ptr_array errors;
    ds_compile_error_ptr_array_init_default(&errors);
    ds_compile_error_ptr_array_push(&errors, missing);
    ds_compile_error_ptr_array_push(&errors, unexpected);
    ds_compile_error_ptr_array_push(&errors, location);

    FILE* capture = tmpfile();
    CHECK(capture);
    CHECK(fflush(stdout) == 0);
    int saved = dup(STDOUT_FILENO);
    CHECK(saved >= 0);
    CHECK(dup2(fileno(capture), STDOUT_FILENO) >= 0);
    print_all_errors(&errors);
    CHECK(fflush(stdout) == 0);
    CHECK(dup2(saved, STDOUT_FILENO) >= 0);
    CHECK(close(saved) == 0);

    rewind(capture);
    char output[1024] = {};
    CHECK(fread(output, 1, sizeof(output) - 1, capture) > 0);
    CHECK(fclose(capture) == 0);
    const char* first = strstr(output, "File missing.jk does not exist");
    const char* second = strstr(output, "missing.jk:3:7: Error: Unexpected argument -x");
    const char* third = strstr(output, "No file argument found for -x");
    CHECK(first && second && third && first < second && second < third);

    free(missing);
    free(unexpected);
    free(location);
    ds_compile_error_ptr_array_deinit(&errors);
    ds_string_deinit(&flag);
    ds_string_deinit(&token.file_name);
}
