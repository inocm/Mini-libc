// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

extern struct mem_list mem_list_head;

void *malloc(size_t size) {
    void *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (ptr == MAP_FAILED) {
        return NULL;
    }
    if (mem_list_add(ptr, size) == -1) {
        munmap(ptr, size);
        return NULL;
    }
    return ptr;
}

void *calloc(size_t nmemb, size_t size) {
    size_t total_size = nmemb * size;

    if (total_size == 0) {
        return NULL;
    }

    void *ptr = malloc(total_size);
    if (ptr == NULL) {
        return NULL;
    }

    memset(ptr, 0, total_size);

    return ptr;
}

void free(void *ptr) {
    if (ptr == NULL) {
        return;
    }

    struct mem_list *block = mem_list_find(ptr);
    if (block == NULL) {
        return;
    }

    munmap(block->start, block->len);
    mem_list_del(ptr);
}

void *realloc(void *ptr, size_t size) {
    if (ptr == NULL) {
        return malloc(size);
    }
    if (size == 0) {
        free(ptr);
        return NULL;
    }

    struct mem_list *block = mem_list_find(ptr);
    if (block == NULL) {
        return NULL;
    }

    if (block->len >= size) {
        return ptr;
    }

    void *new_ptr = malloc(size);
    if (new_ptr == NULL) {
        return NULL;
    }

    memcpy(new_ptr, ptr, block->len);

    free(ptr);

    return new_ptr;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size) {
    if (nmemb != 0 && size != 0 && (nmemb > ((size_t)-1) / size)) {
        return NULL;
    }

    size_t total_size = nmemb * size;
    return realloc(ptr, total_size);
}

