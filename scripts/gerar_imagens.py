#!/usr/bin/env python3
"""Gera as figuras do relatório a partir dos arquivos de evidence/ e dados/.

As imagens de terminal são o texto das saídas gravadas, desenhado em imagem:
nenhum resultado é digitado aqui. Requer matplotlib e pillow.
Uso: python3 scripts/gerar_imagens.py
"""
import csv
import math
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
from PIL import Image, ImageDraw, ImageFont

RAIZ = Path(__file__).resolve().parent.parent
SAIDAS = RAIZ / "evidence/saidas"
DESTINO = RAIZ / "evidence/imagens"
DESTINO.mkdir(parents=True, exist_ok=True)

TINTA, CINZA, GRADE = "#191919", "#666666", "#e2e2e2"
COR = {"InsertionSort": "#257de0", "MergeSort": "#f47230", "QuickSort": "#00b894",
       "Sequencial": "#257de0", "Binaria": "#f47230", "ABB": "#00b894",
       "ordenado": "#257de0", "aleatorio": "#f47230"}
plt.rcParams.update({"font.family": ["Arial", "DejaVu Sans"], "font.size": 10, "axes.edgecolor": CINZA,
                     "axes.labelcolor": TINTA, "xtick.color": CINZA, "ytick.color": CINZA,
                     "axes.spines.top": False, "axes.spines.right": False,
                     "axes.grid": True, "grid.color": GRADE, "grid.linewidth": 0.7,
                     "axes.axisbelow": True, "lines.linewidth": 2, "lines.markersize": 6})


def br(x, casas=0):
    return f"{x:,.{casas}f}".replace(",", "#").replace(".", ",").replace("#", ".")


def salvar(fig, nome):
    fig.savefig(DESTINO / nome, dpi=220, bbox_inches="tight", facecolor="white")
    plt.close(fig)
    print("evidence/imagens/" + nome)


# ---------- saídas de terminal ----------

def fonte(tam):
    for caminho in ("/System/Library/Fonts/Menlo.ttc",
                    "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"):
        if Path(caminho).exists():
            return ImageFont.truetype(caminho, tam)
    raise SystemExit("Fonte monoespaçada não encontrada")


def terminal(arquivo, nome, trechos=None, colunas=98):
    """Desenha as linhas do arquivo; trechos = [(inicial, final)] com base 1."""
    todas = (SAIDAS / arquivo).read_text(encoding="utf-8").rstrip("\n").split("\n")
    linhas = []
    for k, (a, b) in enumerate(trechos or [(1, len(todas))]):
        if k or a > 1:
            linhas.append("[...]")
        linhas += todas[a - 1:b]
    if trechos and trechos[-1][1] < len(todas):
        linhas.append("[...]")
    quebradas = []
    for s in linhas:
        quebradas += [s[i:i + colunas] for i in range(0, len(s), colunas)] or [""]
    f = fonte(22)
    larg, alt, margem = f.getlength("M"), 30, 26
    largura = max(80, max(len(s) for s in quebradas))
    img = Image.new("RGB", (int(largura * larg) + 2 * margem, len(quebradas) * alt + 2 * margem), "#16191d")
    d = ImageDraw.Draw(img)
    for i, s in enumerate(quebradas):
        cor = "#e6e6e6"
        if s.startswith("$ "):
            cor = "#7fd48a"
        elif s.startswith("Opção"):
            cor = "#8fc1ff"
        elif s == "[...]":
            cor = "#999999"
        d.text((margem, margem + i * alt), s, font=f, fill=cor)
    img.save(DESTINO / nome, optimize=True)
    print("evidence/imagens/" + nome)


# ---------- gráficos ----------

def ler_resultados():
    with open(RAIZ / "evidence/desempenho/resultados.csv", encoding="utf-8") as f:
        return [{**r, "n": int(r["n"]), "ms": float(r["ms"]), "comparacoes": float(r["comparacoes"]),
                 "extra": int(r["extra"])} for r in csv.DictReader(f)]


def serie(dados, grupo, alg, cenario, campo):
    p = sorted((r["n"], r[campo]) for r in dados
               if (r["grupo"], r["algoritmo"], r["cenario"]) == (grupo, alg, cenario))
    return [x for x, _ in p], [y for _, y in p]


def eixo_log(ax, rotulo_y):
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_xlabel("Quantidade de registros (n), escala logarítmica")
    ax.set_ylabel(rotulo_y)
    ax.xaxis.set_major_formatter(lambda x, _: br(x))
    ax.yaxis.set_major_formatter(lambda y, _: br(y) if y >= 1 else f"{y:g}".replace(".", ","))
    ax.minorticks_off()


ALGS = ("InsertionSort", "MergeSort", "QuickSort")


def grafico_ordenacao(dados):
    fig, ax = plt.subplots(figsize=(6.6, 3.9))
    for alg, mk in zip(ALGS, "os^"):
        x, y = serie(dados, "ordenacao", alg, "aleatorio", "ms")
        ax.plot(x, y, marker=mk, color=COR[alg], label=alg)
    eixo_log(ax, "Tempo mediano (ms), escala logarítmica")
    ax.legend(frameon=False)
    salvar(fig, "grafico_ordenacao_tempo.png")


def grafico_cenarios(dados):
    fig, eixos = plt.subplots(1, 3, figsize=(6.9, 3.1), sharey=True)
    for ax, (cen, titulo) in zip(eixos, (("ordenado", "Já ordenado"), ("aleatorio", "Aleatório"),
                                         ("inverso", "Ordem inversa"))):
        v = [next(r["ms"] for r in dados if r["grupo"] == "ordenacao" and r["algoritmo"] == a and
                  r["cenario"] == cen and r["n"] == 50000) for a in ALGS]
        ax.scatter(range(3), v, color=[COR[a] for a in ALGS], s=70, zorder=3)
        for i, y in enumerate(v):
            ax.annotate(br(y, 2 if y < 100 else 0), (i, y), xytext=(0, 8), textcoords="offset points",
                        ha="center", fontsize=9, color=TINTA)
        ax.set_yscale("log")
        ax.set_ylim(0.1, 12000)
        ax.set_xlim(-0.6, 2.6)
        ax.set_xticks(range(3), ["Insertion", "Merge", "Quick"], fontsize=9)
        ax.set_title(titulo, fontsize=10, color=TINTA)
        ax.yaxis.set_major_formatter(lambda y, _: br(y) if y >= 1 else f"{y:g}".replace(".", ","))
        ax.minorticks_off()
    eixos[0].set_ylabel("Tempo mediano (ms), escala log.")
    fig.tight_layout()
    salvar(fig, "grafico_ordenacao_cenarios.png")


def grafico_comparacoes(dados):
    fig, ax = plt.subplots(figsize=(6.6, 3.9))
    for alg, mk in zip(ALGS, "os^"):
        x, y = serie(dados, "ordenacao", alg, "aleatorio", "comparacoes")
        ax.plot(x, y, marker=mk, color=COR[alg], label=alg + " (medido)")
    x, _ = serie(dados, "ordenacao", "InsertionSort", "aleatorio", "comparacoes")
    ax.plot(x, [n * n / 4 for n in x], "--", color=TINTA, lw=1.1, label="n²/4")
    x, _ = serie(dados, "ordenacao", "MergeSort", "aleatorio", "comparacoes")
    ax.plot(x, [n * math.log2(n) for n in x], ":", color=TINTA, lw=1.5, label="n log₂ n")
    eixo_log(ax, "Comparações, escala logarítmica")
    ax.legend(frameon=False, fontsize=9)
    salvar(fig, "grafico_comparacoes_teoria.png")


def grafico_busca(dados):
    fig, ax = plt.subplots(figsize=(6.6, 3.9))
    for alg, mk, nome in (("Sequencial", "o", "Sequencial"), ("Binaria", "s", "Binária"), ("ABB", "^", "ABB")):
        x, y = serie(dados, "busca", alg, "presente", "ms")
        ax.plot(x, [v * 1000 for v in y], marker=mk, color=COR[alg], label=nome)
    eixo_log(ax, "Tempo por consulta (µs), escala logarítmica")
    ax.legend(frameon=False)
    salvar(fig, "grafico_busca_tempo.png")


def grafico_altura(dados):
    fig, ax = plt.subplots(figsize=(6.6, 3.5))
    for cen, mk, nome in (("ordenado", "o", "Placas em ordem crescente"), ("aleatorio", "s", "Placas embaralhadas")):
        x, y = serie(dados, "abb_forma", "insercao", cen, "extra")
        ax.plot(x, y, marker=mk, color=COR[cen], label=nome)
        for a, b in zip(x, y):
            ax.annotate(br(b), (a, b), xytext=(0, 8), textcoords="offset points", ha="center", fontsize=9)
    eixo_log(ax, "Altura da ABB (níveis), escala log.")
    ax.set_xticks([1000, 5000, 10000, 20000])
    ax.set_ylim(10, 60000)
    ax.legend(frameon=False, loc="upper left")
    salvar(fig, "grafico_altura_abb.png")


# ---------- diagramas ----------

def caixa(ax, x, y, w, h, titulo, sub="", cor="#eaf2fd"):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0,rounding_size=0.08", fc=cor, ec=CINZA, lw=1))
    ax.text(x + w / 2, y + h / 2 + (0.14 if sub else 0), titulo, ha="center", va="center", fontsize=9.5,
            weight="bold", color=TINTA)
    if sub:
        ax.text(x + w / 2, y + h / 2 - 0.17, sub, ha="center", va="center", fontsize=8, color=TINTA)


def seta(ax, a, b, **k):
    ax.annotate("", b, a, arrowprops={"arrowstyle": "-|>", "color": CINZA, "lw": 1.1, **k})


def diagrama_modulos():
    fig, ax = plt.subplots(figsize=(6.9, 4.1))
    ax.set(xlim=(0, 10), ylim=(0, 5.6))
    ax.axis("off")
    caixa(ax, 0.2, 4.6, 2.7, 0.8, "main.c", "menu e mensagens", "#fdeee5")
    caixa(ax, 3.65, 4.6, 2.7, 0.8, "testes.c", "41 verificações", "#fdeee5")
    caixa(ax, 7.1, 4.6, 2.7, 0.8, "benchmark.c", "tempo e comparações", "#fdeee5")
    caixa(ax, 1.9, 3.1, 4.6, 0.8, "frota.c", "leitura dos CSV e escolha do veículo", "#e3f6f1")
    for x, t, s in ((0.1, "abb.c", "índice por placa"), (2.6, "grafo.c", "largura e Dijkstra"),
                    (5.1, "ordenacao.c", "três algoritmos"), (7.6, "busca.c", "sequencial e binária")):
        caixa(ax, x, 1.6, 2.3, 0.8, t, s)
    caixa(ax, 0.1, 0.2, 2.3, 0.8, "lista.c", "vetor dinâmico")
    caixa(ax, 5.1, 0.2, 4.8, 0.8, "veiculo.c", "registro e comparadores")
    for a, b in (((1.6, 4.6), (3.0, 3.9)), ((5, 4.6), (5, 3.9)), ((3.2, 3.1), (1.4, 2.4)), ((4.4, 3.1), (3.9, 2.4)),
                 ((1.25, 1.6), (1.25, 1.0)), ((6.25, 1.6), (6.25, 1.0)), ((8.75, 1.6), (8.75, 1.0)),
                 ((2.4, 0.6), (5.1, 0.6)), ((8.9, 4.6), (8.9, 2.4)), ((7.9, 4.6), (7.1, 2.4))):
        seta(ax, a, b)
    salvar(fig, "diagrama_modulos.png")


def inserir(raiz, chave):
    if raiz is None:
        return [chave, None, None]
    lado = 1 if chave < raiz[0] else 2
    raiz[lado] = inserir(raiz[lado], chave)
    return raiz


def remover(raiz, chave):
    """Mesmo método de src/abb.c: com dois filhos, sobe o sucessor."""
    if raiz is None:
        return None
    if chave != raiz[0]:
        lado = 1 if chave < raiz[0] else 2
        raiz[lado] = remover(raiz[lado], chave)
        return raiz
    if raiz[1] and raiz[2]:
        s = raiz[2]
        while s[1]:
            s = s[1]
        raiz[0] = s[0]
        raiz[2] = remover(raiz[2], s[0])
        return raiz
    return raiz[1] or raiz[2]


def desenhar(ax, raiz, destaque=(), raio=330, tam=9):
    pos, ordem = {}, []

    def visitar(n, nivel):
        if n:
            visitar(n[1], nivel + 1)
            pos[n[0]] = (len(ordem), -nivel)
            ordem.append(n[0])
            visitar(n[2], nivel + 1)
    visitar(raiz, 0)

    def ligar(n):
        for f in n[1:]:
            if f:
                ax.plot(*zip(pos[n[0]], pos[f[0]]), color=CINZA, lw=1.1, zorder=1)
                ligar(f)
    ligar(raiz)
    for c, (x, y) in pos.items():
        ax.scatter(x, y, s=raio, color="#f9c3a4" if c in destaque else "#dbe9fb", edgecolors=CINZA, zorder=2)
        ax.text(x, y, c, ha="center", va="center", fontsize=tam, color=TINTA, zorder=3)
    ax.axis("off")
    ax.margins(0.1, 0.16)
    return -min(y for _, y in pos.values()) + 1


def diagrama_remocao():
    raiz = None
    for c in (50, 30, 70, 20, 40, 60, 80, 65):
        raiz = inserir(raiz, c)
    fig, eixos = plt.subplots(2, 2, figsize=(6.9, 5))
    passos = (("(a) Após inserir 50, 30, 70, 20, 40, 60, 80 e 65", None, (20,)), ("(b) Remoção do 20 (folha)", 20, (60,)),
              ("(c) Remoção do 60 (um filho): o 65 sobe", 60, (50,)), ("(d) Remoção do 50 (dois filhos): sobe o sucessor, 65", 50, ()))
    for ax, (t, c, d) in zip(eixos.flat, passos):
        if c:
            raiz = remover(raiz, c)
        desenhar(ax, raiz, d)
        ax.set_title(t, fontsize=9)
    fig.tight_layout()
    salvar(fig, "diagrama_abb_remocao.png")


def linhas_csv(nome):
    with open(RAIZ / "dados" / nome, encoding="utf-8") as f:
        return [s.strip().split(";") for s in f if s.strip() and not s.startswith("#")]


def diagrama_abb_frota():
    raiz = None
    for v in linhas_csv("veiculos.csv"):
        raiz = inserir(raiz, v[0][3:])
    fig, ax = plt.subplots(figsize=(8.6, 4.6))
    altura = desenhar(ax, raiz, raio=430, tam=6.6)
    ax.margins(0.03, 0.06)
    print("  altura calculada no diagrama:", altura)
    salvar(fig, "diagrama_abb_frota.png")


def diagrama_grafo():
    pos = {"Uruaçu": (-1.1, 4.6), "Ceres": (-2.3, 3.5), "Jaraguá": (-0.7, 2.9), "Anápolis": (0, 1.4), "Goiânia": (-0.9, 0.2),
           "Aparecida de Goiânia": (-0.3, -1.0), "Brasília": (2.8, 2.3), "Formosa": (4, 3.3), "Luziânia": (2.9, 0.9),
           "Rio Verde": (-3.6, -1.7), "Itumbiara": (-1.0, -3.2), "Caldas Novas": (1.3, -2.1)}
    rota = {("Goiânia", "Aparecida de Goiânia"), ("Aparecida de Goiânia", "Caldas Novas")}
    fig, ax = plt.subplots(figsize=(6.8, 5.4))
    for a, b, km in linhas_csv("rotas.csv"):
        (x1, y1), (x2, y2) = pos[a], pos[b]
        na_rota = (a, b) in rota or (b, a) in rota
        ax.plot((x1, x2), (y1, y2), color=COR["MergeSort"] if na_rota else "#9a9a9a", lw=3.2 if na_rota else 1.2, zorder=1)
        ax.text((x1 + x2) / 2, (y1 + y2) / 2, km, fontsize=8.5, ha="center", va="center", color=TINTA, zorder=2,
                bbox={"fc": "white", "ec": "none", "pad": 1})
    for nome, (x, y) in pos.items():
        ax.text(x, y, nome, ha="center", va="center", fontsize=9, color=TINTA, zorder=3,
                bbox={"boxstyle": "round,pad=0.35", "fc": "#dbe9fb", "ec": CINZA})
    ax.axis("off")
    ax.margins(0.1, 0.07)
    salvar(fig, "diagrama_grafo_unidades.png")


if __name__ == "__main__":
    terminal("01_compilacao.txt", "terminal_01_compilacao.png")
    terminal("02_testes.txt", "terminal_02_testes.png")
    terminal("03_sanitizadores.txt", "terminal_03_sanitizadores.png")
    terminal("menu_01_listar.txt", "terminal_04_listar.png")
    terminal("menu_02_buscar.txt", "terminal_05_buscar.png", [(11, 28)])
    terminal("menu_03_cadastrar_remover.txt", "terminal_06_cadastrar_remover.png", [(11, 47)])
    terminal("menu_04_ordenar_km.txt", "terminal_07_ordenar.png", [(11, 27), (29, 31), (45, 45), (47, 49), (63, 63)])
    terminal("menu_05_revisao_e_km.txt", "terminal_08_revisao_km.png", [(11, 40)])
    terminal("menu_06_grafo.txt", "terminal_09_grafo.png", [(11, 35)])
    terminal("menu_07_atender.txt", "terminal_10_atender.png", [(11, 31)])
    terminal("menu_08_entradas_invalidas.txt", "terminal_11_entradas_invalidas.png", [(11, 38)])
    d = ler_resultados()
    grafico_ordenacao(d)
    grafico_cenarios(d)
    grafico_comparacoes(d)
    grafico_busca(d)
    grafico_altura(d)
    diagrama_modulos()
    diagrama_remocao()
    diagrama_abb_frota()
    diagrama_grafo()
