#ifndef TRACE_H
#define TRACE_H

#include <stdio.h>

/* ---------------------------
   Config
----------------------------*/
#ifndef TRACE_ENABLE
#define TRACE_ENABLE 1
#endif

#ifndef TRACE_MAX_DEPTH
#define TRACE_MAX_DEPTH 128
#endif

/* ---------------------------
   Internal state
----------------------------*/
static int trace_depth = 0;

/* ---------------------------
   Internal print helpers
----------------------------*/
static inline void trace_print_indent() {
    for (int i = 0; i < trace_depth; i++) {
        printf("  ");
    }
}

/* ---------------------------
   Enter function
----------------------------*/
static inline void trace_enter(const char *func) {
#if TRACE_ENABLE
    trace_print_indent();
    printf("→ %s()\n", func);

    if (trace_depth < TRACE_MAX_DEPTH)
        trace_depth++;
#endif
}

/* ---------------------------
   Exit function
----------------------------*/
static inline void trace_exit(const char *func) {
#if TRACE_ENABLE
    if (trace_depth > 0)
        trace_depth--;

    trace_print_indent();
    printf("← %s()\n", func);
#endif
}

/* ---------------------------
   Macros for easy use
----------------------------*/
#if TRACE_ENABLE

#define TRACE_ENTER() trace_enter(__func__)
#define TRACE_EXIT()  trace_exit(__func__)

#else

#define TRACE_ENTER()
#define TRACE_EXIT()

#endif

/* ---------------------------
   Scoped auto-trace (RAII style)
----------------------------*/
typedef struct {
    const char *func;
} trace_scope_t;

static inline trace_scope_t trace_scope_create(const char *func) {
    trace_enter(func);
    return (trace_scope_t){ func };
}

static inline void trace_scope_destroy(trace_scope_t *s) {
    trace_exit(s->func);
}

#define TRACE_SCOPE() \
    trace_scope_t _trace_scope __attribute__((cleanup(trace_scope_destroy))) = trace_scope_create(__func__)

#endif /* TRACE_H */