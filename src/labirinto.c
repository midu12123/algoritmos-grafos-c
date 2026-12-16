/*
 * labirinto.c - Resolve labirintos com BFS e com A*, e compara os dois.
 *
 * O labirinto é uma grelha: '#' é parede, 'S' a partida, 'G' a chegada e
 * qualquer outro carácter é passagem. Move-se nas 4 direções, com custo 1.
 *
 *  - BFS explora por "camadas" de distância: encontra sempre o caminho mais
 *    curto, mas visita tudo o que está mais perto do que o objetivo.
 *  - A* ordena a exploração por g + h, em que g é a distância já percorrida e
 *    h uma estimativa do que falta (distância de Manhattan). Como h nunca
 *    sobrestima, o caminho continua a ser ótimo, mas visita menos células.
 *
 * Utilização:
 *   ./labirinto <ficheiro>                     resolve e desenha o caminho
 *   ./labirinto --gerar <largura> <altura> [semente]   gera um labirinto aleatório
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "heap.h"

typedef struct {
    int   larg, alt;
    char *celula;     /* larg*alt caracteres */
    int   inicio, fim;
} Labirinto;

static void *xmalloc(size_t n) {
    void *p = malloc(n);
    if (!p) { fprintf(stderr, "Sem memória\n"); exit(1); }
    return p;
}

static Labirinto *ler(const char *ficheiro) {
    FILE *f = fopen(ficheiro, "r");
    if (!f) { perror(ficheiro); return NULL; }

    /* Lê todas as linhas para memória e mede o tamanho */
    size_t cap = 1 << 16, n = 0;
    char *texto = xmalloc(cap);
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (n + 2 >= cap) { cap *= 2; texto = realloc(texto, cap); if (!texto) exit(1); }
        if (c != '\r') texto[n++] = (char)c;
    }
    fclose(f);
    if (n == 0 || texto[n - 1] != '\n') texto[n++] = '\n';
    texto[n] = '\0';

    int larg = 0, alt = 0, cur = 0;
    for (size_t i = 0; i < n; i++) {
        if (texto[i] == '\n') { if (cur > larg) larg = cur; alt++; cur = 0; }
        else cur++;
    }

    Labirinto *l = xmalloc(sizeof *l);
    l->larg = larg; l->alt = alt;
    l->celula = xmalloc((size_t)larg * (size_t)alt);
    memset(l->celula, '#', (size_t)larg * (size_t)alt);   /* linhas curtas: resto é parede */
    l->inicio = l->fim = -1;

    int x = 0, y = 0;
    for (size_t i = 0; i < n; i++) {
        if (texto[i] == '\n') { y++; x = 0; continue; }
        int k = y * larg + x;
        l->celula[k] = texto[i];
        if (texto[i] == 'S') l->inicio = k;
        if (texto[i] == 'G') l->fim = k;
        x++;
    }
    free(texto);

    if (l->inicio < 0 || l->fim < 0) {
        fprintf(stderr, "%s: o labirinto tem de ter um 'S' e um 'G'\n", ficheiro);
        free(l->celula); free(l);
        return NULL;
    }
    return l;
}

/* Vizinhos válidos (dentro da grelha e que não são parede). Devolve quantos. */
static int vizinhos(const Labirinto *l, int k, int viz[4]) {
    int x = k % l->larg, y = k / l->larg, n = 0;
    static const int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d], ny = y + dy[d];
        if (nx < 0 || ny < 0 || nx >= l->larg || ny >= l->alt) continue;
        int nk = ny * l->larg + nx;
        if (l->celula[nk] != '#') viz[n++] = nk;
    }
    return n;
}

/* Pesquisa em largura com uma fila num vetor. Devolve o comprimento do caminho, ou -1. */
static int bfs(const Labirinto *l, int *ant, int *visitados) {
    int total = l->larg * l->alt;
    int *dist = xmalloc((size_t)total * sizeof(int));
    int *fila = xmalloc((size_t)total * sizeof(int));
    for (int i = 0; i < total; i++) { dist[i] = -1; ant[i] = -1; }

    int cabeca = 0, cauda = 0;
    fila[cauda++] = l->inicio;
    dist[l->inicio] = 0;
    *visitados = 0;
    while (cabeca < cauda) {
        int u = fila[cabeca++];
        (*visitados)++;
        if (u == l->fim) break;
        int viz[4], nv = vizinhos(l, u, viz);
        for (int i = 0; i < nv; i++)
            if (dist[viz[i]] == -1) {
                dist[viz[i]] = dist[u] + 1;
                ant[viz[i]] = u;
                fila[cauda++] = viz[i];
            }
    }
    int res = dist[l->fim];
    free(dist); free(fila);
    return res;
}

static int manhattan(const Labirinto *l, int a, int b) {
    return abs(a % l->larg - b % l->larg) + abs(a / l->larg - b / l->larg);
}

/* A* com o min-heap indexado. Devolve o comprimento do caminho, ou -1. */
static int a_estrela(const Labirinto *l, int *ant, int *visitados) {
    int total = l->larg * l->alt;
    int *g = xmalloc((size_t)total * sizeof(int));
    char *fechado = calloc((size_t)total, 1);
    if (!fechado) exit(1);
    for (int i = 0; i < total; i++) { g[i] = -1; ant[i] = -1; }

    Heap *h = heap_criar(total);
    g[l->inicio] = 0;
    heap_inserir_ou_diminuir(h, l->inicio, manhattan(l, l->inicio, l->fim));
    *visitados = 0;

    while (!heap_vazio(h)) {
        int u = heap_extrair_min(h);
        fechado[u] = 1;
        (*visitados)++;
        if (u == l->fim) break;
        int viz[4], nv = vizinhos(l, u, viz);
        for (int i = 0; i < nv; i++) {
            int v = viz[i];
            if (fechado[v]) continue;
            int ng = g[u] + 1;
            if (g[v] == -1 || ng < g[v]) {
                g[v] = ng;
                ant[v] = u;
                int hv = manhattan(l, v, l->fim);
                /* em caso de empate em f = g + h, prefere a célula mais perto do objetivo */
                heap_inserir_ou_diminuir(h, v, ng + hv + hv * 1e-6);
            }
        }
    }
    int res = fechado[l->fim] ? g[l->fim] : -1;
    heap_libertar(h);
    free(g); free(fechado);
    return res;
}

static void desenhar(const Labirinto *l, const int *ant) {
    char *copia = xmalloc((size_t)l->larg * (size_t)l->alt);
    memcpy(copia, l->celula, (size_t)l->larg * (size_t)l->alt);
    for (int k = ant[l->fim]; k != -1 && k != l->inicio; k = ant[k]) copia[k] = '*';
    for (int y = 0; y < l->alt; y++) {
        fwrite(copia + (size_t)y * (size_t)l->larg, 1, (size_t)l->larg, stdout);
        putchar('\n');
    }
    free(copia);
}

/* Gera um labirinto perfeito (um só caminho entre quaisquer duas células)
   com uma pesquisa em profundidade aleatória, usando uma pilha explícita. */
static int gerar(int lc, int ac, unsigned semente) {
    int larg = 2 * lc + 1, alt = 2 * ac + 1;
    char *m = xmalloc((size_t)larg * (size_t)alt);
    memset(m, '#', (size_t)larg * (size_t)alt);
    int *pilha = xmalloc((size_t)lc * (size_t)ac * sizeof(int));
    char *visto = calloc((size_t)lc * (size_t)ac, 1);
    if (!visto) return 1;
    srand(semente);

    int topo = 0;
    pilha[topo++] = 0;
    visto[0] = 1;
    m[1 * larg + 1] = ' ';
    while (topo > 0) {
        int c = pilha[topo - 1], cx = c % lc, cy = c / lc;
        int opcoes[4], n = 0;
        static const int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
        for (int d = 0; d < 4; d++) {
            int nx = cx + dx[d], ny = cy + dy[d];
            if (nx >= 0 && ny >= 0 && nx < lc && ny < ac && !visto[ny * lc + nx]) opcoes[n++] = d;
        }
        if (n == 0) { topo--; continue; }          /* beco sem saída: recuar */
        int d = opcoes[rand() % n];
        int nx = cx + dx[d], ny = cy + dy[d];
        m[(2 * cy + 1 + dy[d]) * larg + (2 * cx + 1 + dx[d])] = ' ';   /* derruba a parede */
        m[(2 * ny + 1) * larg + (2 * nx + 1)] = ' ';
        visto[ny * lc + nx] = 1;
        pilha[topo++] = ny * lc + nx;
    }
    /* abre alguns atalhos para haver mais do que um caminho */
    for (int i = 0; i < lc * ac / 10; i++) {
        int x = 1 + rand() % (larg - 2), y = 1 + rand() % (alt - 2);
        if ((x + y) % 2 == 1) m[y * larg + x] = ' ';
    }
    m[1 * larg + 1] = 'S';
    m[(alt - 2) * larg + (larg - 2)] = 'G';
    for (int y = 0; y < alt; y++) {
        fwrite(m + (size_t)y * (size_t)larg, 1, (size_t)larg, stdout);
        putchar('\n');
    }
    free(m); free(pilha); free(visto);
    return 0;
}

int main(int argc, char *argv[]) {
    if ((argc == 4 || argc == 5) && strcmp(argv[1], "--gerar") == 0) {
        int lc = atoi(argv[2]), ac = atoi(argv[3]);
        if (lc < 2 || ac < 2) { fprintf(stderr, "Dimensões demasiado pequenas\n"); return 1; }
        return gerar(lc, ac, argc == 5 ? (unsigned)atoi(argv[4]) : 1u);
    }
    if (argc != 2) {
        fprintf(stderr, "Uso:\n  %s <ficheiro>\n  %s --gerar <largura> <altura> [semente]\n",
                argv[0], argv[0]);
        return 1;
    }

    Labirinto *l = ler(argv[1]);
    if (!l) return 1;
    int total = l->larg * l->alt;
    int *ant_bfs = xmalloc((size_t)total * sizeof(int));
    int *ant_a = xmalloc((size_t)total * sizeof(int));

    int vis_bfs, vis_a;
    int c_bfs = bfs(l, ant_bfs, &vis_bfs);
    int c_a = a_estrela(l, ant_a, &vis_a);

    if (c_a < 0) {
        printf("Não há caminho de S para G\n");
    } else {
        if (l->larg <= 120 && l->alt <= 60) desenhar(l, ant_a);
        printf("\nLabirinto %dx%d\n", l->larg, l->alt);
        printf("  %-5s comprimento %5d   células exploradas %7d\n", "BFS", c_bfs, vis_bfs);
        printf("  %-5s comprimento %5d   células exploradas %7d\n", "A*", c_a, vis_a);
        if (vis_a > 0) printf("  O A* explorou %.0f%% menos células\n", 100.0 * (vis_bfs - vis_a) / vis_bfs);
    }
    free(ant_bfs); free(ant_a);
    free(l->celula); free(l);
    return 0;
}
