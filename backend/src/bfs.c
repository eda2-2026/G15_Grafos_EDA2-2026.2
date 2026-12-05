// Busca em largura (BFS) para menor caminho em etapas e componentes conexas (Secao 3.2).

#include "algoritmos.h"
#include <stddef.h>

// Encontra o menor numero de etapas (arestas) entre origem e destino.
// Como o grafo nao tem pesos, a BFS com fila visita em camadas (distancia 0, 1, 2...),
// entao a primeira vez que chegamos no destino ja e garantido que e o caminho mais curto.
// Complexidade: O(V + E), pois cada vertice entra na fila no maximo uma vez e cada aresta e olhada uma vez.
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

    int dist[MAX_VERTICES]; // Distancia em arestas ate a origem (-1 significa ainda nao visitado)
    int pai[MAX_VERTICES];  // Guarda de qual vertice viemos (arvore da BFS) para reconstruir o caminho
    int fila[MAX_VERTICES]; // Fila FIFO usada para expandir camada por camada
    int inicio = 0;
    int fim = 0;

    // Marca todos os vertices como nao visitados
    for (int i = 0; i < g->num_vertices; i++) {
        dist[i] = -1;
        pai[i] = -1;
    }

    // Comeca pela origem (camada 0) e coloca na fila
    dist[origem] = 0;
    fila[fim++] = origem;

    while (inicio < fim) {
        // Retira o proximo vertice da frente da fila
        int u = fila[inicio++];

        // Se chegou no destino, ja temos a menor distancia e podemos parar
        if (u == destino) {
            break;
        }

        // Visita todas as disciplinas que u libera (arestas de saida u -> v)
        for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
            int v = p->destino;
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1; // v fica na proxima camada
                pai[v] = u;            // Registra quem descobriu v
                fila[fim++] = v;       // Enfileira v para explorar seus vizinhos depois
            }
        }
    }

    // Se o destino continuou com -1, nao existe caminho direcionado da origem ate ele
    if (dist[destino] == -1) {
        return -1;
    }

    // Reconstroi o caminho voltando pelos pais (destino -> ... -> origem)
    int temp[MAX_VERTICES];
    int k = 0;
    for (int v = destino; v != -1; v = pai[v]) {
        temp[k++] = v;
    }

    // Inverte para entregar o caminho na ordem certa (origem -> ... -> destino)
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

// Identifica e conta quantas componentes conexas (grupos isolados de materias) existem na grade.
// Como componente conexa ignora a direcao das setas, percorremos tanto adj quanto adj_rev.
// Complexidade: O(V + E).
int bfs_componentes_conexas(const Grafo *g, int comp_out[]) {
    if (g == NULL) {
        return 0;
    }

    int comp_local[MAX_VERTICES];
    int *comp = (comp_out != NULL) ? comp_out : comp_local;

    // -1 indica que a disciplina ainda nao pertence a nenhuma componente
    for (int i = 0; i < g->num_vertices; i++) {
        comp[i] = -1;
    }

    int fila[MAX_VERTICES];
    int num_comp = 0;

    // Passa por todas as disciplinas; toda vez que acha uma sem componente, dispara uma BFS
    for (int s = 0; s < g->num_vertices; s++) {
        if (!g->disciplinas[s].ativo || comp[s] != -1) {
            continue;
        }

        int inicio = 0;
        int fim = 0;
        comp[s] = num_comp;
        fila[fim++] = s;

        // A BFS marca todos os vertices alcancaveis a partir de s com o mesmo numero de componente
        while (inicio < fim) {
            int u = fila[inicio++];

            // Olha vizinhos seguindo a seta (u -> v)
            for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
                int v = p->destino;
                if (comp[v] == -1) {
                    comp[v] = num_comp;
                    fila[fim++] = v;
                }
            }

            // Olha vizinhos na direcao contraria (v -> u), tratando a ligacao como nao direcionada
            for (const AdjNode *p = g->adj_rev[u]; p != NULL; p = p->prox) {
                int v = p->destino;
                if (comp[v] == -1) {
                    comp[v] = num_comp;
                    fila[fim++] = v;
                }
            }
        }

        num_comp++; // Terminou de marcar essa componente inteira
    }

    return num_comp;
}
