#include "service.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

TaskService *service_create(TaskRepository *repository, Logger *logger) {
    TaskService *service = (TaskService *)calloc(1, sizeof(TaskService));
    service->repository = repository;
    service->logger = logger;
    return service;
}

void service_destroy(TaskService *service) {
    free(service);
}

/**
 * Validate input and create a new task.
 * Each function does one thing at one level of abstraction.
 */
DomainError service_create_task(TaskService *service, const CreateTaskRequest *request, Task *out) {
    DomainError err = validate_create_request(request);
    if (err != DOMAIN_OK) return err;

    create_task_entity(request, out);

    err = service->repository->create(service->repository, out);
    if (err != DOMAIN_OK) return err;

    char msg[512];
    snprintf(msg, sizeof(msg), "Task created: id=%s title=%s", out->id, out->title);
    service->logger->info(service->logger, msg);

    return DOMAIN_OK;
}

/** Retrieve a single task — does one thing. */
DomainError service_get_task_by_id(TaskService *service, const char *id, Task *out) {
    return service->repository->find_by_id(service->repository, id, out);
}

/** Retrieve all tasks. */
DomainError service_get_all_tasks(TaskService *service, Task *out, int *count) {
    return service->repository->find_all(service->repository, out, count);
}

/**
 * Validate input, then update.
 * Creates a new Task struct — original not mutated (pass by value semantics).
 */
DomainError service_update_task(TaskService *service, const char *id, const UpdateTaskRequest *request, Task *out) {
    DomainError err = validate_update_request(request);
    if (err != DOMAIN_OK) return err;

    Task existing;
    err = service->repository->find_by_id(service->repository, id, &existing);
    if (err != DOMAIN_OK) return err;

    /* Create updated task — new struct, no mutation of original. */
    Task updated = {0};
    strncpy(updated.id, existing.id, TASK_ID_LEN - 1);
    updated.id[TASK_ID_LEN - 1] = '\0';
    strncpy(updated.title, request->title, TASK_TITLE_LEN - 1);
    updated.title[TASK_TITLE_LEN - 1] = '\0';
    strncpy(updated.description, request->description, TASK_DESC_LEN - 1);
    updated.description[TASK_DESC_LEN - 1] = '\0';
    strncpy(updated.status, request->status, TASK_STATUS_LEN - 1);
    updated.status[TASK_STATUS_LEN - 1] = '\0';
    strncpy(updated.created_at, existing.created_at, TASK_TIME_LEN - 1);
    updated.created_at[TASK_TIME_LEN - 1] = '\0';

    time_t now = time(NULL);
    strftime(updated.updated_at, TASK_TIME_LEN, "%Y-%m-%dT%H:%M:%SZ", gmtime(&now));

    err = service->repository->update(service->repository, &updated);
    if (err != DOMAIN_OK) return err;

    *out = updated;

    char msg[256];
    snprintf(msg, sizeof(msg), "Task updated: id=%s", id);
    service->logger->info(service->logger, msg);

    return DOMAIN_OK;
}

/** Remove a task by ID. */
DomainError service_delete_task(TaskService *service, const char *id) {
    DomainError err = service->repository->delete(service->repository, id);
    if (err != DOMAIN_OK) return err;

    char msg[256];
    snprintf(msg, sizeof(msg), "Task deleted: id=%s", id);
    service->logger->info(service->logger, msg);

    return DOMAIN_OK;
}
