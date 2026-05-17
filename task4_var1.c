#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <string.h>

#define SMALL_THRESHOLD 4096
#define ALIGN 8
#define ALIGN_UP(x) (((x) + (ALIGN-1)) & ~(ALIGN-1))

typedef struct block {
    size_t size;
    int free;
    struct block *next;
} block_t;

static block_t *head = NULL;

// Власний malloc
void *my_malloc(size_t size) {
    if (size == 0) return NULL;
    size = ALIGN_UP(size);

    if (size >= SMALL_THRESHOLD) {
        // Великі блоки через mmap
        void *ptr = mmap(NULL, size + sizeof(block_t),
                        PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (ptr == MAP_FAILED) return NULL;
        block_t *b = (block_t*)ptr;
        b->size = size;
        b->free = 0;
        b->next = NULL;
        printf("[my_malloc] mmap %zu байт -> %p\n", size, (void*)(b+1));
        return (void*)(b + 1);
    }

    // Малі блоки через brk — шукаємо вільний блок
    block_t *b = head;
    while (b) {
        if (b->free && b->size >= size) {
            // Розбиття блоку якщо достатньо місця
            if (b->size >= size + sizeof(block_t) + ALIGN) {
                block_t *newb = (block_t*)((char*)(b+1) + size);
                newb->size = b->size - size - sizeof(block_t);
                newb->free = 1;
                newb->next = b->next;
                b->size = size;
                b->next = newb;
                printf("[my_malloc] розбиття блоку -> %p (%zu байт)\n", (void*)(b+1), size);
            } else {
                printf("[my_malloc] повторне використання блоку %p (%zu байт)\n", (void*)(b+1), size);
            }
            b->free = 0;
            return (void*)(b + 1);
        }
        b = b->next;
    }

    // Нового блоку немає — розширюємо heap через brk
    block_t *newb = sbrk(sizeof(block_t) + size);
    if (newb == (void*)-1) return NULL;
    newb->size = size;
    newb->free = 0;
    newb->next = NULL;

    if (!head) {
        head = newb;
    } else {
        block_t *cur = head;
        while (cur->next) cur = cur->next;
        cur->next = newb;
    }

    printf("[my_malloc] brk %zu байт -> %p\n", size, (void*)(newb+1));
    return (void*)(newb + 1);
}

// Власний free
void my_free(void *ptr) {
    if (!ptr) return;
    block_t *b = (block_t*)ptr - 1;

    if (b->size >= SMALL_THRESHOLD) {
        printf("[my_free] munmap %p (%zu байт)\n", ptr, b->size);
        munmap(b, b->size + sizeof(block_t));
        return;
    }

    b->free = 1;
    printf("[my_free] звільнено %p (%zu байт)\n", ptr, b->size);

    // Об'єднання сусідніх вільних блоків
    block_t *cur = head;
    while (cur && cur->next) {
        if (cur->free && cur->next->free) {
            printf("[my_free] об'єднання блоків %p + %p\n",
                   (void*)(cur+1), (void*)(cur->next+1));
            cur->size += sizeof(block_t) + cur->next->size;
            cur->next = cur->next->next;
        } else {
            cur = cur->next;
        }
    }
}

// Демонстрація фрагментації
void demo_fragmentation() {
    printf("\n=== Демонстрація фрагментації ===\n");
    void *p1 = my_malloc(64);
    void *p2 = my_malloc(64);
    void *p3 = my_malloc(64);

    printf("\nЗвільняємо тільки p2 (середній блок):\n");
    my_free(p2);

    printf("\nСпроба виділити 128 байт (більше ніж p2):\n");
    void *p4 = my_malloc(128);
    if (p4) {
        printf("Успішно: %p\n", p4);
        my_free(p4);
    } else {
        printf("Невдача через фрагментацію!\n");
    }

    my_free(p1);
    my_free(p3);
}

int main() {
    printf("=== Варіант 1: Власний malloc/free ===\n\n");

    printf("--- Малі блоки (brk) ---\n");
    void *a = my_malloc(32);
    void *b = my_malloc(64);
    void *c = my_malloc(128);

    my_free(b);
    void *d = my_malloc(48);

    my_free(a);
    my_free(c);
    my_free(d);

    printf("\n--- Великі блоки (mmap) ---\n");
    void *big = my_malloc(8192);
    my_free(big);

    demo_fragmentation();

    return 0;
}
