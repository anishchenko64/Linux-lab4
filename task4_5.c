#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main() {
    printf("=== Завдання 4.5: realloc невдача ===\n\n");

    void *ptr = malloc(1024);
    if (!ptr) {
        printf("malloc невдача\n");
        return 1;
    }
    printf("malloc(1024) = %p\n", ptr);

    printf("Спроба realloc до SIZE_MAX...\n");
    void *newptr = realloc(ptr, SIZE_MAX);

    if (newptr == NULL) {
        printf("realloc повернув NULL!\n");
        printf("УВАГА: оригінальний ptr = %p ще дійсний!\n", ptr);
        printf("Правильна обробка: використовуємо ptr далі або звільняємо\n");
        free(ptr);
        printf("free(ptr) виконано успішно\n");
    } else {
        printf("realloc = %p (несподівано)\n", newptr);
        free(newptr);
    }

    return 0;
}
