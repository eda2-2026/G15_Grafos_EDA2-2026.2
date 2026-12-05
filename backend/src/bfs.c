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

int bfs_menor_caminho(const Grafo *g, int origem, int destino, int caminho_out[], int *tam_caminho) {
    // TODO (Eduarda): implementar BFS para menor caminho em numero de etapas
    (void)g;
    (void)origem;
    (void)destino;
    (void)caminho_out;
    *tam_caminho = 0;
    return -1;
}

int bfs_componentes_conexas(const Grafo *g, int comp_out[]) {
    // TODO (Eduarda): implementar BFS para marcar cada componente conexa em comp_out
    for (int i = 0; i < g->num_vertices; i++) comp_out[i] = -1;
    return 0;
}
