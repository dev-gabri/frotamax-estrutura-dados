#ifndef METRICAS_H
#define METRICAS_H

/* Acumula a cada chamada; quem chama zera antes de medir. */
typedef struct {
    unsigned long long comparacoes;
    unsigned long long movimentos;   /* uma troca conta 3 cópias de Veiculo */
} Metricas;

#endif
