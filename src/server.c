#include "server.h"
#include "handler.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFFER_SIZE 8192

/* --- Private helpers --- */

static void send_response(int client_fd, int status_code, const char *body) {
    const char *status_text;
    switch (status_code) {
        case 200: status_text = "OK"; break;
        case 201: status_text = "Created"; break;
        case 204: status_text = "No Content"; break;
        case 400: status_text = "Bad Request"; break;
        case 404: status_text = "Not Found"; break;
        case 405: status_text = "Method Not Allowed"; break;
        default: status_text = "Internal Server Error"; break;
    }

    char response[BUFFER_SIZE];
    int body_len = (body && body[0]) ? (int)strlen(body) : 0;

    snprintf(response, sizeof(response),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n%s",
        status_code, status_text, body_len, body ? body : "");

    write(client_fd, response, strlen(response));
}

/* Route request — does one thing: routing. */
static void route_request(int client_fd, const char *method, const char *path, const char *body, TaskService *service) {
    HttpResponse resp;

    if (strcmp(path, "/health") == 0) {
        send_response(client_fd, 200, "{\"status\":\"healthy\"}");
        return;
    }

    if (strcmp(path, "/tasks") == 0) {
        resp = handler_handle_tasks(service, method, body);
    } else if (strncmp(path, "/tasks/", 7) == 0) {
        const char *task_id = path + 7;
        resp = handler_handle_task_by_id(service, method, task_id, body);
    } else {
        resp.status_code = 404;
        snprintf(resp.body, sizeof(resp.body), "{\"error\":\"Not found\"}");
    }

    send_response(client_fd, resp.status_code, resp.body);
}

/* Parse HTTP request line and body. */
static void handle_client(int client_fd, TaskService *service) {
    char buffer[BUFFER_SIZE] = {0};
    read(client_fd, buffer, sizeof(buffer) - 1);

    /* Parse request line */
    char method[16] = {0};
    char path[256] = {0};
    sscanf(buffer, "%15s %255s", method, path);

    /* Find body (after \r\n\r\n) */
    const char *body = strstr(buffer, "\r\n\r\n");
    body = body ? body + 4 : "";

    route_request(client_fd, method, path, body, service);
    close(client_fd);
}

void server_start(int port, TaskService *service, Logger *logger) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        logger->error(logger, "Failed to create socket");
        return;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        logger->error(logger, "Failed to bind");
        close(server_fd);
        return;
    }

    if (listen(server_fd, 128) < 0) {
        logger->error(logger, "Failed to listen");
        close(server_fd);
        return;
    }

    char msg[128];
    snprintf(msg, sizeof(msg), "Server listening on port %d", port);
    logger->info(logger, msg);

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) continue;
        handle_client(client_fd, service);
    }
}
