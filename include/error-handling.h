#pragma once

#include "ds_string.h"

#include "ds/containers.h"
#include "lexer.h"
#include <stddef.h>

typedef enum {
    ERR_INVALID_FILE_LOCATION,
    ERR_INVALID_FILE_NAME,
    ERR_UNEXPECTED_CLI_ARGUMENT,
} ErrorKind;

typedef enum {
    SEVERITY_INTERNAL,
    SEVERITY_ERROR,
    SEVERITY_WARNING
} Severity;

typedef struct CompilerErrorDef {
    ErrorKind kind;
    Severity severity;
    Token* token;   

    // Diagnostic strings are borrowed until the errors are printed.
    union {
        struct {
            const ds_string* arg_name;
        } invalid_file_location;

        struct {
            const ds_string* file_name;
        } invalid_file_name;

        struct {
            const ds_string* arg_name;
        } unexpected_cli_argument;
    } data;
} CompileError;

CompileError* error_invalid_file_location(const ds_string* arg_name);
CompileError* error_invalid_file_name(const ds_string* file_name);
CompileError* error_unexpected_cli_argument(const ds_string* arg_name);

void print_compile_error(const CompileError* error);
void print_all_errors(ds_compile_error_ptr_array* arr);
