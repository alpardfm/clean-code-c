#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "config.h"
#include "domain.h"
#include "repository.h"
#include "service.h"
#include "shared.h"

/**
 * Minimal test framework — single concept per test.
 * Each test is isolated with fresh service instance.
 */

static int tests_passed = 0;
static int tests_failed = 0;

#define ASSERT(condition, message) do { \
    if (!(condition)) { \
        printf("  FAIL: %s\n", message); \
        tests_failed++; \
        return; \
    } \
} while(0)

#define TEST(name) static void name(void)
#define RUN_TEST(name) do { \
    printf("  %s...", #name); \
    name(); \
    if (tests_failed == prev_failed) { printf(" OK\n"); tests_passed++; } \
    prev_failed = tests_failed; \
} while(0)

/* Silent logger for tests. */
static void noop_log(Logger *self, const char *msg) { (void)self; (void)msg; }

static Logger *create_silent_logger(void) {
    Logger *l = (Logger *)calloc(1, sizeof(Logger));
    l->info = noop_log;
    l->error = noop_log;
    l->warn = noop_log;
    return l;
}

/* Fresh service per test — no shared state. */
typedef struct {
    TaskRepository *repo;
    TaskService *service;
    Logger *logger;
} TestFixture;

static TestFixture setup(void) {
    TestFixture f;
    f.repo = repository_create_inmemory();
    f.logger = create_silent_logger();
    f.service = service_create(f.repo, f.logger);
    return f;
}

static void teardown(TestFixture *f) {
    service_destroy(f->service);
    repository_destroy(f->repo);
    logger_destroy(f->logger);
}

/* --- Single concept per test --- */

TEST(test_create_task_with_valid_input) {
    TestFixture f = setup();
    CreateTaskRequest req = {0};
    strncpy(req.title, "Write tests", TASK_TITLE_LEN);
    strncpy(req.description, "Cover all", TASK_DESC_LEN);

    Task task;
    DomainError err = service_create_task(f.service, &req, &task);

    ASSERT(err == DOMAIN_OK, "expected no error");
    ASSERT(strcmp(task.title, "Write tests") == 0, "title mismatch");
    ASSERT(strcmp(task.description, "Cover all") == 0, "description mismatch");
    ASSERT(strcmp(task.status, TASK_STATUS_PENDING) == 0, "status should be pending");
    ASSERT(task.id[0] != '\0', "id should not be empty");
    teardown(&f);
}

TEST(test_create_task_fails_for_empty_title) {
    TestFixture f = setup();
    CreateTaskRequest req = {0};  /* empty title */

    Task task;
    DomainError err = service_create_task(f.service, &req, &task);

    ASSERT(err == DOMAIN_ERR_VALIDATION, "expected validation error");
    teardown(&f);
}

TEST(test_create_task_fails_for_blank_title) {
    TestFixture f = setup();
    CreateTaskRequest req = {0};
    strncpy(req.title, "   ", TASK_TITLE_LEN);

    Task task;
    DomainError err = service_create_task(f.service, &req, &task);

    ASSERT(err == DOMAIN_ERR_VALIDATION, "expected validation error");
    teardown(&f);
}

TEST(test_get_task_by_id_returns_task) {
    TestFixture f = setup();
    CreateTaskRequest req = {0};
    strncpy(req.title, "Find me", TASK_TITLE_LEN);
    Task created;
    service_create_task(f.service, &req, &created);

    Task found;
    DomainError err = service_get_task_by_id(f.service, created.id, &found);

    ASSERT(err == DOMAIN_OK, "expected no error");
    ASSERT(strcmp(found.id, created.id) == 0, "id mismatch");
    ASSERT(strcmp(found.title, "Find me") == 0, "title mismatch");
    teardown(&f);
}

TEST(test_get_task_by_id_fails_when_not_found) {
    TestFixture f = setup();

    Task task;
    DomainError err = service_get_task_by_id(f.service, "nonexistent", &task);

    ASSERT(err == DOMAIN_ERR_NOT_FOUND, "expected not found error");
    teardown(&f);
}

TEST(test_get_all_tasks_returns_empty) {
    TestFixture f = setup();

    Task tasks[MAX_TASKS];
    int count = 0;
    DomainError err = service_get_all_tasks(f.service, tasks, &count);

    ASSERT(err == DOMAIN_OK, "expected no error");
    ASSERT(count == 0, "expected empty");
    teardown(&f);
}

TEST(test_get_all_tasks_returns_all) {
    TestFixture f = setup();
    CreateTaskRequest req1 = {0}, req2 = {0};
    strncpy(req1.title, "Task 1", TASK_TITLE_LEN);
    strncpy(req2.title, "Task 2", TASK_TITLE_LEN);
    Task t;
    service_create_task(f.service, &req1, &t);
    service_create_task(f.service, &req2, &t);

    Task tasks[MAX_TASKS];
    int count = 0;
    service_get_all_tasks(f.service, tasks, &count);

    ASSERT(count == 2, "expected 2 tasks");
    teardown(&f);
}

TEST(test_update_task_with_valid_input) {
    TestFixture f = setup();
    CreateTaskRequest req = {0};
    strncpy(req.title, "Original", TASK_TITLE_LEN);
    Task created;
    service_create_task(f.service, &req, &created);

    UpdateTaskRequest update = {0};
    strncpy(update.title, "Updated", TASK_TITLE_LEN);
    strncpy(update.description, "New desc", TASK_DESC_LEN);
    strncpy(update.status, TASK_STATUS_IN_PROGRESS, TASK_STATUS_LEN);

    Task updated;
    DomainError err = service_update_task(f.service, created.id, &update, &updated);

    ASSERT(err == DOMAIN_OK, "expected no error");
    ASSERT(strcmp(updated.title, "Updated") == 0, "title mismatch");
    ASSERT(strcmp(updated.status, TASK_STATUS_IN_PROGRESS) == 0, "status mismatch");
    ASSERT(strcmp(updated.id, created.id) == 0, "id should be same");
    teardown(&f);
}

TEST(test_update_task_fails_for_invalid_status) {
    TestFixture f = setup();
    CreateTaskRequest req = {0};
    strncpy(req.title, "Task", TASK_TITLE_LEN);
    Task created;
    service_create_task(f.service, &req, &created);

    UpdateTaskRequest update = {0};
    strncpy(update.title, "Up", TASK_TITLE_LEN);
    strncpy(update.status, "invalid", TASK_STATUS_LEN);

    Task out;
    DomainError err = service_update_task(f.service, created.id, &update, &out);

    ASSERT(err == DOMAIN_ERR_VALIDATION, "expected validation error");
    teardown(&f);
}

TEST(test_update_task_fails_when_not_found) {
    TestFixture f = setup();
    UpdateTaskRequest update = {0};
    strncpy(update.title, "T", TASK_TITLE_LEN);
    strncpy(update.status, TASK_STATUS_PENDING, TASK_STATUS_LEN);

    Task out;
    DomainError err = service_update_task(f.service, "x", &update, &out);

    ASSERT(err == DOMAIN_ERR_NOT_FOUND, "expected not found error");
    teardown(&f);
}

TEST(test_delete_task_removes_existing) {
    TestFixture f = setup();
    CreateTaskRequest req = {0};
    strncpy(req.title, "Delete me", TASK_TITLE_LEN);
    Task created;
    service_create_task(f.service, &req, &created);

    DomainError err = service_delete_task(f.service, created.id);
    ASSERT(err == DOMAIN_OK, "expected no error");

    Task out;
    err = service_get_task_by_id(f.service, created.id, &out);
    ASSERT(err == DOMAIN_ERR_NOT_FOUND, "task should be gone");
    teardown(&f);
}

TEST(test_delete_task_fails_when_not_found) {
    TestFixture f = setup();

    DomainError err = service_delete_task(f.service, "nonexistent");

    ASSERT(err == DOMAIN_ERR_NOT_FOUND, "expected not found error");
    teardown(&f);
}

int main(void) {
    srand((unsigned)time(NULL));
    int prev_failed = 0;

    printf("\n=== TaskService Tests ===\n\n");

    RUN_TEST(test_create_task_with_valid_input);
    RUN_TEST(test_create_task_fails_for_empty_title);
    RUN_TEST(test_create_task_fails_for_blank_title);
    RUN_TEST(test_get_task_by_id_returns_task);
    RUN_TEST(test_get_task_by_id_fails_when_not_found);
    RUN_TEST(test_get_all_tasks_returns_empty);
    RUN_TEST(test_get_all_tasks_returns_all);
    RUN_TEST(test_update_task_with_valid_input);
    RUN_TEST(test_update_task_fails_for_invalid_status);
    RUN_TEST(test_update_task_fails_when_not_found);
    RUN_TEST(test_delete_task_removes_existing);
    RUN_TEST(test_delete_task_fails_when_not_found);

    printf("\n--- Results: %d passed, %d failed ---\n\n", tests_passed, tests_failed);
    return tests_failed > 0 ? 1 : 0;
}
