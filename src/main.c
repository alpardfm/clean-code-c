#include "config.h"
#include "repository.h"
#include "service.h"
#include "server.h"
#include "shared.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 * Entry point: wires all dependencies following Dependency Inversion Principle.
 * High-level module (main) creates concrete implementations and injects them.
 */
int main(void) {
    srand((unsigned)time(NULL));

    AppConfig config = config_load();
    Logger *logger = logger_create("CLEAN-CODE-C");

    /* Dependency Injection: each layer receives its dependencies. */
    TaskRepository *repository = repository_create_inmemory();
    TaskService *service = service_create(repository, logger);

    char msg[128];
    snprintf(msg, sizeof(msg), "Server starting on port %d", config.port);
    logger->info(logger, msg);

    server_start(config.port, service, logger);

    /* Cleanup (unreachable in practice, but good practice). */
    service_destroy(service);
    repository_destroy(repository);
    logger_destroy(logger);

    return 0;
}
