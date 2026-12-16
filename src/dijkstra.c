/*
 * dijkstra.c - Algoritmo de Dijkstra em duas versões (ver dijkstra.h).
 *
 * Ideia: mantém-se um conjunto de vértices cuja distância já é definitiva.
 * Em cada passo escolhe-se, entre os restantes, o de menor distância provisória,
 * que passa a definitivo, e "relaxam-se" as suas arestas: se ir por ele for mais
 * curto, atualiza-se a distância do vizinho. A diferença entre as duas versões
 * está apenas em como se encontra esse mínimo.
 */
#include "dijkstra.h"

#include <stdlib.h>

#include "heap.h"

int dijkstra_heap(const Grafo *g, int origem, double *dist, int *ant) {
    for (int v = 0; v < g->nv; v++) { dist[v] = INFINITO; ant[v] = -1; }
    dist[origem] = 0;

    Heap *h = heap_criar(g->nv);
    heap_inserir_ou_diminuir(h, origem, 0);
    int processados = 0;

    while (!heap_vazio(h)) {
        int u = heap_extrair_min(h);          /* O(log V) */
        processados++;
        for (int a = g->inicio[u]; a < g->inicio[u + 1]; a++) {
            int v = g->destino[a];
            double nd = dist[u] + g->peso[a];
            if (nd < dist[v]) {               /* relaxamento */
                dist[v] = nd;
                ant[v] = u;
                heap_inserir_ou_diminuir(h, v, nd);   /* O(log V) */
            }
        }
    }
    heap_libertar(h);
    return processados;
}

int dijkstra_ingenuo(const Grafo *g, int origem, double *dist, int *ant) {
    char *feito = calloc((size_t)g->nv, 1);
    if (!feito) return 0;
    for (int v = 0; v < g->nv; v++) { dist[v] = INFINITO; ant[v] = -1; }
    dist[origem] = 0;
    int processados = 0;

    for (;;) {
        int u = -1;
        for (int v = 0; v < g->nv; v++)       /* O(V) em cada passo */
            if (!feito[v] && dist[v] < INFINITO && (u == -1 || dist[v] < dist[u])) u = v;
        if (u == -1) break;
        feito[u] = 1;
        processados++;
        for (int a = g->inicio[u]; a < g->inicio[u + 1]; a++) {
            int v = g->destino[a];
            if (!feito[v] && dist[u] + g->peso[a] < dist[v]) {
                dist[v] = dist[u] + g->peso[a];
                ant[v] = u;
            }
        }
    }
    free(feito);
    return processados;
}

int dijkstra_caminho(const int *ant, int destino, int *caminho, int max) {
    int n = 0;
    for (int v = destino; v != -1 && n < max; v = ant[v]) caminho[n++] = v;
    /* foi construído do destino para a origem: inverter */
    for (int i = 0; i < n / 2; i++) {
        int t = caminho[i]; caminho[i] = caminho[n - 1 - i]; caminho[n - 1 - i] = t;
    }
    return n;
}
