#ifndef MEMVIZ_H
#define MEMVIZ_H

#include <stdio.h>
#include <stdint.h>

typedef struct {
    void *addr;
    const char *label;
} mem_entry;

#define MAX_MEM 100

static mem_entry mem_table[MAX_MEM];
static int mem_count = 0;

static inline void memviz_add(void *ptr, const char *label) {
    if (mem_count < MAX_MEM) {
        mem_table[mem_count].addr = ptr;
        mem_table[mem_count].label = label;
        mem_count++;
    }
}

#define MEMVIZ_PRINT(ptr, label) \
    memviz_add((void*)(ptr), label)

static inline void memviz_dump() {
    printf("\n--- Memory Map ---\n");

    for (int i = 0; i < mem_count; i++) {
        printf("%p : %s\n", mem_table[i].addr, mem_table[i].label);
    }

    printf("------------------\n");
}

#endif