#ifndef GRAFO_H
#define GRAFO_H

#include <stdbool.h>
#include <stddef.h>

#define INALCANCAVEL (-1)
#define TAM_NOME 32

typedef struct Aresta {
    int destino;
    int km;
    struct Aresta *prox;
} Aresta;

typedef struct {
    char nome[TAM_NOME];
    Aresta *vizinhos;
} Vertice;

/* Não direcionado: cada ligação gera uma Aresta na lista de cada ponta. */
typedef struct {
    Vertice *vertices;
    int total, capacidade;
} Grafo;

void grafo_iniciar(Grafo *g);
int grafo_vertice(Grafo *g, const char *nome);  /* -1 se o nome já existir ou faltar memória */
int grafo_indice(const Grafo *g, const char *nome);
bool grafo_ligar(Grafo *g, int a, int b, int km);

/* Preenche trechos[] com o menor número de arestas desde a origem. */
bool grafo_largura(const Grafo *g, int origem, int *trechos);

/* Preenche dist[] em km; anterior[v] é o vértice antes de v na rota ou -1. */
bool grafo_dijkstra(const Grafo *g, int origem, int *dist, int *anterior);
void grafo_liberar(Grafo *g);

#endif
