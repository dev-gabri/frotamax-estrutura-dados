#include "veiculo.h"

#include <string.h>

int comparar_placa(const Veiculo *a, const Veiculo *b) {
    return strcmp(a->placa, b->placa);
}

int comparar_km(const Veiculo *a, const Veiculo *b) {
    return (a->km > b->km) - (a->km < b->km);
}

int comparar_revisao(const Veiculo *a, const Veiculo *b) {
    int x = km_ate_revisao(a), y = km_ate_revisao(b);
    return (x > y) - (x < y);
}

static bool letra(char c) { return c >= 'A' && c <= 'Z'; }
static bool digito(char c) { return c >= '0' && c <= '9'; }

bool placa_valida(const char *p) {
    return strlen(p) == TAM_PLACA - 1 && letra(p[0]) && letra(p[1]) && letra(p[2]) &&
           digito(p[3]) && (letra(p[4]) || digito(p[4])) && digito(p[5]) && digito(p[6]);
}

int km_ate_revisao(const Veiculo *v) { return v->km_revisao - v->km; }

const char *nome_situacao(Situacao s) {
    switch (s) {
        case DISPONIVEL: return "disponível";
        case EM_USO: return "em uso";
        case MANUTENCAO: return "manutenção";
    }
    return "?";
}
