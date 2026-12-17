CC ?= cc
CFLAGS ?= -O2
AVISOS = -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror
CPPFLAGS += -Iinclude -D_POSIX_C_SOURCE=200809L

MODULOS = src/veiculo.c src/lista.c src/ordenacao.c src/busca.c src/abb.c src/grafo.c src/frota.c
CABECALHOS = $(wildcard include/*.h)
SANITIZADORES = -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: all run test sanitize bench clean

all: build/frotamax build/testes build/benchmark

build:
	mkdir -p build

build/frotamax: src/main.c $(MODULOS) $(CABECALHOS) | build
	$(CC) $(AVISOS) $(CFLAGS) $(CPPFLAGS) src/main.c $(MODULOS) -o $@

build/testes: tests/testes.c $(MODULOS) $(CABECALHOS) | build
	$(CC) $(AVISOS) $(CFLAGS) $(CPPFLAGS) tests/testes.c $(MODULOS) -o $@

build/benchmark: benchmark/benchmark.c $(MODULOS) $(CABECALHOS) | build
	$(CC) $(AVISOS) $(CFLAGS) $(CPPFLAGS) benchmark/benchmark.c $(MODULOS) -o $@

run: build/frotamax
	./build/frotamax

test: build/testes
	./build/testes

# Testes com detecção de acesso inválido à memória e de comportamento indefinido
sanitize: | build
	$(CC) $(AVISOS) $(SANITIZADORES) $(CPPFLAGS) tests/testes.c $(MODULOS) -o build/testes_san
	./build/testes_san

bench: build/benchmark
	./build/benchmark

clean:
	rm -rf build
