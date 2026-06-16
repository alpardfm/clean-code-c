#include "config.h"
#include <stdlib.h>

AppConfig config_load(void) {
    AppConfig config;
    const char *port_env = getenv("APP_PORT");

    config.port = (port_env != NULL) ? atoi(port_env) : DEFAULT_PORT;
    if (config.port <= 0) {
        config.port = DEFAULT_PORT;
    }

    return config;
}
