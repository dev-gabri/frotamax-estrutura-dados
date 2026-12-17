#!/bin/bash
# Compila, testa, executa os roteiros e mede o desempenho.
# Grava as saídas reais em evidence/. Uso: ./scripts/gerar_evidencias.sh
set -euo pipefail
export LC_ALL=en_US.UTF-8
cd "$(dirname "$0")/.."
mkdir -p evidence/saidas evidence/desempenho

# Executa um comando e grava o comando e a saída, como no terminal.
gravar() {
    local arquivo=$1 comando=$2
    { echo "\$ $comando"; bash -c "$comando" 2>&1; } > "evidence/saidas/$arquivo"
    echo "evidence/saidas/$arquivo"
}

{
    date '+%d/%m/%Y %H:%M:%S %z'
    uname -msr
    if [ "$(uname)" = Darwin ]; then
        sw_vers -productVersion
        sysctl -n machdep.cpu.brand_string hw.ncpu hw.memsize
    fi
    cc --version | head -1
} > evidence/saidas/00_ambiente.txt

gravar 01_compilacao.txt "make clean && make"
gravar 02_testes.txt "make -s test"
gravar 03_sanitizadores.txt "make -s sanitize | tail -2"
if command -v leaks > /dev/null; then
    gravar 04_vazamentos.txt "leaks --atExit -- ./build/testes | grep -E 'nodes malloced|leaks for'"
fi
for r in tests/roteiros/*.txt; do
    gravar "menu_$(basename "$r")" "./build/frotamax < $r"
done

echo "Medindo o desempenho (cerca de 1 minuto)..."
./build/benchmark > evidence/desempenho/resultados.csv
echo "evidence/desempenho/resultados.csv"
