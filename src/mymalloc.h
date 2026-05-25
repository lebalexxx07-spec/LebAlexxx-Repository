#ifndef MYMALLOC_H
#define MYMALLOC_H

#include <stddef.h>

typedef struct block {
    size_t size;
    struct block *next;
    int free;
} block_t;

void *my_malloc(size_t size);
void  my_free(void *ptr);
void *my_calloc(size_t num, size_t size);
void *my_realloc(void *ptr, size_t new_size);
void  print_heap_state(void);

#endif