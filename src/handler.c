#include "handler.h"
#include <stdio.h>
#include <string.h>

/* --- Response helpers: each does one thing --- */

static HttpResponse json_success(int status, const char *data) {
    HttpResponse resp;
    resp.status_code = status;
    if (data && data[0] != '\0') {
        snprintf(resp.body, sizeof(resp.body), "{\"success\":true,\"data\":%s}", data);
    } else {
        resp.body[0] = '\0';
    }
    return resp;
}

static HttpResponse json_error(int status, const char *message) {
    HttpResponse resp;
    resp.status_code = status;
    snprintf(resp.body, sizeof(resp.body), "{\"success\":false,\"error\":\"%s\"}", message);
    return resp;
}

/* --- Simple JSON builder for Task --- */

static void task_to_json(const Task *task, char *out, size_t len) {
    snprintf(out, len,
        "{\"id\":\"%s\",\"title\":\"%s\",\"description\":\"%s\","
        "\"status\":\"%s\",\"created_at\":\"%s\",\"updated_at\":\"%s\"}",
        task->id, task->title, task->description,
        task->status, task->created_at, task->updated_at);
}

/* --- Minimal JSON parser for request body --- */

static int parse_json_field(const char *json, const char *key, char *out, size_t out_len) {
    char pattern[64];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    const char *found = strstr(json, pattern);
    if (!found) { out[0] = '\0'; return 0; }

    const char *colon = strchr(found + strlen(pattern), ':');
    if (!colon) { out[0] = '\0'; return 0; }

    const char *start = strchr(colon, '"');
    if (!start) { out[0] = '\0'; return 0; }
    start++;

    const char *end = strchr(start, '"');
    if (!end) { out[0] = '\0'; return 0; }

    size_t len = (size_t)(end - start);
    if (len >= out_len) len = out_len - 1;
    strncpy(out, start, len);
    out[len] = '\0';
    return 1;
}

/* --- Map domain errors to HTTP. Encapsulates conditional logic. --- */

static HttpResponse handle_domain_error(DomainError err) {
    switch (err) {
        case DOMAIN_ERR_NOT_FOUND:
            return json_error(404, "Task not found");
        case DOMAIN_ERR_VALIDATION:
            return json_error(400, "Validation failed");
        default:
            return json_error(500, "Internal server error");
    }
}

/* --- Handler functions: each does one thing --- */

static HttpResponse create_task(TaskService *service, const char *body) {
    CreateTaskRequest request = {0};
    parse_json_field(body, "title", request.title, TASK_TITLE_LEN);
    parse_json_field(body, "description", request.description, TASK_DESC_LEN);

    Task task;
    DomainError err = service_create_task(service, &request, &task);
    if (err != DOMAIN_OK) return handle_domain_error(err);

    char json[2048];
    task_to_json(&task, json, sizeof(json));
    return json_success(201, json);
}

static HttpResponse get_all_tasks(TaskService *service) {
    Task tasks[MAX_TASKS];
    int count = 0;
    DomainError err = service_get_all_tasks(service, tasks, &count);
    if (err != DOMAIN_OK) return handle_domain_error(err);

    char json[4096] = "[";
    for (int i = 0; i < count; i++) {
        char task_json[512];
        task_to_json(&tasks[i], task_json, sizeof(task_json));
        if (i > 0) strcat(json, ",");
        strcat(json, task_json);
    }
    strcat(json, "]");

    return json_success(200, json);
}

static HttpResponse get_task_by_id(TaskService *service, const char *id) {
    Task task;
    DomainError err = service_get_task_by_id(service, id, &task);
    if (err != DOMAIN_OK) return handle_domain_error(err);

    char json[512];
    task_to_json(&task, json, sizeof(json));
    return json_success(200, json);
}

static HttpResponse update_task(TaskService *service, const char *id, const char *body) {
    UpdateTaskRequest request = {0};
    parse_json_field(body, "title", request.title, TASK_TITLE_LEN);
    parse_json_field(body, "description", request.description, TASK_DESC_LEN);
    parse_json_field(body, "status", request.status, TASK_STATUS_LEN);

    Task task;
    DomainError err = service_update_task(service, id, &request, &task);
    if (err != DOMAIN_OK) return handle_domain_error(err);

    char json[512];
    task_to_json(&task, json, sizeof(json));
    return json_success(200, json);
}

static HttpResponse delete_task(TaskService *service, const char *id) {
    DomainError err = service_delete_task(service, id);
    if (err != DOMAIN_OK) return handle_domain_error(err);
    return json_success(204, "");
}

/* --- Public routing functions: no flags, pattern matching via strcmp --- */

HttpResponse handler_handle_tasks(TaskService *service, const char *method, const char *body) {
    if (strcmp(method, "GET") == 0) return get_all_tasks(service);
    if (strcmp(method, "POST") == 0) return create_task(service, body);
    return json_error(405, "Method not allowed");
}

HttpResponse handler_handle_task_by_id(TaskService *service, const char *method, const char *task_id, const char *body) {
    if (strcmp(method, "GET") == 0) return get_task_by_id(service, task_id);
    if (strcmp(method, "PUT") == 0) return update_task(service, task_id, body);
    if (strcmp(method, "DELETE") == 0) return delete_task(service, task_id);
    return json_error(405, "Method not allowed");
}
