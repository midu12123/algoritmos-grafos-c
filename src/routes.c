/*
 * routes.c - Caminho mais curto entre dois vértices de um grafo pesado.
 *
 * Utilização:
 *   ./routes <ficheiro> <origem> <destino>   caminho mais curto (Dijkstra com heap)
 *   ./routes --bench <vertices> <arestas>    compara heap vs. versão ingénua num grafo aleatório
 *   ./routes --teste                         verifica que as duas versões dão o mesmo resultado
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dijkstra.h"
#include "graph.h"

static double segundos(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec * 1e-9;
}

static const char *nome_de(const Grafo *g, int v, char *buf) {
    if (g->nome) return g->nome[v];
    sprintf(buf, "%d", v);
    return buf;
}

static int caminho_mais_curto(const char *ficheiro, const char *so, const char *sd) {
    Grafo *g = grafo_ler(ficheiro);
    if (!g) return 1;

    int o = grafo_indice(g, so), d = grafo_indice(g, sd);
    if (o < 0 || d < 0) {
        fprintf(stderr, "Vértice desconhecido: %s\n", o < 0 ? so : sd);
        grafo_libertar(g);
        return 1;
    }

    double *dist = malloc((size_t)g->nv * sizeof(double));
    int *ant = malloc((size_t)g->nv * sizeof(int));
    int *cam = malloc((size_t)g->nv * sizeof(int));
    if (!dist || !ant || !cam) { fprintf(stderr, "Sem memória\n"); return 1; }

    dijkstra_heap(g, o, dist, ant);
    char b1[16], b2[16];
    if (dist[d] >= INFINITO) {
        printf("Não há caminho de %s para %s\n", so, sd);
    } else {
        int n = dijkstra_caminho(ant, d, cam, g->nv);
        printf("Distância: %g\n", dist[d]);
        printf("Caminho (%d paragens): ", n);
        for (int i = 0; i < n; i++) printf("%s%s", i ? " -> " : "", nome_de(g, cam[i], b1));
        printf("\n");
        for (int i = 1; i < n; i++)
            printf("  %-12s -> %-12s %8g  (acumulado %g)\n", nome_de(g, cam[i - 1], b1),
                   nome_de(g, cam[i], b2), dist[cam[i]] - dist[cam[i - 1]], dist[cam[i]]);
    }
    free(dist); free(ant); free(cam);
    grafo_libertar(g);
    return 0;
}

static int bench(int nv, int na) {
    Grafo *g = grafo_aleatorio(nv, na, 12345);
    double *d1 = malloc((size_t)nv * sizeof(double)), *d2 = malloc((size_t)nv * sizeof(double));
    int *a1 = malloc((size_t)nv * sizeof(int)), *a2 = malloc((size_t)nv * sizeof(int));
    if (!d1 || !d2 || !a1 || !a2) { fprintf(stderr, "Sem memória\n"); return 1; }

    printf("Grafo aleatório: %d vértices, %d arestas\n", nv, g->na / 2);

    double t0 = segundos();
    dijkstra_heap(g, 0, d1, a1);
    double t_heap = segundos() - t0;
    printf("  Dijkstra com heap   : %9.4f s\n", t_heap);

    t0 = segundos();
    dijkstra_ingenuo(g, 0, d2, a2);
    double t_ing = segundos() - t0;
    printf("  Dijkstra ingénuo    : %9.4f s\n", t_ing);

    int iguais = 1;
    for (int v = 0; v < nv; v++) if (d1[v] != d2[v]) { iguais = 0; break; }
    printf("  Resultados iguais   : %s\n", iguais ? "sim" : "NÃO");
    if (t_heap > 0) printf("  Aceleração          : %.0fx\n", t_ing / t_heap);

    free(d1); free(d2); free(a1); free(a2);
    grafo_libertar(g);
    return iguais ? 0 : 1;
}

static int teste(void) {
    int falhas = 0, casos = 0;
    for (unsigned s = 1; s <= 200; s++) {
        int nv = 1 + (int)(s * 7919u % 300);
        int na = nv - 1 + (int)(s * 104729u % (unsigned)(3 * nv + 1));
        Grafo *g = grafo_aleatorio(nv, na, s);
        double *d1 = malloc((size_t)nv * sizeof(double)), *d2 = malloc((size_t)nv * sizeof(double));
        int *a1 = malloc((size_t)nv * sizeof(int)), *a2 = malloc((size_t)nv * sizeof(int));
        int origem = (int)(s % (unsigned)nv);
        dijkstra_heap(g, origem, d1, a1);
        dijkstra_ingenuo(g, origem, d2, a2);
        for (int v = 0; v < nv; v++) {
            /* o caminho reconstruído tem de ter exatamente o custo indicado */
            double custo = 0;
            for (int x = v; a1[x] != -1; x = a1[x]) {
                double melhor = INFINITO;
                for (int a = g->inicio[a1[x]]; a < g->inicio[a1[x] + 1]; a++)
                    if (g->destino[a] == x && g->peso[a] < melhor) melhor = g->peso[a];
                custo += melhor;
            }
            if (d1[v] != d2[v] || custo != d1[v]) { falhas++; break; }
        }
        casos++;
        free(d1); free(d2); free(a1); free(a2);
        grafo_libertar(g);
    }
    printf("%d grafos aleatórios testados: %s\n", casos, falhas ? "FALHOU" : "todos corretos");
    return falhas ? 1 : 0;
}

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "--teste") == 0) return teste();
    if (argc == 4 && strcmp(argv[1], "--bench") == 0) return bench(atoi(argv[2]), atoi(argv[3]));
    if (argc == 4) return caminho_mais_curto(argv[1], argv[2], argv[3]);

    fprintf(stderr,
            "Uso:\n"
            "  %s <ficheiro> <origem> <destino>\n"
            "  %s --bench <vertices> <arestas>\n"
            "  %s --teste\n", argv[0], argv[0], argv[0]);
    return 1;
}
