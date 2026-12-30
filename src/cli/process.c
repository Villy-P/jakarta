#include "cli.h"
#include "error-handling.h"
#include <stdio.h>
#include <stdlib.h>

static const ds_string input_flag = {"-f", 2, 3};
static const ds_string output_flag = {"-o", 2, 3};

void parse_args(int argc, char* argv[], CmdArgs* args, SharedCompilerState* state) {
    for (int i = 1; i < argc; ++i) {
        const ds_string* flag;
        if (ds_string_equals_cstr(&input_flag, argv[i])) {
            flag = &input_flag;
        } else if (ds_string_equals_cstr(&output_flag, argv[i])) {
            flag = &output_flag;
        } else {
            continue;
        }

        if (++i == argc) {
            ds_compile_error_ptr_array_push(&state->errors, error_invalid_file_location(flag));
            return;
        }

        ds_string value = {};
        if (ds_string_init(&value, argv[i]) != DS_STATUS_OK) {
            fprintf(stderr, "Fatal: could not allocate file path for %s.\n", flag->data);
            exit(EXIT_FAILURE);
        }
        if (flag == &input_flag) {
            set_input_file(args, value);
        } else {
            set_output_file(args, value);
        }
    }

    if (!args->input_file.data) {
        ds_compile_error_ptr_array_push(&state->errors, error_invalid_file_location(&input_flag));
    }
}
