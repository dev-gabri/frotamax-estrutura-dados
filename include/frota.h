#ifndef FROTA_H
#define FROTA_H

#include "abb.h"
#include "grafo.h"

typedef struct {
    Abb veiculos;
    Grafo unidades;
} Frota;

typedef struct {
    Veiculo veiculo;
    int distancia;  /* em km, pela rota mais curta */
} Candidato;

void frota_iniciar(Frota *f);
void frota_liberar(Frota *f);

/* Devolvem o número de linhas lidas. Em erro, escrevem arquivo e linha em stderr e
 * devolvem -1. As rotas vêm primeiro: cada veículo precisa de uma unidade existente. */
int frota_carregar_rotas(Frota *f, const char *arquivo);
int frota_carregar_veiculos(Frota *f, const char *arquivo);

/* Procura o veículo disponível mais próximo, com revisão em dia; no empate, vale o
 * menor km. Devolve o número de candidatos, ou -1 se faltar memória. Com 0 ou -1,
 * *melhor não é preenchido. */
int frota_escolher(const Frota *f, int unidade, const char *categoria, Candidato *melhor);

#endif
