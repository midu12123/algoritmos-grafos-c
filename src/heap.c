/*
 * heap.c - Min-heap binário indexado (ver heap.h).
 *
 * O heap é uma árvore binária completa guardada num vetor: os filhos da
 * posição i estão em 2i+1 e 2i+2, e o pai em (i-1)/2. Cada pai tem prioridade
 * menor ou igual à dos filhos, por isso o mínimo está sempre na posição 0.
 */
#include "heap.h"

#include <stdio.h>
#include <stdlib.h>

static void *xmalloc(size_t n) {
    void *p = malloc(n);
    if (!p) { fprintf(stderr, "Sem memória\n"); exit(1); }
    return p;
}

Heap *heap_criar(int cap) {
    Heap *h = xmalloc(sizeof *h);
    h->dados = xmalloc((size_t)cap * sizeof *h->dados);
    h->pos = xmalloc((size_t)cap * sizeof *h->pos);
    h->prio = xmalloc((size_t)cap * sizeof *h->prio);
    for (int i = 0; i < cap; i++) h->pos[i] = -1;
    h->tamanho = 0;
    h->cap = cap;
    return h;
}

void heap_libertar(Heap *h) {
    if (!h) return;
    free(h->dados);
    free(h->pos);
    free(h->prio);
    free(h);
}

int heap_vazio(const Heap *h) { return h->tamanho == 0; }

int heap_contem(const Heap *h, int e) { return h->pos[e] != -1; }

/* Troca as posições i e j, mantendo o vetor pos coerente. */
static void trocar(Heap *h, int i, int j) {
    int a = h->dados[i], b = h->dados[j];
    h->dados[i] = b; h->pos[b] = i;
    h->dados[j] = a; h->pos[a] = j;
}

/* Sobe o elemento na posição i enquanto for menor do que o pai. */
static void subir(Heap *h, int i) {
    while (i > 0) {
        int pai = (i - 1) / 2;
        if (h->prio[h->dados[pai]] <= h->prio[h->dados[i]]) break;
        trocar(h, i, pai);
        i = pai;
    }
}

/* Desce o elemento na posição i enquanto for maior do que algum filho. */
static void descer(Heap *h, int i) {
    for (;;) {
        int esq = 2 * i + 1, dir = esq + 1, menor = i;
        if (esq < h->tamanho && h->prio[h->dados[esq]] < h->prio[h->dados[menor]]) menor = esq;
        if (dir < h->tamanho && h->prio[h->dados[dir]] < h->prio[h->dados[menor]]) menor = dir;
        if (menor == i) return;
        trocar(h, i, menor);
        i = menor;
    }
}

void heap_inserir_ou_diminuir(Heap *h, int e, double p) {
    if (h->pos[e] == -1) {                 /* inserir no fim e subir */
        h->dados[h->tamanho] = e;
        h->pos[e] = h->tamanho++;
        h->prio[e] = p;
        subir(h, h->pos[e]);
    } else if (p < h->prio[e]) {           /* decrease-key: só pode subir */
        h->prio[e] = p;
        subir(h, h->pos[e]);
    }
}

int heap_extrair_min(Heap *h) {
    int min = h->dados[0];
    h->tamanho--;
    if (h->tamanho > 0) {
        trocar(h, 0, h->tamanho);          /* o último passa para a raiz */
        descer(h, 0);
    }
    h->pos[min] = -1;
    return min;
}
