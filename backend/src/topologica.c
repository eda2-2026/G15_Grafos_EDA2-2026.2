// Ordenacao topologica (Algoritmo de Kahn) e calculo do semestre minimo (Secao 3.6).

#include "algoritmos.h"
#include <stddef.h>

// Nucleo do algoritmo de Kahn.
// Se respeitar_fluxograma == true, parte do semestre recomendado da disciplina;
// se false, parte tudo do 1o semestre (Kahn puro / menor numero de semestres possivel).
// Complexidade: O(V + E).
static bool kahn_executar(const Grafo *g,
                          bool respeitar_fluxograma,
                          int ordem_out[],
                          int *tam_out,
                          int nivel_semestre_out[]) {
    if (tam_out != NULL) {
        *tam_out = 0;
    }
    if (g == NULL) {
        return false;
    }

    int grau_restante[MAX_VERTICES];
    int nivel_local[MAX_VERTICES];
    int fila[MAX_VERTICES];
    int inicio = 0;
    int fim = 0;
    int total_ativos = 0;

    // Copia os graus de entrada para nao alterar a estrutura original do grafo.
    for (int i = 0; i < g->num_vertices; i++) {
        if (!g->disciplinas[i].ativo) {
            grau_restante[i] = 0;
            nivel_local[i] = 0;
            continue;
        }

        total_ativos++;
        grau_restante[i] = g->grau_entrada[i];
        nivel_local[i] = (respeitar_fluxograma && g->disciplinas[i].semestre > 0)
            ? g->disciplinas[i].semestre
            : 1;

        if (grau_restante[i] == 0) {
            fila[fim++] = i;
        }
    }

    int ordem_local[MAX_VERTICES];
    int ordenados = 0;

    while (inicio < fim) {
        int u = fila[inicio++];
        ordem_local[ordenados++] = u;

        for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
            int v = p->destino;
            if (v < 0 || v >= g->num_vertices || !g->disciplinas[v].ativo) {
                continue;
            }

            // O semestre minimo de v precisa ser posterior ao de todos os seus pre-requisitos.
            if (nivel_local[u] + 1 > nivel_local[v]) {
                nivel_local[v] = nivel_local[u] + 1;
            }

            grau_restante[v]--;
            if (grau_restante[v] == 0) {
                fila[fim++] = v;
            }
        }
    }

    if (ordem_out != NULL) {
        for (int i = 0; i < ordenados; i++) {
            ordem_out[i] = ordem_local[i];
        }
    }
    if (tam_out != NULL) {
        *tam_out = ordenados;
    }
    if (nivel_semestre_out != NULL) {
        for (int i = 0; i < g->num_vertices; i++) {
            nivel_semestre_out[i] = nivel_local[i];
        }
    }

    // Se algum vertice ativo ficou de fora da fila, existe pelo menos um ciclo no grafo.
    return ordenados == total_ativos;
}

// Ordenacao topologica respeitando o semestre recomendado do fluxograma.
bool grafo_ordenacao_topologica(const Grafo *g, int ordem_out[], int *tam_out, int nivel_semestre_out[]) {
    return kahn_executar(g, true, ordem_out, tam_out, nivel_semestre_out);
}

// Ordenacao topologica pura (Kahn): ignora o fluxograma e calcula o menor semestre real possivel.
bool grafo_ordenacao_topologica_minima(const Grafo *g, int ordem_out[], int *tam_out, int nivel_semestre_out[]) {
    return kahn_executar(g, false, ordem_out, tam_out, nivel_semestre_out);
}
