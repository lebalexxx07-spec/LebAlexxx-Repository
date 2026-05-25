#include "mymalloc.h"
#include <stdio.h>
#include <stdlib.h>

#define BLOCK_SIZE sizeof(block_t)
#define ALIGN 8

static block_t *free_list = NULL;

static inline size_t align_up(size_t size) {
    return (size + ALIGN - 1) & ~(ALIGN - 1);
}

// Вместо sbrk используем malloc для получения большого блока
static block_t *request_memory(size_t size) {
    block_t *block = (block_t*) malloc(size);
    if (!block) return NULL;
    return block;
}

static void split_block(block_t *block, size_t needed) {
    if (block->size >= needed + BLOCK_SIZE + ALIGN) {
        block_t *new_block = (block_t*)((char*)(block + 1) + needed);
        new_block->size = block->size - needed - BLOCK_SIZE;
        new_block->free = 1;
        new_block->next = block->next;
        block->size = needed;
        block->next = new_block;
    }
}

static void coalesce(void) {
    block_t *curr = free_list;
    while (curr && curr->next) {
        if ((char*)(curr + 1) + curr->size == (char*)(curr->next)) {
            curr->size += BLOCK_SIZE + curr->next->size;
            curr->next = curr->next->next;
        } else {
            curr = curr->next;
        }
    }
}

void *my_malloc(size_t size) {
    if (size == 0) return NULL;
    size = align_up(size);

    block_t *prev = NULL;
    block_t *curr = free_list;

    while (curr) {
        if (curr->free && curr->size >= size) {
            if (prev) prev->next = curr->next;
            else free_list = curr->next;

            curr->free = 0;
            split_block(curr, size);
            return (void*)(curr + 1);
        }
        prev = curr;
        curr = curr->next;
    }

    size_t total = size + BLOCK_SIZE;
    block_t *block = request_memory(total);
    if (!block) return NULL;

    block->size = size;
    block->free = 0;
    block->next = NULL;
    return (void*)(block + 1);
}

void my_free(void *ptr) {
    if (!ptr) return;
    block_t *block = (block_t*)ptr - 1;
    block->free = 1;

    block->next = free_list;
    free_list = block;
    coalesce();
}

void *my_calloc(size_t num, size_t size) {
    size_t total = num * size;
    void *ptr = my_malloc(total);
    if (!ptr) return NULL;

    unsigned char *p = (unsigned char*)ptr;
    for (size_t i = 0; i < total; i++)
        p[i] = 0;
    return ptr;
}

void *my_realloc(void *ptr, size_t new_size) {
    if (!ptr) return my_malloc(new_size);
    if (new_size == 0) {
        my_free(ptr);
        return NULL;
    }

    block_t *block = (block_t*)ptr - 1;
    if (block->size >= new_size) {
        split_block(block, new_size);
        return ptr;
    }

    void *new_ptr = my_malloc(new_size);
    if (!new_ptr) return NULL;

    size_t copy_size = block->size < new_size ? block->size : new_size;
    unsigned char *src = (unsigned char*)ptr;
    unsigned char *dst = (unsigned char*)new_ptr;
    for (size_t i = 0; i < copy_size; i++)
        dst[i] = src[i];

    my_free(ptr);
    return new_ptr;
}

void print_heap_state(void) {
    printf("Свободные блоки:\n");
    block_t *curr = free_list;
    while (curr) {
        printf("  адрес: %p, размер: %zu\n", (void*)curr, curr->size);
        curr = curr->next;
    }
}