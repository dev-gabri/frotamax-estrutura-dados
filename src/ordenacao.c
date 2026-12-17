#include "ordenacao.h"

#include <stdlib.h>

static int comparar(const Veiculo *a, const Veiculo *b, Comparador cmp, Metricas *m) {
    m->comparacoes++;
    return cmp(a, b);
}

/* ---------- InsertionSort ---------- */

void insertion_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m) {
    for (size_t i = 1; i < n; i++) {
        Veiculo atual = v[i];
        size_t j = i;
        while (j > 0 && comparar(&v[j - 1], &atual, cmp, m) > 0) {
            v[j] = v[j - 1];
            m->movimentos++;
            j--;
        }
        v[j] = atual;
        m->movimentos += 2;  /* retirada e devolução do elemento atual */
    }
}

/* ---------- MergeSort ---------- */

/* Intercala v[ini..meio) e v[meio..fim), já ordenados. */
static void intercalar(Veiculo *v, Veiculo *aux, size_t ini, size_t meio, size_t fim,
                       Comparador cmp, Metricas *m) {
    size_t i = ini, j = meio, k = ini;
    while (i < meio && j < fim) {
        /* "<=" mantém a ordem original dos empates: o algoritmo é estável */
        if (comparar(&v[i], &v[j], cmp, m) <= 0) aux[k++] = v[i++];
        else aux[k++] = v[j++];
    }
    while (i < meio) aux[k++] = v[i++];
    while (j < fim) aux[k++] = v[j++];
    for (k = ini; k < fim; k++) v[k] = aux[k];
    m->movimentos += 2 * (fim - ini);
}

static void merge_rec(Veiculo *v, Veiculo *aux, size_t ini, size_t fim, Comparador cmp,
                      Metricas *m) {
    if (fim - ini < 2) return;
    size_t meio = ini + (fim - ini) / 2;
    merge_rec(v, aux, ini, meio, cmp, m);
    merge_rec(v, aux, meio, fim, cmp, m);
    intercalar(v, aux, ini, meio, fim, cmp, m);
}

bool merge_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m) {
    if (n < 2) return true;
    Veiculo *aux = malloc(n * sizeof *aux);
    if (!aux) return false;
    merge_rec(v, aux, 0, n, cmp, m);
    free(aux);
    return true;
}

/* ---------- QuickSort ---------- */

static void trocar(Veiculo *a, Veiculo *b, Metricas *m) {
    Veiculo t = *a;
    *a = *b;
    *b = t;
    m->movimentos += 3;
}

/* Ordena início, meio e fim entre si e devolve uma cópia da mediana (pivô). */
static Veiculo mediana_de_tres(Veiculo *v, size_t ini, size_t fim, Comparador cmp, Metricas *m) {
    size_t meio = ini + (fim - ini) / 2;
    if (comparar(&v[meio], &v[ini], cmp, m) < 0) trocar(&v[meio], &v[ini], m);
    if (comparar(&v[fim], &v[ini], cmp, m) < 0) trocar(&v[fim], &v[ini], m);
    if (comparar(&v[fim], &v[meio], cmp, m) < 0) trocar(&v[fim], &v[meio], m);
    m->movimentos++;
    return v[meio];
}

/* Partição de Hoare: ao final, v[ini..j] <= pivô <= v[j+1..fim]. */
static size_t particionar(Veiculo *v, size_t ini, size_t fim, Comparador cmp, Metricas *m) {
    Veiculo pivo = mediana_de_tres(v, ini, fim, cmp, m);
    size_t i = ini, j = fim;
    for (;;) {
        while (comparar(&v[i], &pivo, cmp, m) < 0) i++;
        while (comparar(&v[j], &pivo, cmp, m) > 0) j--;
        if (i >= j) return j;
        trocar(&v[i], &v[j], m);
        i++;
        j--;
    }
}

static void quick_rec(Veiculo *v, size_t ini, size_t fim, Comparador cmp, Metricas *m) {
    while (ini < fim) {
        size_t p = particionar(v, ini, fim, cmp, m);
        /* recursão só na parte menor: a pilha fica em O(log n) */
        if (p - ini < fim - (p + 1)) {
            quick_rec(v, ini, p, cmp, m);
            ini = p + 1;
        } else {
            quick_rec(v, p + 1, fim, cmp, m);
            fim = p;
        }
    }
}

void quick_sort(Veiculo *v, size_t n, Comparador cmp, Metricas *m) {
    if (n > 1) quick_rec(v, 0, n - 1, cmp, m);
}
