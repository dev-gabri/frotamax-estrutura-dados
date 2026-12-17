# Frota Max: laboratório de Estrutura de Dados

Trabalho de complementação curricular de Estrutura de Dados (ADS, UniEVANGÉLICA).

O programa recebe uma unidade e uma categoria de veículo e indica o veículo disponível
mais próximo, desde que a revisão esteja em dia. Os veículos ficam em uma árvore binária
de busca indexada pela placa, e as unidades, em um grafo percorrido com Dijkstra. O menu
também ordena a frota por placa, quilometragem ou revisão com três algoritmos diferentes.

Relatório técnico: [Word](docs/relatorio-estrutura-de-dados.docx) e
[PDF](docs/relatorio-estrutura-de-dados.pdf).

## Onde está cada parte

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
tests/testes.c       41 verificações
tests/roteiros/      entradas que reproduzem as telas do relatório
benchmark/           tempo, comparações e movimentos
dados/               veículos e rotas em CSV
scripts/             execução das demonstrações e desenho das figuras
evidence/            saídas do programa, medições e imagens
docs/                relatório
```

## Como executar

Requer `make` e um compilador com suporte a C11. Foi desenvolvido e testado em macOS com
Apple clang 21.

```bash
make            # programa, testes e benchmark
make run        # menu
make test       # 41 verificações
make sanitize   # as mesmas verificações com ASan e UBSan
make bench      # medições em CSV, cerca de 1 minuto
```

Os comandos abaixo substituem o conteúdo de `evidence/`:

```bash
./scripts/gerar_evidencias.sh
pip install matplotlib pillow
python3 scripts/gerar_imagens.py
```

## Medições

MacBook Air M4, 17/12/2026. Ordenação de registros em ordem aleatória, mediana de
7 execuções, em ms:

| Registros | InsertionSort | MergeSort | QuickSort |
| ---: | ---: | ---: | ---: |
| 1.000 | 0,76 | 0,09 | 0,09 |
| 10.000 | 84,77 | 1,30 | 1,33 |
| 50.000 | 1.702,62 | 8,09 | 7,76 |
| 500.000 | — | 96,66 | 93,20 |

Busca de placas existentes, em µs por consulta. Cada lote tem 1.000 consultas, e o valor é
a mediana de 7 lotes na busca sequencial e de 101 na binária e na ABB:

| Registros | Sequencial | Binária | ABB |
| ---: | ---: | ---: | ---: |
| 1.000 | 1,39 | 0,06 | 0,08 |
| 10.000 | 11,97 | 0,10 | 0,15 |
| 100.000 | 101,05 | 0,15 | 0,24 |
| 1.000.000 | 1.032,64 | 0,21 | 0,33 |

O arquivo [`resultados.csv`](evidence/desempenho/resultados.csv) inclui os vetores já
ordenados e invertidos, as buscas sem sucesso e as contagens de comparações.

## Limitações

- A ABB não é balanceada. Se as placas entram em ordem crescente, a altura chega a *n*;
  o benchmark mede esse caso.
- O que muda pelo menu se perde ao sair: o programa não grava os CSV.
- Veículos e placas são fictícios, e as distâncias entre as cidades são aproximadas.

Gabriel Pedro Neto França, ADS, UniEVANGÉLICA, 2026/2.
