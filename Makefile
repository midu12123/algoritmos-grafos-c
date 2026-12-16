CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -std=c11 -D_POSIX_C_SOURCE=200809L

all: rotas labirinto

rotas: src/rotas.c src/dijkstra.c src/grafo.c src/heap.c
	$(CC) $(CFLAGS) -o $@ $^

labirinto: src/labirinto.c src/heap.c
	$(CC) $(CFLAGS) -o $@ $^

teste: rotas labirinto
	./rotas --teste
	./rotas exemplos/portugal.txt Braga Faro
	./labirinto exemplos/labirinto.txt

clean:
	rm -f rotas labirinto

.PHONY: all teste clean
