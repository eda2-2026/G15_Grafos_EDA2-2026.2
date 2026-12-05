/*
 * ============================================================================
 * Arquivo: bipartido.c
 * Responsavel: Eduarda
 * Secao do PDF: 3.4 - Teste de Biparticao (2-Coloracao via BFS)
 *
 * Resumo do que tem que ter:
 * - grafo_eh_bipartido: tentar colorir o grafo com 2 cores (0 = Turno A,
 *   1 = Turno B) via BFS considerando todas as conexoes (adj e adj_rev).
 * - Se encontrar dois vizinhos com a mesma cor, retornar false (ciclo impar).
 * - Caso contrario, preencher cores_out[] e retornar true.
 * ============================================================================
 */

#include "algoritmos.h"

bool grafo_eh_bipartido(const Grafo *g, int cores_out[]) {
    // TODO (Eduarda): implementar teste de biparticao (2-coloracao via BFS)
    for (int i = 0; i < g->num_vertices; i++) cores_out[i] = -1;
    return false;
}
