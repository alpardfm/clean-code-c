#include "repository.h"
#include <stdlib.h>
#include <string.h>

/**
 * In-memory storage — private struct (encapsulation via opaque pointer).
 * Thread safety would require a mutex in production.
 */
typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} InMemoryData;

/* --- Each function does one thing --- */

static DomainError inmemory_create(TaskRepository *self, const Task *task) {
    InMemoryData *data = (InMemoryData *)self->data;
    if (data->count >= MAX_TASKS) {
        return DOMAIN_ERR_VALIDATION;
    }
    data->tasks[data->count] = *task;
    data->count++;
    return DOMAIN_OK;
}

static DomainError inmemory_find_by_id(TaskRepository *self, const char *id, Task *out) {
    InMemoryData *data = (InMemoryData *)self->data;
    for (int i = 0; i < data->count; i++) {
        if (strcmp(data->tasks[i].id, id) == 0) {
            *out = data->tasks[i];
            return DOMAIN_OK;
        }
    }
    return DOMAIN_ERR_NOT_FOUND;
}

static DomainError inmemory_find_all(TaskRepository *self, Task *out, int *count) {
    InMemoryData *data = (InMemoryData *)self->data;
    /* Copy to output — no shared mutable state exposed. */
    for (int i = 0; i < data->count; i++) {
        out[i] = data->tasks[i];
    }
    *count = data->count;
    return DOMAIN_OK;
}

static DomainError inmemory_update(TaskRepository *self, const Task *task) {
    InMemoryData *data = (InMemoryData *)self->data;
    for (int i = 0; i < data->count; i++) {
        if (strcmp(data->tasks[i].id, task->id) == 0) {
            data->tasks[i] = *task;
            return DOMAIN_OK;
        }
    }
    return DOMAIN_ERR_NOT_FOUND;
}

static DomainError inmemory_delete(TaskRepository *self, const char *id) {
    InMemoryData *data = (InMemoryData *)self->data;
    for (int i = 0; i < data->count; i++) {
        if (strcmp(data->tasks[i].id, id) == 0) {
            /* Shift remaining elements */
            for (int j = i; j < data->count - 1; j++) {
                data->tasks[j] = data->tasks[j + 1];
            }
            data->count--;
            return DOMAIN_OK;
        }
    }
    return DOMAIN_ERR_NOT_FOUND;
}

TaskRepository *repository_create_inmemory(void) {
    TaskRepository *repo = (TaskRepository *)calloc(1, sizeof(TaskRepository));
    InMemoryData *data = (InMemoryData *)calloc(1, sizeof(InMemoryData));

    repo->create = inmemory_create;
    repo->find_by_id = inmemory_find_by_id;
    repo->find_all = inmemory_find_all;
    repo->update = inmemory_update;
    repo->delete = inmemory_delete;
    repo->data = data;

    return repo;
}

void repository_destroy(TaskRepository *repo) {
    if (repo) {
        free(repo->data);
        free(repo);
    }
}
