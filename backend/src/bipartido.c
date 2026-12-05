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
#include <stddef.h>

bool grafo_eh_bipartido(const Grafo *g, int cores_out[]) {
    if (g == NULL) {
        return false;
    }

    int cores_local[MAX_VERTICES];
    int *cores = (cores_out != NULL) ? cores_out : cores_local;

    for (int i = 0; i < g->num_vertices; i++) {
        cores[i] = -1;
    }

    int fila[MAX_VERTICES];

    for (int s = 0; s < g->num_vertices; s++) {
        if (!g->disciplinas[s].ativo || cores[s] != -1) {
            continue;
        }

        int inicio = 0;
        int fim = 0;
        cores[s] = 0; // Turno A
        fila[fim++] = s;

        while (inicio < fim) {
            int u = fila[inicio++];

            // Verifica vizinhos pelas arestas de saida (u -> v)
            for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
                int v = p->destino;
                if (cores[v] == -1) {
                    cores[v] = 1 - cores[u];
                    fila[fim++] = v;
                } else if (cores[v] == cores[u]) {
                    return false; // Ciclo impar detectado
                }
            }

            // Verifica vizinhos pelas arestas de entrada (v -> u)
            for (const AdjNode *p = g->adj_rev[u]; p != NULL; p = p->prox) {
                int v = p->destino;
                if (cores[v] == -1) {
                    cores[v] = 1 - cores[u];
                    fila[fim++] = v;
                } else if (cores[v] == cores[u]) {
                    return false; // Ciclo impar detectado
                }
            }
        }
    }

    return true;
}
