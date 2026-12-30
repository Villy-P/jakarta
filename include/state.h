#pragma once

#include "ds_string.h"

#include "ds/containers.h"

typedef struct {
    const ds_string* file_name;
    ds_compile_error_ptr_array errors;
} SharedCompilerState;
