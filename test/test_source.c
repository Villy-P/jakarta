#include "test.h"
#include "source.h"
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void test_source(void) {
    ds_string path;
    CHECK(ds_string_init(&path, "source file.jk") == DS_STATUS_OK);
    SourceFile file = {};
    CHECK(!load_source_file(&path, &file));
    CHECK(errno == ENOENT);

    // Exercise a read error after a successful open on Linux.
    CHECK(mkdir(path.data, 0700) == 0);
    CHECK(!load_source_file(&path, &file));
    CHECK(rmdir(path.data) == 0);

    unsigned char bytes[16385];
    for (size_t i = 0; i < sizeof(bytes); ++i) {
        bytes[i] = (unsigned char)i; // Includes embedded NULs.
    }
    const size_t sizes[] = {0, 1, 4095, 4096, 4097, sizeof(bytes)};
    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
        size_t size = sizes[i];
        FILE* input = fopen(path.data, "wb");
        CHECK(input);
        CHECK(fwrite(bytes, 1, size, input) == size);
        CHECK(fclose(input) == 0);

        CHECK(load_source_file(&path, &file));
        CHECK(file.path == &path);
        CHECK(file.length == size);
        CHECK(file.data && memcmp(file.data, bytes, size) == 0);
        CHECK(file.data[size] == '\0');
        free(file.data);
    }
    CHECK(remove(path.data) == 0);
    ds_string_deinit(&path);
}
