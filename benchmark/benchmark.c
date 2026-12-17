/* Escreve em CSV os tempos e as contagens citados no relatório. Ordenações e buscas usam
 * a mediana das repetições; a construção da ABB é medida uma vez. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "abb.h"
#include "busca.h"
#include "ordenacao.h"

#define REPETICOES 7
#define REPETICOES_RAPIDAS 101  /* binária e ABB: um lote dura cerca de 0,1 ms */
#define CONSULTAS 1000

static double agora_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1e9 + (double)t.tv_nsec;
}

static int crescente(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static double mediana(double *t, size_t n) {
    qsort(t, n, sizeof *t, crescente);
    return t[n / 2];
}

static void *alocar(size_t bytes) {
    void *p = malloc(bytes);
    if (!p) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

/* xorshift64: a sequência de rand() muda de uma biblioteca C para outra. */
static unsigned long long semente = 2026;
static size_t sorteio(size_t n) {
    semente ^= semente << 13;
    semente ^= semente >> 7;
    semente ^= semente << 17;
    return (size_t)(semente % n);
}

/* Escreve i em base mista (letras e dígitos); a ordem das placas segue a de i. */
static void gerar_placa(size_t i, char *p) {
    static const int base[7] = {26, 26, 26, 10, 26, 10, 10};
    p[7] = '\0';
    for (int k = 6; k >= 0; k--) {
        p[k] = (char)((base[k] == 26 ? 'A' : '0') + (int)(i % (size_t)base[k]));
        i /= (size_t)base[k];
    }
}

static Veiculo *gerar_ordenado(size_t n) {
    Veiculo *v = alocar(n * sizeof *v);
    memset(v, 0, n * sizeof *v);
    for (size_t i = 0; i < n; i++) {
        gerar_placa(2 * i, v[i].placa);  /* as ímpares servem às buscas sem sucesso */
        v[i].km = (int)i;
    }
    return v;
}

static void embaralhar(Veiculo *v, size_t n) {
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = sorteio(i + 1);
        Veiculo t = v[i];
        v[i] = v[j];
        v[j] = t;
    }
}

static void medir_ordenacao(const char *alg, const char *cenario, const Veiculo *base, size_t n) {
    double t[REPETICOES];
    Veiculo *v = alocar(n * sizeof *v);
    Metricas m = {0};
    for (int r = 0; r < REPETICOES; r++) {
        memcpy(v, base, n * sizeof *v);
        m = (Metricas){0};
        double ini = agora_ns();
        if (alg[0] == 'I') insertion_sort(v, n, comparar_placa, &m);
        else if (alg[0] == 'Q') quick_sort(v, n, comparar_placa, &m);
        else if (!merge_sort(v, n, comparar_placa, &m)) exit(EXIT_FAILURE);
        t[r] = agora_ns() - ini;
        for (size_t i = 1; i < n; i++)
            if (comparar_placa(&v[i - 1], &v[i]) > 0) exit(EXIT_FAILURE);
    }
    printf("ordenacao,%s,%s,%zu,%.4f,%llu,%llu\n", alg, cenario, n, mediana(t, REPETICOES) / 1e6,
           m.comparacoes, m.movimentos);
    fflush(stdout);
    free(v);
}

static void ordenacao(void) {
    static const size_t tam[] = {1000, 2000, 5000, 10000, 20000, 50000, 100000, 500000};
    for (size_t k = 0; k < sizeof tam / sizeof *tam; k++) {
        size_t n = tam[k];
        Veiculo *v = gerar_ordenado(n);
        for (int c = 0; c < 3; c++) {
            const char *cenario = c == 0 ? "ordenado" : c == 1 ? "inverso" : "aleatorio";
            if (c == 1) {
                for (size_t i = 0; i < n / 2; i++) {
                    Veiculo x = v[i];
                    v[i] = v[n - 1 - i];
                    v[n - 1 - i] = x;
                }
            }
            if (c == 2) embaralhar(v, n);
            /* com 500 mil registros aleatórios, o InsertionSort levaria minutos por execução */
            if (n <= 50000 || c == 0) medir_ordenacao("InsertionSort", cenario, v, n);
            medir_ordenacao("MergeSort", cenario, v, n);
            medir_ordenacao("QuickSort", cenario, v, n);
        }
        free(v);
    }
}

static volatile size_t encontrados;  /* sem este uso, o otimizador poderia eliminar as buscas */

static void medir_busca(const char *alg, const char *cenario, const Veiculo *v, const Abb *a,
                        size_t n, char (*chaves)[TAM_PLACA]) {
    double t[REPETICOES_RAPIDAS];
    int repeticoes = alg[0] == 'S' ? REPETICOES : REPETICOES_RAPIDAS;
    Metricas m = {0};
    for (int r = 0; r < repeticoes; r++) {
        size_t achou = 0;
        m = (Metricas){0};
        double ini = agora_ns();
        for (int q = 0; q < CONSULTAS; q++) {
            if (alg[0] == 'S') achou += busca_sequencial(v, n, chaves[q], &m) != NAO_ENCONTRADO;
            else if (alg[0] == 'B') achou += busca_binaria(v, n, chaves[q], &m) != NAO_ENCONTRADO;
            else achou += abb_buscar(a, chaves[q], &m) != NULL;
        }
        t[r] = agora_ns() - ini;
        encontrados = achou;
        if (achou != (cenario[0] == 'p' ? CONSULTAS : 0)) exit(EXIT_FAILURE);
    }
    printf("busca,%s,%s,%zu,%.6f,%.1f,0\n", alg, cenario, n,
           mediana(t, (size_t)repeticoes) / 1e6 / CONSULTAS, (double)m.comparacoes / CONSULTAS);
    fflush(stdout);
}

static void busca(void) {
    static const size_t tam[] = {1000, 10000, 100000, 1000000};
    char(*chaves)[TAM_PLACA] = alocar(CONSULTAS * sizeof *chaves);
    for (size_t k = 0; k < sizeof tam / sizeof *tam; k++) {
        size_t n = tam[k];
        Veiculo *v = gerar_ordenado(n), *emb = alocar(n * sizeof *emb);
        Abb a;
        Metricas m = {0};
        memcpy(emb, v, n * sizeof *v);
        embaralhar(emb, n);
        abb_iniciar(&a);
        double ini = agora_ns();
        for (size_t i = 0; i < n; i++)
            if (abb_inserir(&a, &emb[i], &m) != ABB_OK) exit(EXIT_FAILURE);
        double t = (agora_ns() - ini) / 1e6;
        printf("abb,insercao,aleatorio,%zu,%.4f,%llu,%zu\n", n, t, m.comparacoes, abb_altura(&a));
        for (int c = 0; c < 2; c++) {
            const char *cenario = c ? "ausente" : "presente";
            for (int q = 0; q < CONSULTAS; q++) gerar_placa(2 * sorteio(n) + (size_t)c, chaves[q]);
            medir_busca("Sequencial", cenario, v, NULL, n, chaves);
            medir_busca("Binaria", cenario, v, NULL, n, chaves);
            medir_busca("ABB", cenario, NULL, &a, n, chaves);
        }
        abb_liberar(&a);
        free(v);
        free(emb);
    }
    free(chaves);
}

/* Constrói a árvore com as mesmas placas em ordem crescente e embaralhadas. */
static void abb_degenerada(void) {
    static const size_t tam[] = {1000, 5000, 10000, 20000};
    for (size_t k = 0; k < sizeof tam / sizeof *tam; k++) {
        size_t n = tam[k];
        Veiculo *v = gerar_ordenado(n);
        for (int c = 0; c < 2; c++) {
            Abb a;
            Metricas m = {0};
            if (c) embaralhar(v, n);
            abb_iniciar(&a);
            double ini = agora_ns();
            for (size_t i = 0; i < n; i++)
                if (abb_inserir(&a, &v[i], &m) != ABB_OK) exit(EXIT_FAILURE);
            double t = (agora_ns() - ini) / 1e6;
            printf("abb_forma,insercao,%s,%zu,%.4f,%llu,%zu\n", c ? "aleatorio" : "ordenado", n, t,
                   m.comparacoes, abb_altura(&a));
            abb_liberar(&a);
        }
        free(v);
    }
}

int main(void) {
    /* extra: movimentos na ordenação, altura na ABB e 0 na busca */
    puts("grupo,algoritmo,cenario,n,ms,comparacoes,extra");
    ordenacao();
    busca();
    abb_degenerada();
    return EXIT_SUCCESS;
}
