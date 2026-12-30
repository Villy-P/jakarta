#include "test.h"
#include "cli.h"
#include "error-handling.h"

void test_cli(void) {
    struct {
        char* argv[10];
        const char* input;
        const char* output;
        const char* missing;
    } cases[] = {
        {{"jakarta", "-f", "a.jk"}, "a.jk", nullptr, nullptr},
        {{"jakarta", "-o", "out", "-f", "a b.jk"}, "a b.jk", "out", nullptr},
        {{"jakarta", "-f", "a", "-f", "b", "-o", "c", "-o", "d"}, "b", "d", nullptr},
        {{"jakarta"}, nullptr, nullptr, "-f"},
        {{"jakarta", "-o", "out"}, nullptr, "out", "-f"},
        {{"jakarta", "-f"}, nullptr, nullptr, "-f"},
        {{"jakarta", "-f", "a", "-o"}, "a", nullptr, "-o"},
    };

    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        CmdArgs args = {};
        SharedCompilerState state = {};
        ds_compile_error_ptr_array_init_default(&state.errors);
        int argc = 0;
        while (cases[i].argv[argc]) {
            ++argc;
        }
        parse_args(argc, cases[i].argv, &args, &state);

        CHECK(cases[i].input ? ds_string_equals_cstr(&args.input_file, cases[i].input)
                             : !args.input_file.data);
        CHECK(cases[i].output ? ds_string_equals_cstr(&args.output_file, cases[i].output)
                              : !args.output_file.data);
        CHECK(state.errors.length == (cases[i].missing ? 1u : 0u));
        if (cases[i].missing) {
            CompileError* error = ds_compile_error_ptr_array_get(&state.errors, 0);
            CHECK(error->kind == ERR_INVALID_FILE_LOCATION);
            CHECK(ds_string_equals_cstr(error->data.invalid_file_location.arg_name,
                                        cases[i].missing));
            free(error);
        }
        ds_compile_error_ptr_array_deinit(&state.errors);
        ds_string_deinit(&args.input_file);
        ds_string_deinit(&args.output_file);
    }
}
