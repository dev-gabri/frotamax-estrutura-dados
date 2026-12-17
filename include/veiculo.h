#ifndef VEICULO_H
#define VEICULO_H

#include <stdbool.h>
#include <stddef.h>

#define TAM_PLACA 8      /* inclui o '\0' */
#define TAM_MODELO 24
#define TAM_CATEGORIA 12

typedef enum { DISPONIVEL = 'D', EM_USO = 'U', MANUTENCAO = 'M' } Situacao;

typedef struct {
    char placa[TAM_PLACA];          /* chave da ABB */
    char modelo[TAM_MODELO];
    char categoria[TAM_CATEGORIA];
    int unidade;                    /* índice do vértice no grafo de unidades */
    int km;
    int km_revisao;                 /* leitura do hodômetro em que a revisão vence */
    Situacao situacao;
} Veiculo;

/* Mesma convenção de strcmp: negativo, zero ou positivo. */
typedef int (*Comparador)(const Veiculo *a, const Veiculo *b);

int comparar_placa(const Veiculo *a, const Veiculo *b);
int comparar_km(const Veiculo *a, const Veiculo *b);
int comparar_revisao(const Veiculo *a, const Veiculo *b);

/* Padrão antigo (ABC1234) ou Mercosul (ABC1D23); letras minúsculas são recusadas. */
bool placa_valida(const char *placa);
int km_ate_revisao(const Veiculo *v);
const char *nome_situacao(Situacao s);

#endif
