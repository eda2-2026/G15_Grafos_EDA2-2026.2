// Busca em profundidade (DFS) para alcance, pre-requisitos e deteccao de ciclos (Secoes 3.2, 3.5 e 3.6).

#include "algoritmos.h"
#include <stddef.h>

enum {
    DFS_NAO_VISITADO = 0,
    DFS_VISITANDO    = 1,
    DFS_CONCLUIDO    = 2
};

// Percorre recursivamente as listas de adjacencia fornecidas (normal ou transposta),
// registrando cada novo vertice alcancado em visitado_out e ordem_out.
static void dfs_explorar_recursivo(const Grafo *g,
                                   AdjNode *const listas[],
                                   int u,
                                   bool visitado_local[],
                                   bool visitado_out[],
                                   int ordem_out[],
                                   int *tam_out) {
    for (const AdjNode *p = listas[u]; p != NULL; p = p->prox) {
        int v = p->destino;
        if (v < 0 || v >= g->num_vertices || !g->disciplinas[v].ativo) {
            continue;
        }

        if (!visitado_local[v]) {
            visitado_local[v] = true;
            if (visitado_out != NULL) {
                visitado_out[v] = true;
            }
            if (ordem_out != NULL && tam_out != NULL) {
                ordem_out[(*tam_out)++] = v;
            }
            dfs_explorar_recursivo(g, listas, v, visitado_local, visitado_out, ordem_out, tam_out);
        }
    }
}

// Funcao auxiliar compartilhada entre dfs_alcancaveis e dfs_prerequisitos.
// Complexidade: O(V + E).
static void dfs_coletar(const Grafo *g,
                        AdjNode *const listas[],
                        int inicio,
                        bool visitado_out[],
                        int ordem_out[],
                        int *tam_out) {
    int tam_local = 0;
    int *tam_ptr = (tam_out != NULL) ? tam_out : &tam_local;
    *tam_ptr = 0;

    if (g == NULL) {
        return;
    }

    if (visitado_out != NULL) {
        for (int i = 0; i < g->num_vertices; i++) {
            visitado_out[i] = false;
        }
    }

    if (inicio < 0 || inicio >= g->num_vertices || !g->disciplinas[inicio].ativo) {
        return;
    }

    // Marca o vertice inicial apenas no controle interno para nao lista-lo como
    // pre-requisito ou desbloqueio de si mesmo (inclusive quando ha ciclos).
    bool visitado_local[MAX_VERTICES] = {false};
    visitado_local[inicio] = true;

    dfs_explorar_recursivo(g, listas, inicio, visitado_local, visitado_out, ordem_out, tam_ptr);
}

// Lista todas as disciplinas desbloqueadas direta ou indiretamente a partir de origem (usando g->adj).
// Complexidade: O(V + E).
void dfs_alcancaveis(const Grafo *g, int origem, bool visitado_out[], int ordem_out[], int *tam_out) {
    if (g == NULL) {
        if (tam_out != NULL) *tam_out = 0;
        return;
    }
    dfs_coletar(g, g->adj, origem, visitado_out, ordem_out, tam_out);
}

// Lista todos os pre-requisitos diretos e indiretos de alvo usando o grafo transposto (g->adj_rev).
// Complexidade: O(V + E).
void dfs_prerequisitos(const Grafo *g, int alvo, bool visitado_out[], int ordem_out[], int *tam_out) {
    if (g == NULL) {
        if (tam_out != NULL) *tam_out = 0;
        return;
    }
    dfs_coletar(g, g->adj_rev, alvo, visitado_out, ordem_out, tam_out);
}

// Visita o vertice u mantendo os 3 estados da DFS para identificar arestas de retorno.
static bool dfs_ciclo_visitar(const Grafo *g, int u, int estado[]) {
    estado[u] = DFS_VISITANDO;

    for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
        int v = p->destino;
        if (v < 0 || v >= g->num_vertices || !g->disciplinas[v].ativo) {
            continue;
        }

        // Se o vizinho ainda esta na pilha de recursao atual, encontramos um ciclo direcionado.
        if (estado[v] == DFS_VISITANDO) {
            return true;
        }
        if (estado[v] == DFS_NAO_VISITADO && dfs_ciclo_visitar(g, v, estado)) {
            return true;
        }
    }

    estado[u] = DFS_CONCLUIDO;
    return false;
}

// Verifica se o grafo direcionado possui algum ciclo (dependencia circular impossivel).
// Complexidade: O(V + E).
bool grafo_detectar_ciclo(const Grafo *g) {
    if (g == NULL) {
        return false;
    }

    int estado[MAX_VERTICES];
    for (int i = 0; i < g->num_vertices; i++) {
        estado[i] = DFS_NAO_VISITADO;
    }

    // Reinicia a busca em cada componente para cobrir vertices desconexos ou sem pre-requisitos.
    for (int i = 0; i < g->num_vertices; i++) {
        if (g->disciplinas[i].ativo && estado[i] == DFS_NAO_VISITADO) {
            if (dfs_ciclo_visitar(g, i, estado)) {
                return true;
            }
        }
    }

    return false;
}
