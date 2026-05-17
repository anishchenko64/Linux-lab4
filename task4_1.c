#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main() {
    printf("=== Завдання 4.1: Максимальний malloc ===\n\n");

    printf("Розмір size_t: %zu байт (%zu біт)\n", sizeof(size_t), sizeof(size_t) * 8);
    printf("Максимальне значення size_t: %zu\n", SIZE_MAX);
    printf("Теоретичний максимум malloc: 2^64 = 18 ексабайт\n");
    printf("Але реально доступно лише половина (8 EB) бо інша половина\n");
    printf("зарезервована для ядра (kernel space)\n\n");

    printf("Спроба виділити SIZE_MAX байт:\n");
    void *ptr = malloc(SIZE_MAX);
    if (ptr == NULL) {
        printf("malloc(SIZE_MAX) = NULL (невдача, як і очікувалось)\n");
    } else {
        printf("malloc(SIZE_MAX) = %p (несподівано!)\n", ptr);
        free(ptr);
    }

    printf("\nСпроба виділити 1 GB:\n");
    ptr = malloc(1UL << 30);
    if (ptr == NULL) {
        printf("malloc(1GB) = NULL\n");
    } else {
        printf("malloc(1GB) = %p (успішно)\n", ptr);
        free(ptr);
    }

    return 0;
}
