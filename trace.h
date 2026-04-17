#ifndef TRACE_H
#define TRACE_H

#include <stdio.h>

/* Enable / Disable */
#ifndef TRACE_ENABLE
#define TRACE_ENABLE 1
#endif

static int trace_depth = 0;

/* Indentation */
static inline void trace_indent() {
    for (int i = 0; i < trace_depth; i++) {
        printf("  ");
    }
}

/* Enter */
static inline void trace_enter(const char *func) {
#if TRACE_ENABLE
    trace_indent();
    printf("→ %s()\n", func);
    trace_depth++;
#endif
}

/* Exit */
static inline void trace_exit(const char *func) {
#if TRACE_ENABLE
    if (trace_depth > 0) trace_depth--;
    trace_indent();
    printf("← %s()\n", func);
#endif
}

/* Basic macros */
#define TRACE_ENTER() trace_enter(__func__)
#define TRACE_EXIT()  trace_exit(__func__)

/* ---------------------------
   TRACE_SCOPE (GCC/Clang only)
----------------------------*/
#if defined(__GNUC__) || defined(__clang__)

typedef struct {
    const char *func;
} trace_scope_t;

static inline void trace_scope_cleanup(trace_scope_t *s) {
    trace_exit(s->func);
}

#define TRACE_SCOPE() \
    trace_scope_t _trace_scope __attribute__((cleanup(trace_scope_cleanup))) = { __func__ }; \
    trace_enter(__func__)

#else

/* Fallback (no auto-exit) */
#define TRACE_SCOPE() TRACE_ENTER()

#endif

#endif