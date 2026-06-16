#include "shared.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void console_info(Logger *self, const char *message) {
    time_t now = time(NULL);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    printf("[%s] %s INFO: %s\n", self->prefix, timestamp, message);
}

static void console_error(Logger *self, const char *message) {
    time_t now = time(NULL);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    fprintf(stderr, "[%s] %s ERROR: %s\n", self->prefix, timestamp, message);
}

static void console_warn(Logger *self, const char *message) {
    time_t now = time(NULL);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    fprintf(stderr, "[%s] %s WARN: %s\n", self->prefix, timestamp, message);
}

Logger *logger_create(const char *prefix) {
    Logger *logger = (Logger *)calloc(1, sizeof(Logger));
    strncpy(logger->prefix, prefix, sizeof(logger->prefix) - 1);
    logger->info = console_info;
    logger->error = console_error;
    logger->warn = console_warn;
    return logger;
}

void logger_destroy(Logger *logger) {
    free(logger);
}
