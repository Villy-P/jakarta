#include "logging.h"

#include <errno.h>
#include <stdarg.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#ifdef _WIN32
#include <io.h>
#else
#include <sys/time.h>
#endif

LogFiles logs;

static const char* level_names[] = {"TRACE", "DEBUG", "INFO", "WARN", "ERROR"};

static FILE* open_log_file(const char* path) {
    FILE* file = fopen(path, "w");
    if (file == NULL) {
        fprintf(stderr, "Failed to open log file %s: %s\n", path, strerror(errno));
        return nullptr;
    }
    if (setvbuf(file, nullptr, _IONBF, 0) != 0) {
        fprintf(stderr, "Failed to set unbuffered mode for %s\n", path);
    }
    return file;
}

void setup_logs(void) {
    struct stat sta = {0};
    if (stat("logs", &sta) == -1) {
        const int mkdir_mode = 0755;
#ifdef _WIN32
        if (_mkdir("logs") != 0) {
#else
        if (mkdir("logs", mkdir_mode) != 0) {
#endif
            fprintf(stderr, "Failed to create 'logs' directory: %s\n", strerror(errno));
            return;
        }
    }

    logs.ast = open_log_file("logs/ast.log");
    logs.main = open_log_file("logs/main.log");
}

void cleanup_logs(void) {
    if (logs.ast != NULL && fclose(logs.ast) != 0) {
        fprintf(stderr, "Failed to close ast log file: %s\n", strerror(errno));
    }
    if (logs.main != NULL && fclose(logs.main) != 0) {
        fprintf(stderr, "Failed to close main log file: %s\n", strerror(errno));
    }
    logs.ast = nullptr;
    logs.main = nullptr;
}

void log_msg(FILE* file, LogLevel level, const char* format, ...) {
    if (file == NULL) {
        return;
    }

    struct timeval timev;
    gettimeofday(&timev, NULL);

    struct tm time_info;
#ifdef _WIN32
    time_t raw_time = (time_t)timev.tv_sec;
    localtime_s(&time_info, &raw_time);
#else
    localtime_r(&timev.tv_sec, &time_info);
#endif

    char time_str[32];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", &time_info);

    va_list args;
    va_start(args, format);

    fprintf(file, "[%s] [%s] ", time_str, level_names[level]);
    vfprintf(file, format, args);
    fprintf(file, "\n");

    va_end(args);
}
