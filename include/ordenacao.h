#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "metricas.h"
#include "veiculo.h"

void insertion_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m);

/* Único que pode falhar: precisa de um vetor auxiliar de n posições. */
bool merge_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m);

void quick_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m);

#endif
