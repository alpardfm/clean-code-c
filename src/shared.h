#ifndef SHARED_H
#define SHARED_H

/**
 * Logger "interface" via function pointers.
 * Open/Closed: swap for syslog/file logger without modifying consumers.
 */

typedef struct Logger {
    void (*info)(struct Logger *self, const char *message);
    void (*error)(struct Logger *self, const char *message);
    void (*warn)(struct Logger *self, const char *message);
    char prefix[64];
} Logger;

/** Create a console logger. */
Logger *logger_create(const char *prefix);

/** Free logger resources. */
void logger_destroy(Logger *logger);

#endif
