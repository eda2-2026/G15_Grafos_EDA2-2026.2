/*
 * ============================================================================
 * Arquivo: algoritmos.h
 * Responsavel: Contrato compartilhado (Eduarda & Pedro Lucas / Pwdrinho)
 *
 * Resumo do que deve conter:
 * - Declaracoes (assinaturas) de todos os algoritmos do Capitulo 3 usados no
 *   projeto, conectando cada arquivo .c ao main.c e ao servidor.c:
 *     * bfs.c        -> Eduarda
 *     * bipartido.c  -> Eduarda
 *     * dfs.c        -> Pedro Lucas (Pwdrinho)
 *     * kosaraju.c   -> Pedro Lucas (Pwdrinho)
 *     * topologica.c -> Pedro Lucas (Pwdrinho)
 * ============================================================================
 */

#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "grafo.h"

// Secao 3.2 - BFS (bfs.c - Eduarda)
int bfs_menor_caminho(const Grafo *g, int origem, int destino, int caminho_out[], int *tam_caminho);
int bfs_componentes_conexas(const Grafo *g, int comp_out[]);

// Secao 3.4 - Teste de Biparticao (bipartido.c - Eduarda)
bool grafo_eh_bipartido(const Grafo *g, int cores_out[]);

// Secao 3.2 / 3.5 / 3.6 - DFS e Deteccao de Ciclos (dfs.c - Pedro Lucas)
void dfs_alcancaveis(const Grafo *g, int origem, bool visitado_out[], int ordem_out[], int *tam_out);
void dfs_prerequisitos(const Grafo *g, int alvo, bool visitado_out[], int ordem_out[], int *tam_out);
bool grafo_detectar_ciclo(const Grafo *g);

// Secao 3.5 - Componentes Fortemente Conexas (kosaraju.c - Pedro Lucas)
int grafo_componentes_fortemente_conexas(const Grafo *g, int scc_out[]);

// Secao 3.6 - DAG e Ordenacao Topologica (topologica.c - Pedro Lucas)
bool grafo_ordenacao_topologica(const Grafo *g, int ordem_out[], int *tam_out, int nivel_semestre_out[]);

#endif
