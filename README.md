# Frota Max — Laboratório de Estrutura de Dados

Trabalho de complementação curricular de Estrutura de Dados (ADS — UniEVANGÉLICA).
O programa, em C11 e sem bibliotecas externas, usa o domínio do Frota Max para resolver
um problema de alocação: **qual veículo disponível, da categoria pedida e com a revisão
em dia, está mais perto da unidade solicitante?**

O relatório final está em [`docs/relatorio-estrutura-de-dados.docx`](docs/relatorio-estrutura-de-dados.docx)
(também em [PDF](docs/relatorio-estrutura-de-dados.pdf)).

## O que foi implementado

| Etapa do enunciado | Onde está |
| --- | --- |
| InsertionSort, MergeSort e QuickSort | `src/ordenacao.c` |
| Busca sequencial e busca binária | `src/busca.c` |
| Árvore binária de busca: inserção, busca e remoção | `src/abb.c` |
| Grafo: listas de adjacência, busca em largura e Dijkstra | `src/grafo.c` |
| Problema aplicado | `src/frota.c` e `src/main.c` |
| Comparação de desempenho | `benchmark/benchmark.c` |

## Estrutura

```text
include/, src/       módulos em C e menu (main.c)
tests/testes.c       41 verificações automatizadas
tests/roteiros/      entradas usadas nas demonstrações do menu
benchmark/           medição de tempo, comparações e movimentos
dados/               veículos e rotas fictícios, em CSV
scripts/             geração das evidências e das figuras
evidence/            saídas reais, resultados do benchmark e imagens
docs/                relatório técnico
```

## Como executar

Pré-requisitos: compilador C (clang ou gcc) e `make`, em macOS ou Linux.

```bash
make            # compila tudo com avisos tratados como erro
make run        # abre o menu
make test       # testes
make sanitize   # testes com AddressSanitizer e UndefinedBehaviorSanitizer
make bench      # benchmark em CSV (cerca de 1 minuto)
```

Para refazer as evidências e as figuras (as figuras exigem Python 3):

```bash
./scripts/gerar_evidencias.sh
pip install matplotlib pillow
python3 scripts/gerar_imagens.py
```

## Resultados (17/12/2026, MacBook Air M4)

Mediana de 7 execuções, em ms, com registros em ordem aleatória:

| Registros | InsertionSort | MergeSort | QuickSort |
| ---: | ---: | ---: | ---: |
| 1.000 | 0,76 | 0,09 | 0,09 |
| 10.000 | 84,77 | 1,30 | 1,33 |
| 50.000 | 1.702,62 | 8,09 | 7,76 |
| 500.000 | — | 96,66 | 93,20 |

Tempo por consulta, em µs, para placas existentes (lotes de 1.000 consultas; mediana de
7 lotes na busca sequencial e de 101 nas demais):

| Registros | Sequencial | Binária | ABB |
| ---: | ---: | ---: | ---: |
| 1.000 | 1,39 | 0,06 | 0,08 |
| 10.000 | 11,97 | 0,10 | 0,15 |
| 100.000 | 101,05 | 0,15 | 0,24 |
| 1.000.000 | 1.032,64 | 0,21 | 0,33 |

As medições completas, com os casos ordenado e inverso e as contagens de comparações,
estão em [`evidence/desempenho/resultados.csv`](evidence/desempenho/resultados.csv).

## Limites

- A ABB não é balanceada: com placas inseridas em ordem crescente, ela vira uma lista
  (altura igual a n). O benchmark mede esse caso.
- Cadastros, remoções e reservas valem só durante a execução; o programa não grava os CSV.
- Veículos e placas são fictícios e as distâncias são aproximadas, apenas para o exercício.

Gabriel Pedro Neto França — ADS, UniEVANGÉLICA, 2026/2.
