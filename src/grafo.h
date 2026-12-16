/*
 * grafo.h - Grafo pesado não dirigido em listas de adjacências compactas (CSR).
 *
 * Em vez de uma lista ligada por vértice, todas as arestas ficam num único
 * vetor, ordenadas por vértice de origem; inicio[v] indica onde começam as
 * arestas de v. Ocupa menos memória e é mais rápido de percorrer (melhor uso
 * da cache) do que listas ligadas.
 */
#ifndef GRAFO_H
#define GRAFO_H

typedef struct {
    int      nv;        /* número de vértices                         */
    int      na;        /* número de arestas (cada uma guardada 2 vezes) */
    int     *inicio;    /* nv+1 entradas: arestas de v em [inicio[v], inicio[v+1]) */
    int     *destino;   /* vértice de chegada de cada aresta          */
    double  *peso;      /* peso de cada aresta                        */
    char   **nome;      /* nome de cada vértice (pode ser NULL)       */
} Grafo;

/* Constrói o grafo a partir de uma lista de arestas (u[i], v[i], w[i]). */
Grafo *grafo_de_arestas(int nv, int na, const int *u, const int *v, const double *w);

/*
 * Lê um grafo de um ficheiro de texto:
 *   linhas começadas por '#' são comentários
 *   V A                 número de vértices e de arestas
 *   nome_0 ... nome_V-1 um nome por linha
 *   u v peso            A linhas, com índices ou nomes dos vértices
 */
Grafo *grafo_ler(const char *ficheiro);

/* Gera um grafo aleatório ligado (para testes e medições de tempo). */
Grafo *grafo_aleatorio(int nv, int na, unsigned semente);

int    grafo_indice(const Grafo *g, const char *nome);   /* -1 se não existir */
void   grafo_libertar(Grafo *g);

#endif
