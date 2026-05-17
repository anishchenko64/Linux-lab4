#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("=== Завдання 4.3: malloc(0) ===\n\n");

    void *ptr = malloc(0);

    if (ptr == NULL) {
        printf("malloc(0) повернув NULL\n");
    } else {
        printf("malloc(0) повернув %p (не NULL)\n", ptr);
        printf("Цей вказівник можна передати у free()\n");
        free(ptr);
        printf("free() виконано успішно\n");
    }

    printf("\nПоведінка залежить від реалізації:\n");
    printf("- glibc: повертає унікальний ненульовий вказівник\n");
    printf("- Його можна безпечно передати у free()\n");
    printf("- Але використовувати цю пам'ять не можна\n");

    return 0;
}
