#include "core.h"
#include "cli.h"
#include "ds/containers.h"
#include "ds_string.h"
#include "error-handling.h"
#include "logging.h"
#include "state.h"
#include "source.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    install_seg_fault_handler();
    setup_logs();

    SharedCompilerState state = {};
    ds_compile_error_ptr_array_init_default(&state.errors);

    CmdArgs args = {};
    parse_args(argc, argv, &args, &state);

    int status = EXIT_FAILURE;
    if (state.errors.length == 0) {
        state.file_name = &args.input_file;
        SourceFile file;
        if (load_source_file(state.file_name, &file)) {
            process_file(&file);
            free(file.data);
            status = EXIT_SUCCESS;
        } else {
            perror(state.file_name->data);
        }
    }

    print_all_errors(&state.errors);
    for (size_t i = 0; i < state.errors.length; ++i) {
        free(ds_compile_error_ptr_array_get(&state.errors, i));
    }
    ds_compile_error_ptr_array_deinit(&state.errors);
    ds_string_deinit(&args.input_file);
    ds_string_deinit(&args.output_file);
    cleanup_logs();
    return status;
}
