/*
 * grafo.c - Construção e leitura de grafos (ver grafo.h).
 */
#include "grafo.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_LINHA 256

static void *xmalloc(size_t n) {
    void *p = malloc(n ? n : 1);
    if (!p) { fprintf(stderr, "Sem memória\n"); exit(1); }
    return p;
}

static char *xstrdup(const char *s) {
    char *c = xmalloc(strlen(s) + 1);
    strcpy(c, s);
    return c;
}

Grafo *grafo_de_arestas(int nv, int na, const int *u, const int *v, const double *w) {
    Grafo *g = xmalloc(sizeof *g);
    g->nv = nv;
    g->na = 2 * na;
    g->inicio = xmalloc((size_t)(nv + 1) * sizeof(int));
    g->destino = xmalloc((size_t)g->na * sizeof(int));
    g->peso = xmalloc((size_t)g->na * sizeof(double));
    g->nome = NULL;

    /* 1.º passo: contar as arestas de cada vértice (grau) */
    int *grau = calloc((size_t)nv, sizeof(int));
    if (!grau) { fprintf(stderr, "Sem memória\n"); exit(1); }
    for (int i = 0; i < na; i++) { grau[u[i]]++; grau[v[i]]++; }

    /* 2.º passo: somas acumuladas dão o início de cada bloco */
    g->inicio[0] = 0;
    for (int i = 0; i < nv; i++) g->inicio[i + 1] = g->inicio[i] + grau[i];

    /* 3.º passo: colocar cada aresta no bloco certo (nos dois sentidos) */
    for (int i = 0; i < nv; i++) grau[i] = g->inicio[i];   /* reaproveita como cursor */
    for (int i = 0; i < na; i++) {
        int a = grau[u[i]]++;
        g->destino[a] = v[i]; g->peso[a] = w[i];
        int b = grau[v[i]]++;
        g->destino[b] = u[i]; g->peso[b] = w[i];
    }
    free(grau);
    return g;
}

int grafo_indice(const Grafo *g, const char *nome) {
    if (g->nome)
        for (int i = 0; i < g->nv; i++)
            if (strcmp(g->nome[i], nome) == 0) return i;
    /* também aceita o índice numérico */
    char *fim;
    long n = strtol(nome, &fim, 10);
    if (*nome != '\0' && *fim == '\0' && n >= 0 && n < g->nv) return (int)n;
    return -1;
}

/* Lê a próxima linha útil (sem comentários nem linhas vazias). */
static int proxima_linha(FILE *f, char *buf) {
    while (fgets(buf, TAM_LINHA, f)) {
        char *p = buf;
        while (isspace((unsigned char)*p)) p++;
        if (*p == '\0' || *p == '#') continue;
        buf[strcspn(buf, "\r\n")] = '\0';
        return 1;
    }
    return 0;
}

/* Procura um vértice por nome, só entre os primeiros n nomes já lidos. */
static int indice_parcial(char **nomes, int nv, const char *s) {
    for (int i = 0; i < nv; i++)
        if (strcmp(nomes[i], s) == 0) return i;
    char *fim;
    long n = strtol(s, &fim, 10);
    if (*s != '\0' && *fim == '\0' && n >= 0 && n < nv) return (int)n;
    return -1;
}

Grafo *grafo_ler(const char *ficheiro) {
    FILE *f = fopen(ficheiro, "r");
    if (!f) { perror(ficheiro); return NULL; }

    char linha[TAM_LINHA];
    int nv, na;
    if (!proxima_linha(f, linha) || sscanf(linha, "%d %d", &nv, &na) != 2 || nv <= 0 || na < 0) {
        fprintf(stderr, "%s: cabeçalho inválido (esperado \"V A\")\n", ficheiro);
        fclose(f);
        return NULL;
    }

    char **nomes = xmalloc((size_t)nv * sizeof(char *));
    int *u = xmalloc((size_t)na * sizeof(int));
    int *v = xmalloc((size_t)na * sizeof(int));
    double *w = xmalloc((size_t)na * sizeof(double));
    int lidos_nomes = 0, ok = 1;

    for (; lidos_nomes < nv; lidos_nomes++) {
        if (!proxima_linha(f, linha)) { ok = 0; break; }
        char nome[TAM_LINHA];
        if (sscanf(linha, "%255s", nome) != 1) { ok = 0; break; }
        nomes[lidos_nomes] = xstrdup(nome);
    }
    if (!ok) fprintf(stderr, "%s: faltam nomes de vértices\n", ficheiro);

    for (int i = 0; ok && i < na; i++) {
        char a[TAM_LINHA], b[TAM_LINHA];
        if (!proxima_linha(f, linha) || sscanf(linha, "%255s %255s %lf", a, b, &w[i]) != 3) {
            fprintf(stderr, "%s: aresta %d inválida\n", ficheiro, i + 1);
            ok = 0;
            break;
        }
        u[i] = indice_parcial(nomes, nv, a);
        v[i] = indice_parcial(nomes, nv, b);
        if (u[i] < 0 || v[i] < 0 || w[i] < 0) {
            fprintf(stderr, "%s: aresta %d (%s %s) com vértice desconhecido ou peso negativo\n",
                    ficheiro, i + 1, a, b);
            ok = 0;
        }
    }
    fclose(f);

    Grafo *g = NULL;
    if (ok) {
        g = grafo_de_arestas(nv, na, u, v, w);
        g->nome = nomes;
    } else {
        for (int i = 0; i < lidos_nomes; i++) free(nomes[i]);
        free(nomes);
    }
    free(u); free(v); free(w);
    return g;
}

/* Gerador pseudo-aleatório simples (xorshift), para resultados reprodutíveis. */
static unsigned estado;
static unsigned aleatorio(void) {
    estado ^= estado << 13;
    estado ^= estado >> 17;
    estado ^= estado << 5;
    return estado;
}

Grafo *grafo_aleatorio(int nv, int na, unsigned semente) {
    if (na < nv - 1) na = nv - 1;
    estado = semente ? semente : 1;
    int *u = xmalloc((size_t)na * sizeof(int));
    int *v = xmalloc((size_t)na * sizeof(int));
    double *w = xmalloc((size_t)na * sizeof(double));
    int i = 0;
    /* árvore aleatória primeiro, para garantir que o grafo é ligado */
    for (int k = 1; k < nv; k++, i++) {
        u[i] = k; v[i] = (int)(aleatorio() % (unsigned)k);
        w[i] = 1 + aleatorio() % 1000;
    }
    for (; i < na; i++) {
        u[i] = (int)(aleatorio() % (unsigned)nv);
        v[i] = (int)(aleatorio() % (unsigned)nv);
        w[i] = 1 + aleatorio() % 1000;
    }
    Grafo *g = grafo_de_arestas(nv, na, u, v, w);
    free(u); free(v); free(w);
    return g;
}

void grafo_libertar(Grafo *g) {
    if (!g) return;
    if (g->nome) {
        for (int i = 0; i < g->nv; i++) free(g->nome[i]);
        free(g->nome);
    }
    free(g->inicio);
    free(g->destino);
    free(g->peso);
    free(g);
}
