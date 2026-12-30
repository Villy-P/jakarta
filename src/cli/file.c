#include "cli.h"

void set_input_file(CmdArgs* args, ds_string value) {
    ds_string_deinit(&args->input_file);
    args->input_file = value;
}

void set_output_file(CmdArgs* args, ds_string value) {
    ds_string_deinit(&args->output_file);
    args->output_file = value;
}
