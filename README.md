# Graph algorithms in C: Dijkstra and A*

A personal algorithms and data structures project in C, following on from the **Algorithms and Data Structures** course of the BSc in Electronics Engineering at Instituto Superior Técnico (IST).

Every data structure was written from scratch, with no external libraries:

- **Indexed binary min-heap** with *decrease-key* in O(log n): [`heap.c`](src/heap.c)
- **Graph in compressed adjacency lists (CSR):** all edges in a single array, lighter and faster to traverse than linked lists. See [`grafo.c`](src/grafo.c).
- **Dijkstra** in two versions, with a heap and naive, for comparison: [`dijkstra.c`](src/dijkstra.c)
- **BFS and A\*** on mazes, plus a random maze generator: [`labirinto.c`](src/labirinto.c)

## 1. Shortest path between cities

```
$ ./rotas exemplos/portugal.txt Braga Faro
Distância: 690
Caminho (7 paragens): Braga -> Porto -> Aveiro -> Coimbra -> Leiria -> Lisboa -> Faro
  Braga        -> Porto              55  (acumulado 55)
  Porto        -> Aveiro             75  (acumulado 130)
  Aveiro       -> Coimbra            60  (acumulado 190)
  Coimbra      -> Leiria             75  (acumulado 265)
  Leiria       -> Lisboa            145  (acumulado 410)
  Lisboa       -> Faro              280  (acumulado 690)
```

The distances in [`exemplos/portugal.txt`](exemplos/portugal.txt) are approximate and only an example. The file format is described in the file itself. *(The programs' output is in Portuguese.)*

## 2. Heap vs. naive version

The two Dijkstra versions only differ in how they find the next vertex: searching an array for the minimum costs O(V) per step, **O(V²)** in total, while the heap does it in O(log V), giving **O((V + E) log V)**. `--bench` runs both on the same random graph:

| Vertices | Edges | With heap | Naive | Speed-up |
|---:|---:|---:|---:|---:|
| 20,000 | 100,000 | 0.007 s | 1.36 s | **184×** |
| 100,000 | 500,000 | 0.043 s | 38.7 s | **896×** |

*(Measured on a 2-core Linux machine. Times vary between machines, but the difference in order of magnitude holds.)*

## 3. Mazes: BFS vs. A*

BFS explores in layers of distance, while A* prioritises the cells that look closest to the goal (`g + h`, with `h` = Manhattan distance). Both find the optimal path, but A* explores far less when the space is open:

```
$ ./labirinto exemplos/sala.txt
############################################################
#                                                          #
#  S****************************************************   #
#                   #                                  *   #
#                   #                                  *   #
#                   #                   #              *   #
#                   #                   #              *   #
#                   #                   #              *   #
#                   #                   #              *   #
#                   #                   #              *   #
#                   #                   #              *   #
#                   #                   #              *   #
#                   #         ####################     *   #
#                   #                                  *   #
#                   #                                  *   #
#                                                      *   #
#                                                      G   #
#                                                          #
#                                                          #
############################################################
  BFS   comprimento    66   células exploradas     988
  A*    comprimento    66   células exploradas      67
  O A* explorou 93% menos células
```

In a "perfect" maze full of dead ends the heuristic helps little, because the real path winds a lot compared with the straight line. For example, in [`exemplos/labirinto.txt`](exemplos/labirinto.txt) A* explores 558 cells and BFS 683 (18% fewer). In a generated 801×801 maze the difference is practically zero. This comparison shows clearly when a heuristic pays off.

To generate random mazes (depth-first search with an explicit stack, plus a few shortcuts):

```
./labirinto --gerar 30 12 7 > my_maze.txt
```

## Build and test

```
make            # builds ./rotas and ./labirinto
make teste      # automatic tests and examples
```

`./rotas --teste` runs both Dijkstra versions on 200 random graphs and checks that they give the same distances and that every reconstructed path has exactly the reported cost. The code also runs clean under **Valgrind**, with no memory leaks.
