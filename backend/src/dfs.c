/*
 * ============================================================================
 * Arquivo: dfs.c
 * Responsavel: Pedro Lucas (Pwdrinho)
 * Secao do PDF: 3.2, 3.5 e 3.6 - Busca em Profundidade (DFS) e Ciclos
 *
 * Resumo do que tem que ter:
 * - dfs_alcancaveis: DFS a partir de origem usando g->adj para listar todas as
 *   disciplinas desbloqueadas direta ou indiretamente.
 * - dfs_prerequisitos: DFS a partir de alvo usando g->adj_rev (grafo transposto)
 *   para listar todos os pre-requisitos diretos e indiretos.
 * - grafo_detectar_ciclo: DFS com 3 estados (0=nao visitado, 1=visitando/pilha,
 *   2=concluido) para detectar se existe ciclo em grafo direcionado.
 * ============================================================================
 */

#include "algoritmos.h"

void dfs_alcancaveis(const Grafo *g, int origem, bool visitado_out[], int ordem_out[], int *tam_out) {
    // TODO (Pedro Lucas): implementar DFS em g->adj a partir de origem
    (void)origem;
    (void)ordem_out;
    for (int i = 0; i < g->num_vertices; i++) visitado_out[i] = false;
    *tam_out = 0;
}

void dfs_prerequisitos(const Grafo *g, int alvo, bool visitado_out[], int ordem_out[], int *tam_out) {
    // TODO (Pedro Lucas): implementar DFS em g->adj_rev a partir de alvo
    (void)alvo;
    (void)ordem_out;
    for (int i = 0; i < g->num_vertices; i++) visitado_out[i] = false;
    *tam_out = 0;
}

bool grafo_detectar_ciclo(const Grafo *g) {
    // TODO (Pedro Lucas): implementar deteccao de ciclos direcionados com 3 estados
    (void)g;
    return false;
}
