#ifndef HANDLER_H
#define HANDLER_H

#include "service.h"

/** HTTP response struct. */
typedef struct {
    int status_code;
    char body[4096];
} HttpResponse;

/** Handle /tasks requests. */
HttpResponse handler_handle_tasks(TaskService *service, const char *method, const char *body);

/** Handle /tasks/{id} requests. */
HttpResponse handler_handle_task_by_id(TaskService *service, const char *method, const char *task_id, const char *body);

#endif
