/*
 * dijkstra.h - Caminhos mais curtos a partir de uma origem (pesos >= 0).
 */
#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "grafo.h"

#define INFINITO 1e300

/*
 * Preenche dist[v] com a distância mínima da origem a v (INFINITO se não houver
 * caminho) e ant[v] com o vértice anterior no caminho (-1 na origem).
 * Devolve o número de vértices processados.
 */

/* Versão com min-heap indexado: O((V + A) log V). */
int dijkstra_heap(const Grafo *g, int origem, double *dist, int *ant);

/* Versão ingénua, que procura o mínimo num vetor: O(V²). Serve de referência. */
int dijkstra_ingenuo(const Grafo *g, int origem, double *dist, int *ant);

/* Escreve em caminho[] os vértices da origem até destino; devolve o comprimento (0 se não houver). */
int dijkstra_caminho(const int *ant, int destino, int *caminho, int max);

#endif
