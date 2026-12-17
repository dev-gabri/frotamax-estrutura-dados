#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "metricas.h"
#include "veiculo.h"

void insertion_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m);

/* Aloca n registros auxiliares; devolve false, sem alterar v, se faltar memória. */
bool merge_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m);

void quick_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m);

#endif
