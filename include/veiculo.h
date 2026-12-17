#ifndef VEICULO_H
#define VEICULO_H

#include <stdbool.h>
#include <stddef.h>

#define TAM_PLACA 8      /* 7 caracteres + '\0' */
#define TAM_MODELO 24
#define TAM_CATEGORIA 12

typedef enum { DISPONIVEL = 'D', EM_USO = 'U', MANUTENCAO = 'M' } Situacao;

typedef struct {
    char placa[TAM_PLACA];          /* chave da ABB */
    char modelo[TAM_MODELO];
    char categoria[TAM_CATEGORIA];
    int unidade;                    /* vértice do grafo onde o veículo está */
    int km;                         /* hodômetro atual */
    int km_revisao;                 /* hodômetro da próxima revisão */
    Situacao situacao;
} Veiculo;

/* Retorna < 0, 0 ou > 0, como strcmp. */
typedef int (*Comparador)(const Veiculo *a, const Veiculo *b);

int comparar_placa(const Veiculo *a, const Veiculo *b);
int comparar_km(const Veiculo *a, const Veiculo *b);
int comparar_revisao(const Veiculo *a, const Veiculo *b);

/* Aceita os formatos ABC1234 e ABC1D23, em maiúsculas. */
bool placa_valida(const char *placa);
int km_ate_revisao(const Veiculo *v);
const char *nome_situacao(Situacao s);

#endif
