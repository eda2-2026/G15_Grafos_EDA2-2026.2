/*
 * ============================================================================
 * Arquivo: kosaraju.c
 * Responsavel: Pedro Lucas (Pwdrinho)
 * Secao do PDF: 3.5 - Conectividade em Grafos Direcionados (SCC)
 *
 * Resumo do que tem que ter:
 * - grafo_componentes_fortemente_conexas: implementar o algoritmo de Kosaraju:
 *     1) Primeira DFS em g->adj empilhando vertices por ordem de termino.
 *     2) Segunda DFS em g->adj_rev na ordem inversa da pilha, atribuindo o ID
 *        da componente fortemente conexa em scc_out[].
 * - Retornar o numero total de SCCs (grupos com mais de 1 vertice indicam
 *   ciclos de dependencia mutua na grade).
 * ============================================================================
 */

#include "algoritmos.h"

int grafo_componentes_fortemente_conexas(const Grafo *g, int scc_out[]) {
    // TODO (Pedro Lucas): implementar Kosaraju (duas passadas de DFS)
    for (int i = 0; i < g->num_vertices; i++) scc_out[i] = -1;
    return 0;
}
