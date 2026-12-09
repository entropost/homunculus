all:
	cc -Wall -Wextra main.c arena.c value.c -ggdb -o homunculus

run: all
	./homunculus
