# 🧹 Clean Code C

A simple REST API (Task Manager) built in C11 that adopts **all principles** from [clean-code-javascript](https://github.com/ryanmcdermott/clean-code-javascript) by Robert C. Martin, demonstrating that clean code IS possible in C.

Zero external dependencies. Pure C with POSIX sockets. This project shows how to achieve SOLID principles, dependency injection, and encapsulation using C idioms: opaque pointers, function pointers, and header-file interfaces.

## Quick Start

```bash
# Build and run
make run

# Run tests
make test

# Test with curl
curl -X POST http://localhost:8080/tasks \
  -H "Content-Type: application/json" \
  -d '{"title":"Learn Clean Code","description":"Read and practice"}'

curl http://localhost:8080/tasks
```

## Project Structure

```
clean-code-c/
├── src/
│   ├── main.c          # Entry point — wires dependencies
│   ├── config.h/c      # Configuration
│   ├── domain.h/c      # Entities, validation, error enum
│   ├── repository.h/c  # Repository "interface" (function pointers)
│   ├── service.h/c     # Business logic
│   ├── handler.h/c     # HTTP handler
│   ├── server.h/c      # TCP server + routing
│   └── shared.h/c      # Logger "interface"
├── test/
│   └── test_service.c  # Unit tests (12 tests)
├── .gitignore
├── Makefile
└── README.md
```

## Clean Code Principles in C

### 1. Variables
- **Meaningful names**: `task.title`, `task.created_at` — no single-letter vars
- **Searchable constants**: `#define TASK_STATUS_PENDING "pending"`, `DEFAULT_PORT`
- **No magic numbers**: Named constants for all sizes and values

### 2. Functions
- **Do one thing**: `validate_create_request()`, `create_task_entity()`, `json_success()`, `json_error()`
- **Structs instead of many params**: `CreateTaskRequest`, `UpdateTaskRequest` — max 2-3 params per function
- **No flags**: Separate functions per HTTP method, `if/else` chains for routing
- **No side effects**: Output via pointer parameter (`Task *out`), originals not mutated

### 3. Objects & Data Structures (C style)
- **Encapsulation via opaque pointer**: Repository's `void *data` hides internals
- **Private functions via `static`**: Implementation details hidden from consumers
- **Header = interface**: `.h` files define contracts, `.c` files implement

### 4. Interfaces via Function Pointers (Classes equivalent)

```c
// This IS an interface in C:
typedef struct TaskRepository {
    DomainError (*create)(struct TaskRepository *self, const Task *task);
    DomainError (*find_by_id)(struct TaskRepository *self, const char *id, Task *out);
    DomainError (*find_all)(struct TaskRepository *self, Task *out, int *count);
    DomainError (*update)(struct TaskRepository *self, const Task *task);
    DomainError (*delete)(struct TaskRepository *self, const char *id);
    void *data;  // Private state (encapsulation)
} TaskRepository;
```

### 5. SOLID
- **SRP**: Each .c file = one responsibility
- **OCP**: Implement new function pointers for new storage (e.g., file-based repo)
- **LSP**: Any `TaskRepository *` with filled function pointers works
- **ISP**: Lean function pointer sets
- **DIP**: `main.c` injects concrete implementations into service

```c
// Dependency Injection in C:
TaskRepository *repository = repository_create_inmemory();
TaskService *service = service_create(repository, logger);
```

### 6. Testing
- **Single concept per test**: 12 focused test functions
- **Isolated**: Fresh `setup()`/`teardown()` per test
- **Zero dependencies**: Custom minimal test macros

### 7. Concurrency
- C's approach: single-threaded server (production would add `pthread` or `fork`)
- Data copied on output — no shared mutable state between calls

### 8. Error Handling
- **Enum error codes** — caller MUST check return value
- **No silent failures**: Every `DomainError` is checked with `if (err != DOMAIN_OK)`
- **Exhaustive switch**: Compiler warns on unhandled enum values

```c
// Errors cannot be silently ignored — the pattern enforces checking:
DomainError err = service_create_task(service, &req, &task);
if (err != DOMAIN_OK) return handle_domain_error(err);
```

### 9. Formatting
- `clang-format` for consistency
- `snake_case` functions, `PascalCase` types, `UPPER_CASE` constants

### 10. Comments
- Comments explain WHY (design decisions), not WHAT
- No commented-out code, no journal comments

---

## C Idioms for Clean Code

| Clean Code Principle | C Idiom |
|---------------------|---------|
| Interface | Header file (`.h`) + function pointers |
| Encapsulation | `static` functions + `void *data` opaque pointer |
| Dependency Injection | Pass struct pointers to constructors |
| Immutability | `const` pointers, copy on output |
| No side effects | Output via pointer param, don't modify input |
| Error handling | Return enum error code, caller must check |
| Polymorphism | Function pointer structs |
| Single Responsibility | One `.c` file = one module |
| Private members | `static` in `.c` = file-private |
| Factory pattern | `repository_create_inmemory()` |

---

## Inspired By

- [clean-code-javascript](https://github.com/ryanmcdermott/clean-code-javascript) by Ryan McDermott
- [Clean Code](https://www.amazon.com/Clean-Code-Handbook-Software-Craftsmanship/dp/0132350882) by Robert C. Martin
- [The C Programming Language](https://en.wikipedia.org/wiki/The_C_Programming_Language) by K&R

## License

MIT
