#include "busca.h"

#include <string.h>

size_t busca_sequencial(const Veiculo *v, size_t n, const char *placa, Metricas *m) {
    for (size_t i = 0; i < n; i++) {
        m->comparacoes++;
        if (strcmp(v[i].placa, placa) == 0) return i;
    }
    return NAO_ENCONTRADO;
}

size_t busca_binaria(const Veiculo *v, size_t n, const char *placa, Metricas *m) {
    size_t ini = 0, fim = n;  /* intervalo semiaberto [ini, fim) */
    while (ini < fim) {
        size_t meio = ini + (fim - ini) / 2;  /* evita estouro de ini + fim */
        m->comparacoes++;
        int c = strcmp(placa, v[meio].placa);
        if (c == 0) return meio;
        if (c < 0) fim = meio;
        else ini = meio + 1;
    }
    return NAO_ENCONTRADO;
}

size_t primeiro_com_km(const Veiculo *v, size_t n, int minimo, Metricas *m) {
    size_t ini = 0, fim = n;
    while (ini < fim) {
        size_t meio = ini + (fim - ini) / 2;
        m->comparacoes++;
        if (v[meio].km < minimo) ini = meio + 1;
        else fim = meio;
    }
    return ini;
}
