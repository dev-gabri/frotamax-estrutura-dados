#ifndef ABB_H
#define ABB_H

#include "lista.h"
#include "metricas.h"

typedef struct No {
    Veiculo veiculo;
    struct No *esq, *dir;
} No;

/* Ordenada pela placa e sem balanceamento: a altura depende da ordem de inserção. */
typedef struct {
    No *raiz;
    size_t tamanho;
} Abb;

typedef enum { ABB_OK, ABB_DUPLICADO, ABB_SEM_MEMORIA } AbbResultado;

void abb_iniciar(Abb *a);
AbbResultado abb_inserir(Abb *a, const Veiculo *v, Metricas *m);
Veiculo *abb_buscar(const Abb *a, const char *placa, Metricas *m);
bool abb_remover(Abb *a, const char *placa, Metricas *m);
size_t abb_altura(const Abb *a);  /* 0 se vazia, 1 se só houver a raiz */

/* Copia os veículos para o fim da lista, em ordem crescente de placa. */
bool abb_em_ordem(const Abb *a, Lista *saida);
void abb_liberar(Abb *a);

#endif
