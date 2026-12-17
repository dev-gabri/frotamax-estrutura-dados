#include "frota.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void frota_iniciar(Frota *f) {
    abb_iniciar(&f->veiculos);
    grafo_iniciar(&f->unidades);
}

void frota_liberar(Frota *f) {
    abb_liberar(&f->veiculos);
    grafo_liberar(&f->unidades);
}

static bool linha_de_dados(const char *s) { return s[0] != '#' && s[0] != '\n' && s[0] != '\r'; }

static int falhar(FILE *fp, const char *arquivo, int linha, const char *motivo) {
    fprintf(stderr, "%s:%d: %s\n", arquivo, linha, motivo);
    fclose(fp);
    return -1;
}

static int vertice_ou_novo(Grafo *g, const char *nome) {
    int i = grafo_indice(g, nome);
    return i >= 0 ? i : grafo_vertice(g, nome);
}

int frota_carregar_rotas(Frota *f, const char *arquivo) {
    FILE *fp = fopen(arquivo, "r");
    if (!fp) {
        perror(arquivo);
        return -1;
    }
    char s[256], a[TAM_NOME], b[TAM_NOME];
    int km, total = 0;
    for (int linha = 1; fgets(s, sizeof s, fp); linha++) {
        if (!linha_de_dados(s)) continue;
        if (sscanf(s, "%31[^;];%31[^;];%d", a, b, &km) != 3)
            return falhar(fp, arquivo, linha, "formato inválido");
        int u = vertice_ou_novo(&f->unidades, a), v = vertice_ou_novo(&f->unidades, b);
        if (!grafo_ligar(&f->unidades, u, v, km))
            return falhar(fp, arquivo, linha, "ligação inválida");
        total++;
    }
    fclose(fp);
    return total;
}

int frota_carregar_veiculos(Frota *f, const char *arquivo) {
    FILE *fp = fopen(arquivo, "r");
    if (!fp) {
        perror(arquivo);
        return -1;
    }
    char s[256], unidade[TAM_NOME], situacao;
    int total = 0;
    for (int linha = 1; fgets(s, sizeof s, fp); linha++) {
        if (!linha_de_dados(s)) continue;
        Veiculo v = {0};
        Metricas m = {0};
        if (sscanf(s, "%7[^;];%23[^;];%11[^;];%31[^;];%d;%d;%c", v.placa, v.modelo, v.categoria,
                   unidade, &v.km, &v.km_revisao, &situacao) != 7)
            return falhar(fp, arquivo, linha, "formato inválido");
        v.unidade = grafo_indice(&f->unidades, unidade);
        v.situacao = (Situacao)situacao;
        if (!placa_valida(v.placa) || v.unidade < 0 || v.km < 0 || !strchr("DUM", situacao))
            return falhar(fp, arquivo, linha, "placa, unidade, km ou situação inválida");
        AbbResultado r = abb_inserir(&f->veiculos, &v, &m);
        if (r == ABB_DUPLICADO) return falhar(fp, arquivo, linha, "placa repetida");
        if (r == ABB_SEM_MEMORIA) return falhar(fp, arquivo, linha, "memória insuficiente");
        total++;
    }
    fclose(fp);
    return total;
}

int frota_escolher(const Frota *f, int unidade, const char *categoria, Candidato *melhor) {
    size_t n = (size_t)f->unidades.total;
    int *dist = malloc(n * sizeof *dist), *anterior = malloc(n * sizeof *anterior);
    Lista l;
    int candidatos = -1;
    lista_iniciar(&l);

    if (dist && anterior && grafo_dijkstra(&f->unidades, unidade, dist, anterior) &&
        abb_em_ordem(&f->veiculos, &l)) {
        candidatos = 0;
        for (size_t i = 0; i < l.tamanho; i++) {
            const Veiculo *v = &l.itens[i];
            int d = dist[v->unidade];
            if (v->situacao != DISPONIVEL || strcmp(v->categoria, categoria) != 0 ||
                km_ate_revisao(v) <= 0 || d == INALCANCAVEL)
                continue;
            if (candidatos++ == 0 || d < melhor->distancia ||
                (d == melhor->distancia && v->km < melhor->veiculo.km))
                *melhor = (Candidato){*v, d};
        }
    }
    lista_liberar(&l);
    free(dist);
    free(anterior);
    return candidatos;
}
