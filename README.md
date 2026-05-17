# Лабораторна робота 4

Варіант 1

## Структура проєкту

- `task4_1.c` — максимальний malloc
- `task4_2.c` — від'ємний аргумент malloc
- `task4_3.c` — malloc(0)
- `task4_4.c` — помилка use-after-free у циклі
- `task4_5.c` — realloc невдача
- `task4_6.c` — realloc(NULL, n) та realloc(ptr, 0)
- `task4_7.c` — reallocarray
- `task4_var1.c` — варіант 1: власний malloc/free
- `Makefile` — автоматизація компіляції

## Компіляція

```bash
make
```

## Завдання 4.1 — Максимальний malloc

```bash
./task4_1
```

![task4_1](screenshots/task4_1.png)

## Завдання 4.2 — Від'ємний аргумент

```bash
./task4_2
```

![task4_2](screenshots/task4_2.png)

## Завдання 4.3 — malloc(0)

```bash
./task4_3
```

![task4_3](screenshots/task4_3.png)

## Завдання 4.4 — use-after-free

```bash
./task4_4
```

![task4_4](screenshots/task4_4.png)

## Завдання 4.5 — realloc невдача

```bash
./task4_5
```

![task4_5](screenshots/task4_5.png)

## Завдання 4.6 — realloc з NULL або 0

```bash
./task4_6
```

![task4_6](screenshots/task4_6.png)

## Завдання 4.7 — reallocarray

```bash
./task4_7
```

![task4_7](screenshots/task4_7.png)

## Варіант 1 — Власний malloc/free

Реалізовано власний менеджер пам'яті:
- Малі блоки (< 4096 байт) через `brk()`
- Великі блоки (>= 4096 байт) через `mmap()`
- Розбиття вільних блоків при виділенні
- Об'єднання сусідніх вільних блоків при звільненні
- Демонстрація фрагментації пам'яті

```bash
./task4_var1
```

![task4_var1](screenshots/task4_var1.png)
