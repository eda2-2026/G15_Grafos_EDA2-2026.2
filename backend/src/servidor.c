/*
 * ============================================================================
 * Arquivo: servidor.c
 * Responsavel: Pedro Lucas (Pwdrinho)
 *
 * Resumo do que tem que ter:
 * - Micro-servidor HTTP em C (sockets POSIX) na porta 8080 com cabecalhos CORS
 *   para conectar o backend em C ao frontend Web.
 * - Rotas JSON recomendadas:
 *     * GET  /api/estado                  -> vertices, arestas, topologica, SCC, bipartido, comp
 *     * GET  /api/bfs?origem=X&destino=Y  -> menor caminho em etapas (BFS)
 *     * GET  /api/dfs?id=X                -> pre-requisitos e desbloqueios (DFS)
 *     * POST /api/disciplina              -> adiciona disciplina
 *     * POST /api/prerequisito            -> adiciona/remove aresta
 *     * POST /api/reset                   -> recarrega grade exemplo
 * ============================================================================
 */

#include "servidor.h"
#include "algoritmos.h"
#include <stdio.h>

void executar_servidor(Grafo *g, int porta) {
    // TODO (Pedro Lucas): implementar socket HTTP e rotas JSON para o frontend
    (void)g;
    printf("Servidor HTTP na porta %d ainda nao implementado.\n", porta);
}
