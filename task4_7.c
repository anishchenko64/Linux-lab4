#include <stdio.h>
#include <stdlib.h>

struct sbar {
    int id;
    double value;
    char name[32];
};

int main() {
    printf("=== Завдання 4.7: reallocarray ===\n\n");

    printf("--- Старий код з realloc ---\n");
    struct sbar *ptr = calloc(1000, sizeof(struct sbar));
    if (!ptr) {
        printf("calloc невдача\n");
        return 1;
    }
    printf("calloc(1000, %zu) = %p\n", sizeof(struct sbar), (void*)ptr);

    struct sbar *newptr = realloc(ptr, 500 * sizeof(struct sbar));
    if (!newptr) {
        printf("realloc невдача\n");
        free(ptr);
        return 1;
    }
    printf("realloc(ptr, 500*%zu) = %p\n\n", sizeof(struct sbar), (void*)newptr);
    free(newptr);

    printf("--- Новий код з reallocarray ---\n");
    ptr = calloc(1000, sizeof(struct sbar));
    if (!ptr) {
        printf("calloc невдача\n");
        return 1;
    }
    printf("calloc(1000, %zu) = %p\n", sizeof(struct sbar), (void*)ptr);

    newptr = reallocarray(ptr, 500, sizeof(struct sbar));
    if (!newptr) {
        printf("reallocarray невдача\n");
        free(ptr);
        return 1;
    }
    printf("reallocarray(ptr, 500, %zu) = %p\n", sizeof(struct sbar), (void*)newptr);
    printf("\nПеревага reallocarray: захист від переповнення при множенні розмірів\n");
    free(newptr);

    return 0;
}
