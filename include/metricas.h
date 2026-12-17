#ifndef METRICAS_H
#define METRICAS_H

/* Contadores usados para confrontar a análise teórica com a execução. */
typedef struct {
    unsigned long long comparacoes;  /* comparações entre chaves */
    unsigned long long movimentos;   /* cópias de um registro Veiculo */
} Metricas;

#endif
