/*
 * ============================================================================
 * Arquivo: topologica.c
 * Responsavel: Pedro Lucas (Pwdrinho)
 * Secao do PDF: 3.6 - DAGs e Ordenacao Topologica (Algoritmo de Kahn)
 *
 * Resumo do que tem que ter:
 * - grafo_ordenacao_topologica: usar o algoritmo de Kahn (copia de grau_entrada
 *   + fila de vertices com grau 0) para gerar uma ordem valida em ordem_out[].
 * - Calcular simultaneamente o semestre minimo de cada disciplina em
 *   nivel_semestre_out[] (max(nivel[u] + 1) para cada aresta u -> v).
 * - Retornar true se todos os vertices foram ordenados (DAG valido) ou false
 *   se houver ciclo.
 * ============================================================================
 */

#include "algoritmos.h"

bool grafo_ordenacao_topologica(const Grafo *g, int ordem_out[], int *tam_out, int nivel_semestre_out[]) {
    // TODO (Pedro Lucas): implementar Kahn + calculo do semestre minimo
    (void)ordem_out;
    for (int i = 0; i < g->num_vertices; i++) nivel_semestre_out[i] = 1;
    *tam_out = 0;
    return g->num_vertices == 0;
}
