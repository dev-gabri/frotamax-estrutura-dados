#ifndef BUSCA_H
#define BUSCA_H

#include "metricas.h"
#include "veiculo.h"

#define NAO_ENCONTRADO ((size_t)-1)

size_t busca_sequencial(const Veiculo *v, size_t n, const char *placa, Metricas *m);

/* Exige v ordenado por placa. */
size_t busca_binaria(const Veiculo *v, size_t n, const char *placa, Metricas *m);

/* Exige v ordenado por km. Devolve a primeira posição com km >= minimo, ou n. */
size_t primeiro_com_km(const Veiculo *v, size_t n, int minimo, Metricas *m);

#endif
