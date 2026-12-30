#include "source.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

bool load_source_file(const ds_string* path, SourceFile* file) {
    FILE* input = fopen(path->data, "rb");
    if (!input) {
        return false;
    }

    size_t capacity = 4096;
    size_t length = 0;
    char* data = malloc(capacity);
    if (!data) {
        goto fail;
    }

    for (;;) {
        length += fread(data + length, 1, capacity - length, input);
        if (ferror(input)) {
            goto fail;
        }
        if (feof(input)) {
            break;
        }
        if (capacity > SIZE_MAX / 2) {
            errno = EOVERFLOW;
            goto fail;
        }
        capacity *= 2;
        char* grown = realloc(data, capacity);
        if (!grown) {
            goto fail;
        }
        data = grown;
    }

    fclose(input);
    data[length] = '\0';
    *file = (SourceFile){path, data, length};
    return true;

fail:
    int error = errno;
    fclose(input);
    free(data);
    errno = error;
    return false;
}

void process_file(const SourceFile* file) {
    (void)file;
}
