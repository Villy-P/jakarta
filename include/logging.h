#pragma once 

#include <stdio.h>

typedef enum {
    LOG_TRACE,
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
} LogLevel;

typedef struct {
    FILE* ast;
    FILE* main;
} LogFiles;

extern LogFiles logs;

void setup_logs(void);
void cleanup_logs(void);
void log_msg(FILE* file, LogLevel level, const char* format, ...);
