#pragma once

#include "ds_string.h"

#include <stddef.h>

typedef struct {
    const ds_string* path; // Borrowed from the CLI arguments.
    char* data;
    size_t length;
} SourceFile;

// On success, the caller owns data and must free it.
bool load_source_file(const ds_string* path, SourceFile* file);
void process_file(const SourceFile* file);
