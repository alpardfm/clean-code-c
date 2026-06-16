#ifndef REPOSITORY_H
#define REPOSITORY_H

/**
 * Task repository "interface" via function pointers.
 *
 * This is C's equivalent of an interface / trait / protocol.
 * Interface Segregation: only the functions actually needed.
 * Dependency Inversion: service depends on this struct of function pointers.
 * Open/Closed: swap implementation by changing function pointers.
 */

#include "domain.h"

#define MAX_TASKS 1024

/**
 * TaskRepository "interface" — struct of function pointers.
 * Any implementation that fills these pointers satisfies the contract.
 */
typedef struct TaskRepository {
    DomainError (*create)(struct TaskRepository *self, const Task *task);
    DomainError (*find_by_id)(struct TaskRepository *self, const char *id, Task *out);
    DomainError (*find_all)(struct TaskRepository *self, Task *out, int *count);
    DomainError (*update)(struct TaskRepository *self, const Task *task);
    DomainError (*delete)(struct TaskRepository *self, const char *id);
    /* Private data — opaque to consumers (encapsulation). */
    void *data;
} TaskRepository;

/**
 * Create an in-memory repository. Open/Closed: add file/DB repo without changing service.
 */
TaskRepository *repository_create_inmemory(void);

/** Free repository resources. */
void repository_destroy(TaskRepository *repo);

#endif
