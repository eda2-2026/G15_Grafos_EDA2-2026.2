/*
 * ============================================================================
 * Arquivo: main.c
 * Responsavel: Pedro Lucas (Pwdrinho)
 *
 * Resumo do que tem que ter:
 * - Ponto de entrada do programa conectando todos os modulos (grafo.h,
 *   algoritmos.h e servidor.h).
 * - Menu interativo no terminal (CLI) para testar cada algoritmo do Cap. 3
 *   individualmente (lista de adjacencia, BFS, DFS, biparticao, Kosaraju,
 *   ordenacao topologica).
 * - Suporte a flag `--server` para iniciar o servidor HTTP na porta 8080.
 * ============================================================================
 */

#include "grafo.h"
#include "algoritmos.h"
#include "servidor.h"
#include <stdio.h>
#include <string.h>

static void executar_cli(Grafo *g) {
    // TODO (Pedro Lucas): montar menu interativo chamando os algoritmos de algoritmos.h
    printf("Planejador de Grade Curricular (CLI) - %d disciplinas carregadas.\n", g->num_vertices);
    grafo_imprimir_lista_adj(g);
}

int main(int argc, char *argv[]) {
    Grafo g;
    grafo_init(&g);
    grafo_carregar_exemplo(&g);

    if (argc > 1 && strcmp(argv[1], "--server") == 0) {
        executar_servidor(&g, 8080);
    } else {
        executar_cli(&g);
    }

    grafo_liberar(&g);
    return 0;
}
