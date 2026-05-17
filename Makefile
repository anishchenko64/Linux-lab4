CC = gcc
CFLAGS = -Wall -Wextra

all: task4_1 task4_2 task4_3 task4_4 task4_5 task4_6 task4_7 task4_var1

task4_1: task4_1.c
	$(CC) $(CFLAGS) task4_1.c -o task4_1

task4_2: task4_2.c
	$(CC) $(CFLAGS) task4_2.c -o task4_2

task4_3: task4_3.c
	$(CC) $(CFLAGS) task4_3.c -o task4_3

task4_4: task4_4.c
	$(CC) $(CFLAGS) task4_4.c -o task4_4

task4_5: task4_5.c
	$(CC) $(CFLAGS) task4_5.c -o task4_5

task4_6: task4_6.c
	$(CC) $(CFLAGS) task4_6.c -o task4_6

task4_7: task4_7.c
	$(CC) $(CFLAGS) task4_7.c -o task4_7

task4_var1: task4_var1.c
	$(CC) $(CFLAGS) task4_var1.c -o task4_var1

clean:
	rm -f task4_1 task4_2 task4_3 task4_4 task4_5 task4_6 task4_7 task4_var1

.PHONY: all clean
