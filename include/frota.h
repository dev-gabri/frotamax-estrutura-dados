#ifndef FROTA_H
#define FROTA_H

#include "abb.h"
#include "grafo.h"

/* Regras do problema: ABB com os veículos e grafo com as unidades. */
typedef struct {
    Abb veiculos;
    Grafo unidades;
} Frota;

typedef struct {
    Veiculo veiculo;
    int distancia;  /* km até a unidade solicitante */
} Candidato;

void frota_iniciar(Frota *f);
void frota_liberar(Frota *f);

/* Devolvem o total lido ou -1; em caso de erro, a mensagem vai para stderr. */
int frota_carregar_rotas(Frota *f, const char *arquivo);
int frota_carregar_veiculos(Frota *f, const char *arquivo);

/* Escolhe, entre os disponíveis da categoria e com revisão em dia, o veículo mais
 * próximo; em caso de empate, o de menor km. Devolve a quantidade de candidatos. */
int frota_escolher(const Frota *f, int unidade, const char *categoria, Candidato *melhor);

#endif
