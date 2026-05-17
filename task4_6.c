#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("=== Завдання 4.6: realloc(NULL, n) та realloc(ptr, 0) ===\n\n");

    printf("1. realloc(NULL, 1024) — еквівалент malloc(1024):\n");
    void *ptr = realloc(NULL, 1024);
    if (ptr) {
        printf("   Результат: %p (успішно)\n", ptr);
        free(ptr);
    } else {
        printf("   Результат: NULL\n");
    }

    printf("\n2. realloc(ptr, 0) — еквівалент free(ptr):\n");
    ptr = malloc(1024);
    printf("   Виділено: %p\n", ptr);
    void *newptr = realloc(ptr, 0);
    if (newptr == NULL) {
        printf("   realloc(ptr, 0) = NULL (пам'ять звільнено)\n");
    } else {
        printf("   realloc(ptr, 0) = %p (залежить від реалізації)\n", newptr);
        free(newptr);
    }

    printf("\nВисновок:\n");
    printf("- realloc(NULL, n) = malloc(n)\n");
    printf("- realloc(ptr, 0) = free(ptr) або повертає унікальний вказівник\n");

    return 0;
}
