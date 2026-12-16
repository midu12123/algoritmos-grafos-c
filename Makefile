CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -std=c11 -D_POSIX_C_SOURCE=200809L

all: routes maze

routes: src/routes.c src/dijkstra.c src/graph.c src/heap.c
	$(CC) $(CFLAGS) -o $@ $^

maze: src/maze.c src/heap.c
	$(CC) $(CFLAGS) -o $@ $^

test: routes maze
	./routes --teste
	./routes examples/portugal.txt Braga Faro
	./maze examples/maze.txt

clean:
	rm -f routes maze

.PHONY: all test clean
