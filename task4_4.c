#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void bad_example() {
    printf("--- Неправильний код (use-after-free) ---\n");
    void *ptr = NULL;
    int n = 64;

    for (int i = 0; i < 3; i++) {
        if (!ptr)
            ptr = malloc(n);

        printf("Ітерація %d: ptr = %p\n", i, ptr);
        strcpy((char*)ptr, "hello");

        free(ptr);
        // Помилка: ptr не обнуляється після free!
        // Наступна ітерація: if (!ptr) — але ptr != NULL (dangling pointer)
        // тому malloc не викликається, але ptr вже звільнено
    }
}

void good_example() {
    printf("\n--- Правильний код ---\n");
    void *ptr = NULL;
    int n = 64;

    for (int i = 0; i < 3; i++) {
        if (!ptr)
            ptr = malloc(n);

        printf("Ітерація %d: ptr = %p\n", i, ptr);
        strcpy((char*)ptr, "hello");

        free(ptr);
        ptr = NULL; // Правильно: обнуляємо після free
    }
}

int main() {
    printf("=== Завдання 4.4: Помилка у циклі з malloc/free ===\n\n");
    bad_example();
    good_example();
    printf("\nПроблема: після free(ptr) вказівник не обнуляється.\n");
    printf("Наступна ітерація бачить ptr != NULL і не виділяє пам'ять,\n");
    printf("але ptr вже є dangling pointer (вказівник на звільнену пам'ять).\n");
    return 0;
}
