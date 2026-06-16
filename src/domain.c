#include "domain.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* --- Private helper: generate UUID-like ID --- */
static void generate_id(char *out, size_t len) {
    /* Simple pseudo-random ID. In production, use a proper UUID library. */
    snprintf(out, len, "%08x-%04x-%04x-%04x-%012lx",
             (unsigned)rand(), rand() % 0xFFFF, rand() % 0xFFFF,
             rand() % 0xFFFF, (unsigned long)time(NULL));
}

/* --- Private helper: get current ISO timestamp --- */
static void get_timestamp(char *out, size_t len) {
    time_t now = time(NULL);
    struct tm *tm_info = gmtime(&now);
    strftime(out, len, "%Y-%m-%dT%H:%M:%SZ", tm_info);
}

bool task_status_is_valid(const char *status) {
    return (strcmp(status, TASK_STATUS_PENDING) == 0 ||
            strcmp(status, TASK_STATUS_IN_PROGRESS) == 0 ||
            strcmp(status, TASK_STATUS_COMPLETED) == 0);
}

DomainError validate_create_request(const CreateTaskRequest *request) {
    if (request->title[0] == '\0') {
        return DOMAIN_ERR_VALIDATION;
    }
    /* Check if title is only whitespace */
    const char *p = request->title;
    while (*p == ' ' || *p == '\t') p++;
    if (*p == '\0') {
        return DOMAIN_ERR_VALIDATION;
    }
    return DOMAIN_OK;
}

DomainError validate_update_request(const UpdateTaskRequest *request) {
    if (request->title[0] == '\0') {
        return DOMAIN_ERR_VALIDATION;
    }
    const char *p = request->title;
    while (*p == ' ' || *p == '\t') p++;
    if (*p == '\0') {
        return DOMAIN_ERR_VALIDATION;
    }
    if (!task_status_is_valid(request->status)) {
        return DOMAIN_ERR_VALIDATION;
    }
    return DOMAIN_OK;
}

void create_task_entity(const CreateTaskRequest *request, Task *out) {
    generate_id(out->id, TASK_ID_LEN);
    strncpy(out->title, request->title, TASK_TITLE_LEN - 1);
    out->title[TASK_TITLE_LEN - 1] = '\0';
    strncpy(out->description, request->description, TASK_DESC_LEN - 1);
    out->description[TASK_DESC_LEN - 1] = '\0';
    strncpy(out->status, TASK_STATUS_PENDING, TASK_STATUS_LEN - 1);
    out->status[TASK_STATUS_LEN - 1] = '\0';
    get_timestamp(out->created_at, TASK_TIME_LEN);
    strncpy(out->updated_at, out->created_at, TASK_TIME_LEN - 1);
    out->updated_at[TASK_TIME_LEN - 1] = '\0';
}
