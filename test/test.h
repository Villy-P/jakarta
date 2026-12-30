#pragma once

#include <stdio.h>
#include <stdlib.h>

// Keep checks active in release builds.
#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "%s:%d: %s failed\n", __func__, __LINE__, #condition); \
            exit(EXIT_FAILURE);                                                 \
        }                                                                       \
    } while (0)

void test_cli(void);
void test_source(void);
void test_diagnostics(void);
void test_logging(void);
void test_signal_registration(void);
