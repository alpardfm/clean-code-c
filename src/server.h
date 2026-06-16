#ifndef SERVER_H
#define SERVER_H

#include "service.h"
#include "shared.h"

/** Start the HTTP server. Blocks until terminated. */
void server_start(int port, TaskService *service, Logger *logger);

#endif
