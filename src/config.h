#ifndef CONFIG_H
#define CONFIG_H

/**
 * Application configuration.
 *
 * Uses meaningful, pronounceable names — not abbreviations.
 * Single Responsibility: only handles configuration loading.
 */

/* Searchable, meaningful constant — no magic numbers. */
#define DEFAULT_PORT 8080

typedef struct {
    int port;
} AppConfig;

/**
 * Load configuration from environment with sensible defaults.
 * Default values defined in one place.
 */
AppConfig config_load(void);

#endif
