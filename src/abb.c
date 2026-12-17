#include "abb.h"

#include <stdlib.h>
#include <string.h>

void abb_iniciar(Abb *a) {
    a->raiz = NULL;
    a->tamanho = 0;
}

/* Devolve o endereço do ponteiro (raiz, esq ou dir) que leva à placa, ou do ponteiro
 * nulo onde ela entraria. Alterar *p basta para ligar ou desligar o nó, até na raiz. */
static No **localizar(No **p, const char *placa, Metricas *m) {
    while (*p) {
        m->comparacoes++;
        int c = strcmp(placa, (*p)->veiculo.placa);
        if (c == 0) break;
        p = c < 0 ? &(*p)->esq : &(*p)->dir;
    }
    return p;
}

AbbResultado abb_inserir(Abb *a, const Veiculo *v, Metricas *m) {
    No **p = localizar(&a->raiz, v->placa, m);
    if (*p) return ABB_DUPLICADO;
    No *novo = malloc(sizeof *novo);
    if (!novo) return ABB_SEM_MEMORIA;
    novo->veiculo = *v;
    novo->esq = novo->dir = NULL;
    *p = novo;
    a->tamanho++;
    return ABB_OK;
}

Veiculo *abb_buscar(const Abb *a, const char *placa, Metricas *m) {
    No *raiz = a->raiz;
    No **p = localizar(&raiz, placa, m);
    return *p ? &(*p)->veiculo : NULL;
}

bool abb_remover(Abb *a, const char *placa, Metricas *m) {
    No **p = localizar(&a->raiz, placa, m);
    No *alvo = *p;
    if (!alvo) return false;

    if (alvo->esq && alvo->dir) {
        /* recebe os dados do sucessor; o nó a liberar passa a ser o do sucessor */
        No **s = &alvo->dir;
        while ((*s)->esq) s = &(*s)->esq;
        alvo->veiculo = (*s)->veiculo;
        p = s;
        alvo = *s;
    }
    /* alvo tem no máximo um filho: o sucessor nunca tem filho esquerdo */
    *p = alvo->esq ? alvo->esq : alvo->dir;
    free(alvo);
    a->tamanho--;
    return true;
}

static size_t altura(const No *n) {
    if (!n) return 0;
    size_t e = altura(n->esq), d = altura(n->dir);
    return 1 + (e > d ? e : d);
}

size_t abb_altura(const Abb *a) { return altura(a->raiz); }

static bool em_ordem(const No *n, Lista *saida) {
    return !n || (em_ordem(n->esq, saida) && lista_adicionar(saida, &n->veiculo) &&
                  em_ordem(n->dir, saida));
}

bool abb_em_ordem(const Abb *a, Lista *saida) { return em_ordem(a->raiz, saida); }

static void liberar(No *n) {
    if (!n) return;
    liberar(n->esq);
    liberar(n->dir);
    free(n);
}

void abb_liberar(Abb *a) {
    liberar(a->raiz);
    abb_iniciar(a);
}
