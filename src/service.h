#ifndef SERVICE_H
#define SERVICE_H

/**
 * Task service: business logic layer.
 *
 * Single Responsibility: orchestrates business rules, delegates persistence.
 * Dependency Inversion: receives repository and logger via struct (constructor injection in C).
 */

#include "domain.h"
#include "repository.h"
#include "shared.h"

typedef struct {
    TaskRepository *repository;
    Logger *logger;
} TaskService;

/** Create a service with injected dependencies. */
TaskService *service_create(TaskRepository *repository, Logger *logger);

/** Free service resources (does NOT free injected deps). */
void service_destroy(TaskService *service);

/* --- Each function does one thing --- */

DomainError service_create_task(TaskService *service, const CreateTaskRequest *request, Task *out);
DomainError service_get_task_by_id(TaskService *service, const char *id, Task *out);
DomainError service_get_all_tasks(TaskService *service, Task *out, int *count);
DomainError service_update_task(TaskService *service, const char *id, const UpdateTaskRequest *request, Task *out);
DomainError service_delete_task(TaskService *service, const char *id);

#endif
