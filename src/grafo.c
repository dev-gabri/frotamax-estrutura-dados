#include "grafo.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void grafo_iniciar(Grafo *g) {
    g->vertices = NULL;
    g->total = g->capacidade = 0;
}

int grafo_vertice(Grafo *g, const char *nome) {
    if (grafo_indice(g, nome) >= 0) return -1;
    if (g->total == g->capacidade) {
        int nova = g->capacidade ? g->capacidade * 2 : 8;
        Vertice *p = realloc(g->vertices, (size_t)nova * sizeof *p);
        if (!p) return -1;
        g->vertices = p;
        g->capacidade = nova;
    }
    Vertice *v = &g->vertices[g->total];
    snprintf(v->nome, sizeof v->nome, "%s", nome);
    v->vizinhos = NULL;
    return g->total++;
}

int grafo_indice(const Grafo *g, const char *nome) {
    for (int i = 0; i < g->total; i++)
        if (strcmp(g->vertices[i].nome, nome) == 0) return i;
    return -1;
}

static bool existe(const Grafo *g, int v) { return v >= 0 && v < g->total; }

bool grafo_ligar(Grafo *g, int a, int b, int km) {
    /* Dijkstra exige pesos não negativos; distância de estrada é sempre positiva */
    if (!existe(g, a) || !existe(g, b) || a == b || km <= 0) return false;
    Aresta *ida = malloc(sizeof *ida), *volta = malloc(sizeof *volta);
    if (!ida || !volta) {
        free(ida);
        free(volta);
        return false;
    }
    *ida = (Aresta){b, km, g->vertices[a].vizinhos};
    g->vertices[a].vizinhos = ida;
    *volta = (Aresta){a, km, g->vertices[b].vizinhos};
    g->vertices[b].vizinhos = volta;
    return true;
}

bool grafo_largura(const Grafo *g, int origem, int *trechos) {
    if (!existe(g, origem)) return false;
    int *fila = malloc((size_t)g->total * sizeof *fila);
    if (!fila) return false;
    for (int i = 0; i < g->total; i++) trechos[i] = INALCANCAVEL;

    int inicio = 0, fim = 0;
    trechos[origem] = 0;
    fila[fim++] = origem;
    while (inicio < fim) {
        int u = fila[inicio++];
        for (const Aresta *a = g->vertices[u].vizinhos; a; a = a->prox) {
            if (trechos[a->destino] != INALCANCAVEL) continue;
            trechos[a->destino] = trechos[u] + 1;
            fila[fim++] = a->destino;
        }
    }
    free(fila);
    return true;
}

bool grafo_dijkstra(const Grafo *g, int origem, int *dist, int *anterior) {
    if (!existe(g, origem)) return false;
    bool *fechado = calloc((size_t)g->total, sizeof *fechado);
    if (!fechado) return false;
    for (int i = 0; i < g->total; i++) {
        dist[i] = INT_MAX;
        anterior[i] = -1;
    }
    dist[origem] = 0;

    for (;;) {
        int u = -1;  /* vértice aberto com a menor distância conhecida */
        for (int i = 0; i < g->total; i++)
            if (!fechado[i] && dist[i] != INT_MAX && (u < 0 || dist[i] < dist[u])) u = i;
        if (u < 0) break;
        fechado[u] = true;

        for (const Aresta *a = g->vertices[u].vizinhos; a; a = a->prox) {
            if (a->km < dist[a->destino] - dist[u]) {  /* relaxamento, sem estourar int */
                dist[a->destino] = dist[u] + a->km;
                anterior[a->destino] = u;
            }
        }
    }
    for (int i = 0; i < g->total; i++)
        if (dist[i] == INT_MAX) dist[i] = INALCANCAVEL;
    free(fechado);
    return true;
}

void grafo_liberar(Grafo *g) {
    for (int i = 0; i < g->total; i++) {
        for (Aresta *a = g->vertices[i].vizinhos; a;) {
            Aresta *prox = a->prox;
            free(a);
            a = prox;
        }
    }
    free(g->vertices);
    grafo_iniciar(g);
}
