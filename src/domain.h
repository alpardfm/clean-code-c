#ifndef DOMAIN_H
#define DOMAIN_H

/**
 * Domain entities, constants, validation, and errors.
 *
 * Header file acts as the "interface" in C.
 * Consumers depend on this header, not on the .c implementation.
 * This IS Dependency Inversion in C.
 */

#include <stdbool.h>

/* Searchable, meaningful constants — no magic strings/numbers. */
#define TASK_STATUS_PENDING     "pending"
#define TASK_STATUS_IN_PROGRESS "in_progress"
#define TASK_STATUS_COMPLETED   "completed"

#define TASK_ID_LEN       37  /* UUID + null terminator */
#define TASK_TITLE_LEN    256
#define TASK_DESC_LEN     1024
#define TASK_STATUS_LEN   20
#define TASK_TIME_LEN     32

/* Error codes — enum for exhaustive handling. */
typedef enum {
    DOMAIN_OK = 0,
    DOMAIN_ERR_NOT_FOUND,
    DOMAIN_ERR_VALIDATION,
} DomainError;

/**
 * Task entity. Immutable by convention — pass by value or const pointer.
 * Field names are clear — no redundant prefixes.
 */
typedef struct {
    char id[TASK_ID_LEN];
    char title[TASK_TITLE_LEN];
    char description[TASK_DESC_LEN];
    char status[TASK_STATUS_LEN];
    char created_at[TASK_TIME_LEN];
    char updated_at[TASK_TIME_LEN];
} Task;

/**
 * Request DTOs — structs instead of multiple parameters.
 * Keeps function signatures clean (2 or fewer arguments).
 */
typedef struct {
    char title[TASK_TITLE_LEN];
    char description[TASK_DESC_LEN];
} CreateTaskRequest;

typedef struct {
    char title[TASK_TITLE_LEN];
    char description[TASK_DESC_LEN];
    char status[TASK_STATUS_LEN];
} UpdateTaskRequest;

/* --- Validation: each function does one thing --- */

/** Encapsulates conditional — checks "is valid" not "is not invalid". */
bool task_status_is_valid(const char *status);

/** Validate create request. Does one thing only. */
DomainError validate_create_request(const CreateTaskRequest *request);

/** Validate update request. Does one thing only. */
DomainError validate_update_request(const UpdateTaskRequest *request);

/** Create a new Task entity. Pure function — fills output struct. */
void create_task_entity(const CreateTaskRequest *request, Task *out);

#endif
