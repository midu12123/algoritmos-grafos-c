# Algoritmos em grafos em C: Dijkstra e A*

Projeto pessoal de algoritmos e estruturas de dados em C, no seguimento da cadeira de **Algoritmos e Estruturas de Dados** da Licenciatura em Engenharia Eletrónica (LEE) do Instituto Superior Técnico.

Todas as estruturas foram escritas de raiz, sem bibliotecas externas:

- **Min-heap binário indexado** com *decrease-key* em O(log n): [`heap.c`](src/heap.c)
- **Grafo em listas de adjacência compactas (CSR):** todas as arestas num só vetor, o que é mais leve e mais rápido de percorrer do que listas ligadas. Ver [`grafo.c`](src/grafo.c).
- **Dijkstra** em duas versões, com heap e ingénua, para comparar: [`dijkstra.c`](src/dijkstra.c)
- **BFS e A\*** em labirintos, e um gerador de labirintos aleatórios: [`labirinto.c`](src/labirinto.c)

## 1. Caminho mais curto entre cidades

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

As distâncias em [`exemplos/portugal.txt`](exemplos/portugal.txt) são aproximadas e servem só de exemplo. O formato do ficheiro está descrito no próprio ficheiro.

## 2. Heap vs. versão ingénua

As duas versões do Dijkstra só diferem na forma de encontrar o próximo vértice: procurar o mínimo num vetor custa O(V) por passo, ou seja **O(V²)** no total, enquanto o heap faz o mesmo em O(log V), dando **O((V + A) log V)**. Com `--bench` corre-se as duas no mesmo grafo aleatório:

| Vértices | Arestas | Com heap | Ingénuo | Aceleração |
|---:|---:|---:|---:|---:|
| 20 000 | 100 000 | 0,007 s | 1,36 s | **184×** |
| 100 000 | 500 000 | 0,043 s | 38,7 s | **896×** |

*(Medido numa máquina Linux com 2 núcleos. Os tempos variam de máquina para máquina, mas a diferença de ordem de grandeza mantém-se.)*

## 3. Labirintos: BFS vs. A*

O BFS explora por camadas de distância e o A* dá prioridade às células que parecem mais perto do objetivo (`g + h`, com `h` = distância de Manhattan). Os dois encontram o caminho ótimo, mas o A* explora muito menos quando o espaço é aberto:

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

Num labirinto "perfeito", cheio de becos, a heurística ajuda pouco, porque o caminho real dá muitas voltas em relação à linha reta. Por exemplo, em [`exemplos/labirinto.txt`](exemplos/labirinto.txt) o A* explora 558 células e o BFS 683 (18% menos). Num labirinto gerado de 801×801 a diferença é praticamente nula. Esta comparação mostra bem quando é que uma heurística compensa.

Para gerar labirintos aleatórios (pesquisa em profundidade com pilha explícita e alguns atalhos):

```
./labirinto --gerar 30 12 7 > meu_labirinto.txt
```

## Compilar e testar

```
make            # compila ./rotas e ./labirinto
make teste      # testes automáticos e exemplos
```

O `./rotas --teste` corre os dois Dijkstras em 200 grafos aleatórios e confirma que dão as mesmas distâncias e que cada caminho reconstruído tem exatamente o custo indicado. O código também passa no **valgrind** sem fugas de memória.
