/* Testes automatizados, sem biblioteca externa. Retorna 1 se algo falhar. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "busca.h"
#include "frota.h"
#include "ordenacao.h"

static int total, falhas;

static void verificar(bool ok, const char *descricao) {
    total++;
    falhas += !ok;
    printf("  [%s] %s\n", ok ? "ok" : "FALHOU", descricao);
}

static Veiculo novo(int chave, int km) {
    Veiculo v = {.km = km, .km_revisao = km + 1000, .situacao = DISPONIVEL};
    snprintf(v.placa, sizeof v.placa, "TST%d%c%02d", chave / 2600 % 10, 'A' + chave / 100 % 26,
             chave % 100);
    strcpy(v.categoria, "leve");
    return v;
}

static int qsort_km(const void *a, const void *b) { return comparar_km(a, b); }

/* ---------- ordenação ---------- */

enum { INSERTION, MERGE, QUICK };

static bool ordenar(int a, Veiculo *v, size_t n) {
    Metricas m = {0};
    if (a == INSERTION) insertion_sort(v, n, comparar_km, &m);
    else if (a == QUICK) quick_sort(v, n, comparar_km, &m);
    else return merge_sort(v, n, comparar_km, &m);
    return true;
}

/* Confere as chaves com o qsort da biblioteca e se nenhum registro sumiu ou se repetiu. */
static bool confere(int a, const Veiculo *entrada, size_t n) {
    Veiculo *x = malloc((n + 1) * sizeof *x), *y = malloc((n + 1) * sizeof *y);
    bool *visto = calloc(n + 1, sizeof *visto);
    if (!x || !y || !visto) exit(2);
    memcpy(x, entrada, n * sizeof *x);
    memcpy(y, entrada, n * sizeof *y);
    for (size_t i = 0; i < n; i++) x[i].unidade = (int)i;
    bool ok = ordenar(a, x, n);
    qsort(y, n, sizeof *y, qsort_km);
    for (size_t i = 0; i < n; i++) {
        ok = ok && x[i].km == y[i].km && !visto[x[i].unidade] &&
             strcmp(x[i].placa, entrada[x[i].unidade].placa) == 0;
        visto[x[i].unidade] = true;
    }
    free(x);
    free(y);
    free(visto);
    return ok;
}

static void testar_ordenacao(void) {
    const char *nomes[] = {"InsertionSort", "MergeSort", "QuickSort"};
    static Veiculo v[500];
    puts("Ordenação");
    for (int a = INSERTION; a <= QUICK; a++) {
        char d[96];
        bool ok = confere(a, v, 0);
        v[0] = novo(0, 5);
        ok = ok && confere(a, v, 1);
        snprintf(d, sizeof d, "%s: vetor vazio e com um elemento", nomes[a]);
        verificar(ok, d);

        for (int i = 0; i < 500; i++) v[i] = novo(i, i);
        ok = confere(a, v, 500);
        for (int i = 0; i < 500; i++) v[i] = novo(i, 500 - i);
        ok = ok && confere(a, v, 500);
        snprintf(d, sizeof d, "%s: já ordenado e em ordem inversa", nomes[a]);
        verificar(ok, d);

        for (int i = 0; i < 500; i++) v[i] = novo(i, 7);
        ok = confere(a, v, 500);
        for (int i = 0; i < 500; i++) v[i] = novo(i, rand() % 5);
        ok = ok && confere(a, v, 500);
        snprintf(d, sizeof d, "%s: todas as chaves iguais e muitos repetidos", nomes[a]);
        verificar(ok, d);

        ok = true;
        for (int r = 0; r < 300; r++) {
            size_t n = (size_t)(rand() % 200);
            for (size_t i = 0; i < n; i++) v[i] = novo((int)i, rand() % 1000);
            ok = ok && confere(a, v, n);
        }
        snprintf(d, sizeof d, "%s: 300 vetores aleatórios iguais ao qsort", nomes[a]);
        verificar(ok, d);
    }
    for (int a = INSERTION; a <= MERGE; a++) {
        char d[96];
        bool ok = true;
        for (int i = 0; i < 200; i++) v[i] = novo(i, rand() % 10);
        ordenar(a, v, 200);
        for (int i = 1; i < 200; i++)
            ok = ok && (v[i - 1].km != v[i].km || strcmp(v[i - 1].placa, v[i].placa) < 0);
        snprintf(d, sizeof d, "%s: estável (empates mantêm a ordem)", nomes[a]);
        verificar(ok, d);
    }
}

/* ---------- busca ---------- */

static void testar_busca(void) {
    static Veiculo v[300];
    Metricas m = {0};
    bool seq = true, bin = true, aus = true, km = true;
    puts("Busca");
    for (int i = 0; i < 300; i++) v[i] = novo(2 * i, 10 * i);  /* só chaves pares */
    for (size_t i = 0; i < 300; i++) {
        seq = seq && busca_sequencial(v, 300, v[i].placa, &m) == i;
        bin = bin && busca_binaria(v, 300, v[i].placa, &m) == i;
        Veiculo impar = novo(2 * (int)i + 1, 0);
        aus = aus && busca_sequencial(v, 300, impar.placa, &m) == NAO_ENCONTRADO &&
              busca_binaria(v, 300, impar.placa, &m) == NAO_ENCONTRADO;
    }
    verificar(seq, "sequencial encontra as 300 posições");
    verificar(bin, "binária encontra as 300 posições");
    verificar(aus, "300 placas ausentes não são encontradas pelas duas");
    verificar(busca_sequencial(v, 0, "TST0A00", &m) == NAO_ENCONTRADO &&
                  busca_binaria(v, 0, "TST0A00", &m) == NAO_ENCONTRADO,
              "vetor vazio");
    for (int x = -5; x < 3005; x++) {
        size_t i = 0;
        while (i < 300 && v[i].km < x) i++;
        km = km && primeiro_com_km(v, 300, x, &m) == i;
    }
    verificar(km, "limite inferior por km igual à varredura linear");
    m.comparacoes = 0;
    busca_binaria(v, 300, "ZZZ9Z99", &m);
    verificar(m.comparacoes <= 9, "binária em 300 itens usa no máximo 9 comparações");
}

/* ---------- ABB ---------- */

static bool no_valido(const No *n, const char *min, const char *max) {
    return !n || ((!min || strcmp(n->veiculo.placa, min) > 0) &&
                  (!max || strcmp(n->veiculo.placa, max) < 0) &&
                  no_valido(n->esq, min, n->veiculo.placa) &&
                  no_valido(n->dir, n->veiculo.placa, max));
}

static bool remover_e_validar(Abb *a, int chave) {
    Metricas m = {0};
    Veiculo v = novo(chave, 0);
    size_t antes = a->tamanho;
    return abb_remover(a, v.placa, &m) && !abb_buscar(a, v.placa, &m) &&
           a->tamanho == antes - 1 && no_valido(a->raiz, NULL, NULL);
}

static void testar_abb(void) {
    Abb a;
    Metricas m = {0};
    int chaves[] = {50, 30, 70, 20, 40, 60, 80, 65};
    Veiculo v;
    puts("Árvore binária de busca");
    abb_iniciar(&a);
    verificar(!abb_buscar(&a, "TST0A00", &m) && !abb_remover(&a, "TST0A00", &m) &&
                  abb_altura(&a) == 0,
              "busca e remoção em árvore vazia");
    for (size_t i = 0; i < 8; i++) {
        v = novo(chaves[i], chaves[i]);
        abb_inserir(&a, &v, &m);
    }
    verificar(a.tamanho == 8 && abb_altura(&a) == 4 && no_valido(a.raiz, NULL, NULL),
              "inserção mantém a propriedade da ABB");
    v = novo(40, 999);
    verificar(abb_inserir(&a, &v, &m) == ABB_DUPLICADO && a.tamanho == 8 &&
                  abb_buscar(&a, v.placa, &m)->km == 40,
              "placa repetida é recusada sem alterar o registro");
    verificar(remover_e_validar(&a, 20), "remoção de folha");
    verificar(remover_e_validar(&a, 60), "remoção de nó com um filho");
    verificar(remover_e_validar(&a, 50) && strcmp(a.raiz->veiculo.placa, "TST0A65") == 0,
              "remoção da raiz com dois filhos promove o sucessor");
    while (a.raiz) {
        char p[TAM_PLACA];
        strcpy(p, a.raiz->veiculo.placa);
        abb_remover(&a, p, &m);
    }
    verificar(a.tamanho == 0, "remoções sucessivas da raiz esvaziam a árvore");

    /* 20 mil operações sorteadas, comparadas com um vetor de presença */
    static bool presente[1000];
    bool ok = true;
    size_t n = 0;
    for (int i = 0; i < 20000; i++) {
        int c = rand() % 1000;
        v = novo(c, c);
        switch (rand() % 3) {
            case 0:
                ok = ok && (abb_inserir(&a, &v, &m) == ABB_OK) == !presente[c];
                n += !presente[c];
                presente[c] = true;
                break;
            case 1:
                ok = ok && abb_remover(&a, v.placa, &m) == presente[c];
                n -= presente[c];
                presente[c] = false;
                break;
            default: ok = ok && (abb_buscar(&a, v.placa, &m) != NULL) == presente[c];
        }
        ok = ok && a.tamanho == n;
    }
    verificar(ok && no_valido(a.raiz, NULL, NULL), "20 mil operações aleatórias iguais ao modelo");
    Lista l;
    lista_iniciar(&l);
    ok = abb_em_ordem(&a, &l) && l.tamanho == n;
    for (size_t i = 1; i < l.tamanho; i++) ok = ok && comparar_placa(&l.itens[i - 1], &l.itens[i]) < 0;
    verificar(ok, "percurso em ordem devolve as placas ordenadas");
    lista_liberar(&l);
    abb_liberar(&a);
    for (int i = 0; i < 100; i++) {
        v = novo(i, i);
        abb_inserir(&a, &v, &m);
    }
    verificar(abb_altura(&a) == 100, "inserção ordenada degenera a árvore (altura = n)");
    abb_liberar(&a);
}

/* ---------- grafo ---------- */

static void testar_grafo(void) {
    Grafo g;
    int dist[8], ant[8], trechos[8];
    puts("Grafo");
    grafo_iniciar(&g);
    const char *nomes[] = {"A", "B", "C", "D", "Isolado"};
    for (int i = 0; i < 5; i++) grafo_vertice(&g, nomes[i]);
    grafo_ligar(&g, 0, 1, 10);
    grafo_ligar(&g, 1, 2, 10);
    grafo_ligar(&g, 0, 2, 50);
    grafo_ligar(&g, 2, 3, 5);
    verificar(grafo_dijkstra(&g, 0, dist, ant) && dist[2] == 20 && dist[3] == 25 && ant[2] == 1,
              "Dijkstra prefere dois trechos curtos a um longo");
    verificar(grafo_largura(&g, 0, trechos) && trechos[2] == 1 && trechos[3] == 2,
              "largura conta o menor número de trechos");
    verificar(dist[4] == INALCANCAVEL && trechos[4] == INALCANCAVEL, "vértice isolado é inalcançável");
    verificar(!grafo_ligar(&g, 0, 0, 5) && !grafo_ligar(&g, 0, 1, -5) && !grafo_ligar(&g, 0, 9, 5) &&
                  grafo_vertice(&g, "A") == -1 && !grafo_dijkstra(&g, 9, dist, ant),
              "laço, peso negativo, índice inexistente e nome repetido são recusados");
    grafo_liberar(&g);

    /* grafos sorteados conferidos com Floyd-Warshall */
    bool ok = true;
    for (int r = 0; r < 200; r++) {
        int d[8][8];
        grafo_iniciar(&g);
        for (int i = 0; i < 8; i++) {
            char nome[4];
            snprintf(nome, sizeof nome, "%d", i);
            grafo_vertice(&g, nome);
            for (int j = 0; j < 8; j++) d[i][j] = i == j ? 0 : 1000000;
        }
        for (int k = 0; k < 10; k++) {
            int a = rand() % 8, b = rand() % 8, p = 1 + rand() % 100;
            if (grafo_ligar(&g, a, b, p) && p < d[a][b]) d[a][b] = d[b][a] = p;
        }
        for (int k = 0; k < 8; k++)
            for (int i = 0; i < 8; i++)
                for (int j = 0; j < 8; j++)
                    if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        for (int i = 0; i < 8; i++) {
            ok = ok && grafo_dijkstra(&g, i, dist, ant);
            for (int j = 0; j < 8; j++)
                ok = ok && dist[j] == (d[i][j] >= 1000000 ? INALCANCAVEL : d[i][j]);
        }
        grafo_liberar(&g);
    }
    verificar(ok, "200 grafos aleatórios iguais ao Floyd-Warshall");
}

/* ---------- aplicação ---------- */

static void testar_frota(void) {
    Frota f;
    Candidato c;
    puts("Aplicação");
    frota_iniciar(&f);
    verificar(frota_carregar_rotas(&f, "dados/rotas.csv") == 16 && f.unidades.total == 12 &&
                  frota_carregar_veiculos(&f, "dados/veiculos.csv") == 40,
              "carga dos arquivos CSV: 40 veículos, 12 unidades, 16 ligações");
    int caldas = grafo_indice(&f.unidades, "Caldas Novas");
    /* Em Caldas Novas há duas picapes: uma com revisão vencida e outra em uso */
    verificar(frota_escolher(&f, caldas, "picape", &c) > 0 &&
                  strcmp(c.veiculo.placa, "FMX8G85") == 0 && c.distancia == 173,
              "escolha ignora revisão vencida e veículo em uso");
    int anapolis = grafo_indice(&f.unidades, "Anápolis");
    verificar(frota_escolher(&f, anapolis, "leve", &c) > 0 && c.distancia == 0,
              "veículo na própria unidade tem distância zero");
    verificar(frota_escolher(&f, anapolis, "barco", &c) == 0, "categoria sem veículos");

    Metricas m = {0};
    Veiculo v = novo(1, 50);
    strcpy(v.categoria, "teste");
    v.unidade = anapolis;
    abb_inserir(&f.veiculos, &v, &m);
    v = novo(2, 10);
    strcpy(v.categoria, "teste");
    v.unidade = anapolis;
    abb_inserir(&f.veiculos, &v, &m);
    verificar(frota_escolher(&f, caldas, "teste", &c) == 2 && c.veiculo.km == 10,
              "empate de distância é decidido pelo menor km");
    verificar(placa_valida("ABC1234") && placa_valida("ABC1D23") && !placa_valida("AB12345") &&
                  !placa_valida("abc1234") && !placa_valida("ABC12"),
              "validação do formato da placa");
    frota_liberar(&f);
}

int main(void) {
    srand(2026);
    testar_ordenacao();
    testar_busca();
    testar_abb();
    testar_grafo();
    testar_frota();
    printf("\n%d verificações, %d falhas\n", total, falhas);
    return falhas > 0;
}
