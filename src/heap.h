/*
 * heap.h - Fila de prioridade (min-heap binário) indexada.
 *
 * Guarda os elementos 0..n-1, cada um com uma prioridade. Além do heap em si,
 * mantém a posição de cada elemento no vetor, o que permite diminuir a
 * prioridade de um elemento já inserido (decrease-key) em O(log n).
 * É esta operação que torna o Dijkstra eficiente.
 */
#ifndef HEAP_H
#define HEAP_H

typedef struct {
    int     *dados;   /* dados[i] = elemento na posição i do heap        */
    int     *pos;     /* pos[e]   = posição do elemento e, ou -1 se fora */
    double  *prio;    /* prio[e]  = prioridade do elemento e             */
    int      tamanho; /* número de elementos no heap                    */
    int      cap;     /* número máximo de elementos (0..cap-1)          */
} Heap;

Heap  *heap_criar(int cap);
void   heap_libertar(Heap *h);
int    heap_vazio(const Heap *h);
int    heap_contem(const Heap *h, int e);

/* Insere e com prioridade p, ou diminui a prioridade se e já lá estiver e p for menor. */
void   heap_inserir_ou_diminuir(Heap *h, int e, double p);

/* Remove e devolve o elemento com menor prioridade. */
int    heap_extrair_min(Heap *h);

#endif
