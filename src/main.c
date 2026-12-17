#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "busca.h"
#include "frota.h"
#include "ordenacao.h"

/* ---------- entrada e saída ---------- */

/* Lê uma linha sem o '\n'. Se a entrada vier de arquivo, repete o texto lido na tela,
 * para que a saída gravada fique igual à de uma sessão digitada. */
static bool ler(const char *rotulo, char *s, int tam) {
    printf("%s", rotulo);
    fflush(stdout);
    if (!fgets(s, tam, stdin)) return false;
    if (!strchr(s, '\n')) {  /* descarta o excesso da linha */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    s[strcspn(s, "\r\n")] = '\0';
    if (!isatty(STDIN_FILENO)) printf("%s\n", s);
    return true;
}

static bool ler_inteiro(const char *rotulo, int *valor) {
    char s[32], *fim;
    if (!ler(rotulo, s, sizeof s)) return false;
    long n = strtol(s, &fim, 10);
    if (fim == s || *fim || n < 0 || n > 10000000) {
        puts("Número inválido.");
        return false;
    }
    *valor = (int)n;
    return true;
}

static bool ler_unidade(const Frota *f, const char *rotulo, int *u) {
    char s[TAM_NOME];
    if (!ler(rotulo, s, sizeof s)) return false;
    *u = grafo_indice(&f->unidades, s);
    if (*u < 0) puts("Unidade não encontrada.");
    return *u >= 0;
}

/* Lê em um espaço maior que a placa, para recusar textos longos em vez de cortá-los. */
static bool ler_placa(char placa[TAM_PLACA]) {
    char s[32];
    if (!ler("Placa: ", s, sizeof s)) return false;
    if (!placa_valida(s)) {
        puts("Placa inválida. Use ABC1234 ou ABC1D23.");
        return false;
    }
    memcpy(placa, s, TAM_PLACA);
    return true;
}

static bool ler_categoria(char categoria[TAM_CATEGORIA]) {
    static const char *validas[] = {"leve", "picape", "van", "caminhao"};
    char s[32];
    if (!ler("Categoria (leve, picape, van, caminhao): ", s, sizeof s)) return false;
    for (size_t i = 0; i < sizeof validas / sizeof *validas; i++) {
        if (strcmp(s, validas[i]) == 0) {
            strcpy(categoria, s);
            return true;
        }
    }
    puts("Categoria inválida.");
    return false;
}

/* Alinha considerando UTF-8: o printf conta bytes, não caracteres. */
static void coluna(const char *s, int largura) {
    int n = 0;
    for (const char *p = s; *p; p++) n += ((unsigned char)*p & 0xC0) != 0x80;
    printf("%s%*s", s, largura > n ? largura - n : 1, "");
}

static void cabecalho(void) {
    coluna("PLACA", 9);
    coluna("MODELO", 17);
    coluna("CATEGORIA", 11);
    coluna("UNIDADE", 22);
    printf("%8s %9s  SITUAÇÃO\n", "KM", "REVISÃO*");
}

static void mostrar(const Frota *f, const Veiculo *v) {
    coluna(v->placa, 9);
    coluna(v->modelo, 17);
    coluna(v->categoria, 11);
    coluna(f->unidades.vertices[v->unidade].nome, 22);
    printf("%8d %7d  %s\n", v->km, km_ate_revisao(v), nome_situacao(v->situacao));
}

static void mostrar_varios(const Frota *f, const Veiculo *v, size_t n, size_t limite) {
    cabecalho();
    for (size_t i = 0; i < n && i < limite; i++) mostrar(f, &v[i]);
    if (n > limite) printf("... e mais %zu\n", n - limite);
    puts("* km que faltam para a próxima revisão (negativo = vencida)");
}

/* ---------- opções do menu ---------- */

static void listar(const Frota *f) {
    Lista l;
    lista_iniciar(&l);
    if (abb_em_ordem(&f->veiculos, &l)) mostrar_varios(f, l.itens, l.tamanho, 15);
    printf("ABB: %zu nós, altura %zu\n", f->veiculos.tamanho, abb_altura(&f->veiculos));
    lista_liberar(&l);
}

/* Procura a mesma placa pelos três métodos e mostra o custo de cada um. */
static void buscar(const Frota *f) {
    char placa[TAM_PLACA];
    Lista l;
    Metricas seq = {0}, bin = {0}, arv = {0};
    if (!ler_placa(placa)) return;
    lista_iniciar(&l);
    if (!abb_em_ordem(&f->veiculos, &l)) {
        puts("Memória insuficiente.");
        lista_liberar(&l);
        return;
    }
    const Veiculo *v = abb_buscar(&f->veiculos, placa, &arv);
    busca_sequencial(l.itens, l.tamanho, placa, &seq);
    busca_binaria(l.itens, l.tamanho, placa, &bin);
    if (v) mostrar_varios(f, v, 1, 1);
    else puts("Veículo não encontrado.");
    printf("Comparações: sequencial %llu | binária %llu | ABB %llu\n", seq.comparacoes,
           bin.comparacoes, arv.comparacoes);
    lista_liberar(&l);
}

static void cadastrar(Frota *f) {
    Veiculo v = {.situacao = DISPONIVEL};
    Metricas m = {0};
    if (!ler_placa(v.placa)) return;
    if (!ler("Modelo: ", v.modelo, sizeof v.modelo) ||
        !ler_categoria(v.categoria) ||
        !ler_unidade(f, "Unidade: ", &v.unidade) || !ler_inteiro("Km atual: ", &v.km) ||
        !ler_inteiro("Km da próxima revisão: ", &v.km_revisao))
        return;
    switch (abb_inserir(&f->veiculos, &v, &m)) {
        case ABB_OK: printf("Veículo inserido na ABB após %llu comparações.\n", m.comparacoes); break;
        case ABB_DUPLICADO: puts("Já existe um veículo com essa placa."); break;
        case ABB_SEM_MEMORIA: puts("Memória insuficiente."); break;
    }
}

static void remover(Frota *f) {
    char placa[TAM_PLACA];
    Metricas m = {0};
    if (!ler_placa(placa)) return;
    const Veiculo *v = abb_buscar(&f->veiculos, placa, &m);
    if (!v) puts("Veículo não encontrado.");
    else if (v->situacao == EM_USO) puts("Veículo em uso não pode ser removido.");
    else if (abb_remover(&f->veiculos, placa, &m))
        printf("Veículo removido. A ABB ficou com %zu nós.\n", f->veiculos.tamanho);
}

static void ordenar(const Frota *f) {
    int campo, algoritmo;
    if (!ler_inteiro("Ordenar por (1 placa, 2 km, 3 revisão): ", &campo) ||
        !ler_inteiro("Algoritmo (1 Insertion, 2 Merge, 3 Quick): ", &algoritmo))
        return;
    if (campo < 1 || campo > 3 || algoritmo < 1 || algoritmo > 3) {
        puts("Opção inválida.");
        return;
    }
    Comparador cmp = campo == 1 ? comparar_placa : campo == 2 ? comparar_km : comparar_revisao;
    Lista l;
    Metricas m = {0};
    bool ok;
    lista_iniciar(&l);
    ok = abb_em_ordem(&f->veiculos, &l);
    if (ok && algoritmo == 1) insertion_sort(l.itens, l.tamanho, cmp, &m);
    if (ok && algoritmo == 2) ok = merge_sort(l.itens, l.tamanho, cmp, &m);
    if (ok && algoritmo == 3) quick_sort(l.itens, l.tamanho, cmp, &m);
    if (ok) {
        mostrar_varios(f, l.itens, l.tamanho, 10);
        printf("Comparações: %llu | Movimentos: %llu\n", m.comparacoes, m.movimentos);
    } else {
        puts("Memória insuficiente.");
    }
    lista_liberar(&l);
}

static void acima_de_km(const Frota *f) {
    int minimo;
    Lista l;
    Metricas ord = {0}, bus = {0};
    if (!ler_inteiro("Km mínimo: ", &minimo)) return;
    lista_iniciar(&l);
    if (abb_em_ordem(&f->veiculos, &l) && merge_sort(l.itens, l.tamanho, comparar_km, &ord)) {
        size_t i = primeiro_com_km(l.itens, l.tamanho, minimo, &bus);
        mostrar_varios(f, l.itens + i, l.tamanho - i, 15);
        printf("%zu veículos; a busca binária usou %llu comparações\n", l.tamanho - i,
               bus.comparacoes);
    }
    lista_liberar(&l);
}

/* O anterior[] vai do destino para a origem; a recursão inverte a impressão. */
static void caminho(const Grafo *g, const int *anterior, int v) {
    if (anterior[v] >= 0) {
        caminho(g, anterior, anterior[v]);
        printf(" -> ");
    }
    printf("%s", g->vertices[v].nome);
}

static void mostrar_rota(const Frota *f, int origem, int destino) {
    size_t n = (size_t)f->unidades.total;
    int *dist = malloc(n * sizeof *dist), *ant = malloc(n * sizeof *ant),
        *trechos = malloc(n * sizeof *trechos);
    if (dist && ant && trechos && grafo_dijkstra(&f->unidades, origem, dist, ant) &&
        grafo_largura(&f->unidades, origem, trechos)) {
        if (dist[destino] == INALCANCAVEL) {
            puts("Não há caminho entre as unidades.");
        } else {
            printf("Rota: ");
            caminho(&f->unidades, ant, destino);
            printf("\nDistância (Dijkstra): %d km | Menor número de trechos (largura): %d\n",
                   dist[destino], trechos[destino]);
        }
    }
    free(dist);
    free(ant);
    free(trechos);
}

static void rota(const Frota *f) {
    int a, b;
    if (ler_unidade(f, "Origem: ", &a) && ler_unidade(f, "Destino: ", &b)) mostrar_rota(f, a, b);
}

static void atender(Frota *f) {
    int u;
    char categoria[TAM_CATEGORIA];
    Candidato c;
    Metricas m = {0};
    if (!ler_unidade(f, "Unidade solicitante: ", &u) || !ler_categoria(categoria)) return;
    int n = frota_escolher(f, u, categoria, &c);
    if (n < 0) {
        puts("Memória insuficiente.");
    } else if (n == 0) {
        puts("Nenhum veículo disponível atende à solicitação.");
    } else {
        printf("%d candidato(s). Escolhido:\n", n);
        mostrar_varios(f, &c.veiculo, 1, 1);
        mostrar_rota(f, c.veiculo.unidade, u);
        abb_buscar(&f->veiculos, c.veiculo.placa, &m)->situacao = EM_USO;
        printf("Veículo %s marcado como em uso.\n", c.veiculo.placa);
    }
}

static void unidades(const Frota *f) {
    for (int i = 0; i < f->unidades.total; i++) {
        coluna(f->unidades.vertices[i].nome, 22);
        for (const Aresta *a = f->unidades.vertices[i].vizinhos; a; a = a->prox)
            printf("-> %s (%d) ", f->unidades.vertices[a->destino].nome, a->km);
        puts("");
    }
}

static const char MENU[] =
    "\n=== FROTA MAX - ESTRUTURA DE DADOS ===\n"
    " 1 Listar por placa          6 Veículos acima de um km\n"
    " 2 Buscar placa              7 Unidades e ligações\n"
    " 3 Cadastrar veículo         8 Rota entre unidades\n"
    " 4 Remover veículo           9 Atender solicitação\n"
    " 5 Relatório ordenado        0 Sair\n";

int main(int argc, char **argv) {
    const char *rotas = argc > 2 ? argv[1] : "dados/rotas.csv";
    const char *veiculos = argc > 2 ? argv[2] : "dados/veiculos.csv";
    Frota f;
    char s[8];
    frota_iniciar(&f);
    int r = frota_carregar_rotas(&f, rotas);
    int v = r < 0 ? -1 : frota_carregar_veiculos(&f, veiculos);
    if (v < 0) {
        frota_liberar(&f);
        return EXIT_FAILURE;
    }
    printf("%d veículos, %d unidades e %d ligações carregados.\n", v, f.unidades.total, r);

    printf("%s", MENU);
    while (ler("\nOpção: ", s, sizeof s)) {
        if (strcmp(s, "0") == 0) break;
        switch (s[0] && !s[1] ? s[0] : '?') {
            case '1': listar(&f); break;
            case '2': buscar(&f); break;
            case '3': cadastrar(&f); break;
            case '4': remover(&f); break;
            case '5': ordenar(&f); break;
            case '6': acima_de_km(&f); break;
            case '7': unidades(&f); break;
            case '8': rota(&f); break;
            case '9': atender(&f); break;
            default: puts("Opção inválida.");
        }
        if (isatty(STDIN_FILENO)) printf("%s", MENU);
    }
    frota_liberar(&f);
    puts("Memória liberada. Até logo.");
    return EXIT_SUCCESS;
}
