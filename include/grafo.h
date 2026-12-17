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

/* Grafo não direcionado e ponderado, em listas de adjacência. */
typedef struct {
    Vertice *vertices;
    int total, capacidade;
} Grafo;

void grafo_iniciar(Grafo *g);
int grafo_vertice(Grafo *g, const char *nome);  /* índice do novo vértice ou -1 */
int grafo_indice(const Grafo *g, const char *nome);
bool grafo_ligar(Grafo *g, int a, int b, int km);

/* Busca em largura: menor número de trechos até cada vértice. */
bool grafo_largura(const Grafo *g, int origem, int *trechos);

/* Dijkstra: menor distância em km; anterior[] permite refazer o caminho. */
bool grafo_dijkstra(const Grafo *g, int origem, int *dist, int *anterior);
void grafo_liberar(Grafo *g);

#endif
