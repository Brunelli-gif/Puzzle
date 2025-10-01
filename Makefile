CC = gcc
CFLAGS = -Wall -Wextra -pedantic -O1 -fsanitize=address -fno-omit-frame-pointer -g 
GCOVFLAGS = --coverage

all: jogo testar

Puzzle.o: Puzzle.c Puzzle.h
	$(CC) $(CFLAGS) -c Puzzle.c -o Puzzle.o

Main.o: main.c Puzzle.h
	$(CC) $(CFLAGS)  -c main.c -o main.o

testes.o: testes.c Puzzle.h
	$(CC) $(CFLAGS) -c testes.c -o testes.o

jogo: Puzzle.o main.o
	$(CC) $(CFLAGS) $(GCOVFLAGS) -o jogo main.o Puzzle.o

testes: testes.o Puzzle.o
	$(CC) $(CFLAGS) $(GCOVFLAGS) -o testes testes.o Puzzle.o

testar: testes
	./testes

clean:
	rm -f jogo testes *.o *.gcda *.gcno *.gcov

.PHONY: all clean