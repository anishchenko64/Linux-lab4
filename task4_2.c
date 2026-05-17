#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main() {
    printf("=== Завдання 4.2: Від'ємний аргумент malloc ===\n\n");

    int xa = 1000000, xb = 1000000;
    int num = xa * xb;

    printf("xa = %d, xb = %d\n", xa, xb);
    printf("num = xa * xb = %d (переповнення int!)\n", num);
    printf("num як size_t = %zu\n\n", (size_t)num);

    printf("Спроба malloc(num) де num переповнений:\n");
    void *ptr = malloc((size_t)num);
    if (ptr == NULL) {
        printf("malloc повернув NULL\n");
    } else {
        printf("malloc повернув %p\n", ptr);
        free(ptr);
    }

    printf("\nСпроба malloc(-1):\n");
    ptr = malloc((size_t)-1);
    if (ptr == NULL) {
        printf("malloc(-1) = NULL (безпечно відхилено)\n");
    } else {
        printf("malloc(-1) = %p (небезпечно!)\n", ptr);
        free(ptr);
    }

    return 0;
}
