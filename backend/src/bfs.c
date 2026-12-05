/*
 * ============================================================================
 * Arquivo: bfs.c
 * Responsavel: Eduarda
 * Secao do PDF: 3.2 - Busca em Largura (BFS)
 *
 * Resumo do que tem que ter:
 * - bfs_menor_caminho: usar BFS com fila, vetor de distancias e vetor de pais
 *   para encontrar o menor caminho em numero de etapas (arestas) entre origem
 *   e destino (grafo nao ponderado) e reconstruir o caminho em caminho_out.
 * - bfs_componentes_conexas: percorrer o grafo ignorando a direcao das arestas
 *   (usando adj e adj_rev) para identificar e contar componentes conexas.
 * ============================================================================
 */

#include "algoritmos.h"
#include <stddef.h>

int bfs_menor_caminho(const Grafo *g, int origem, int destino, int caminho_out[], int *tam_caminho) {
    if (tam_caminho != NULL) {
        *tam_caminho = 0;
    }
    if (g == NULL || origem < 0 || origem >= g->num_vertices || destino < 0 || destino >= g->num_vertices) {
        return -1;
    }
    if (!g->disciplinas[origem].ativo || !g->disciplinas[destino].ativo) {
        return -1;
    }

    int dist[MAX_VERTICES];
    int pai[MAX_VERTICES];
    int fila[MAX_VERTICES];
    int inicio = 0;
    int fim = 0;

    for (int i = 0; i < g->num_vertices; i++) {
        dist[i] = -1;
        pai[i] = -1;
    }

    dist[origem] = 0;
    fila[fim++] = origem;

    while (inicio < fim) {
        int u = fila[inicio++];
        if (u == destino) {
            break;
        }

        for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
            int v = p->destino;
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                pai[v] = u;
                fila[fim++] = v;
            }
        }
    }

    if (dist[destino] == -1) {
        return -1;
    }

    // Reconstroi o caminho de destino ate origem e inverte para ordem direta
    int temp[MAX_VERTICES];
    int k = 0;
    for (int v = destino; v != -1; v = pai[v]) {
        temp[k++] = v;
    }

    if (caminho_out != NULL) {
        for (int i = 0; i < k; i++) {
            caminho_out[i] = temp[k - 1 - i];
        }
    }
    if (tam_caminho != NULL) {
        *tam_caminho = k;
    }

    return dist[destino];
}

int bfs_componentes_conexas(const Grafo *g, int comp_out[]) {
    if (g == NULL) {
        return 0;
    }

    int comp_local[MAX_VERTICES];
    int *comp = (comp_out != NULL) ? comp_out : comp_local;

    for (int i = 0; i < g->num_vertices; i++) {
        comp[i] = -1;
    }

    int fila[MAX_VERTICES];
    int num_comp = 0;

    for (int s = 0; s < g->num_vertices; s++) {
        if (!g->disciplinas[s].ativo || comp[s] != -1) {
            continue;
        }

        int inicio = 0;
        int fim = 0;
        comp[s] = num_comp;
        fila[fim++] = s;

        while (inicio < fim) {
            int u = fila[inicio++];

            // Arestas de saida (u -> v)
            for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
                int v = p->destino;
                if (comp[v] == -1) {
                    comp[v] = num_comp;
                    fila[fim++] = v;
                }
            }

            // Arestas de entrada (v -> u), tratando o grafo como nao direcionado
            for (const AdjNode *p = g->adj_rev[u]; p != NULL; p = p->prox) {
                int v = p->destino;
                if (comp[v] == -1) {
                    comp[v] = num_comp;
                    fila[fim++] = v;
                }
            }
        }

        num_comp++;
    }

    return num_comp;
}
