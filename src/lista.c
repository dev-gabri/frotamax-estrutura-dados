#include "lista.h"

#include <stdlib.h>

void lista_iniciar(Lista *l) {
    l->itens = NULL;
    l->tamanho = l->capacidade = 0;
}

bool lista_adicionar(Lista *l, const Veiculo *v) {
    if (l->tamanho == l->capacidade) {
        size_t nova = l->capacidade ? l->capacidade * 2 : 16;
        Veiculo *p = realloc(l->itens, nova * sizeof *p);
        if (!p) return false;  /* realloc que falha preserva o bloco original */
        l->itens = p;
        l->capacidade = nova;
    }
    l->itens[l->tamanho++] = *v;
    return true;
}

void lista_liberar(Lista *l) {
    free(l->itens);
    lista_iniciar(l);
}
