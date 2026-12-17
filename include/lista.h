#ifndef LISTA_H
#define LISTA_H

#include "veiculo.h"

/* Vetor dinâmico: dobra a capacidade quando enche (inserção O(1) amortizada). */
typedef struct {
    Veiculo *itens;
    size_t tamanho;
    size_t capacidade;
} Lista;

void lista_iniciar(Lista *l);
bool lista_adicionar(Lista *l, const Veiculo *v);
void lista_liberar(Lista *l);

#endif
