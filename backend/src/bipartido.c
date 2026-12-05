// Teste de biparticao usando 2-coloracao via BFS (Secao 3.4).

#include "algoritmos.h"
#include <stddef.h>

// Verifica se e possivel dividir as materias em 2 turnos (cor 0 = Turno A, cor 1 = Turno B)
// sem que uma materia fique no mesmo turno de um pre-requisito direto dela.
// Pela teoria da aula, o grafo so e bipartido se nao tiver nenhum ciclo de tamanho impar.
// Complexidade: O(V + E).
bool grafo_eh_bipartido(const Grafo *g, int cores_out[]) {
    if (g == NULL) {
        return false;
    }

    int cores_local[MAX_VERTICES];
    int *cores = (cores_out != NULL) ? cores_out : cores_local;

    // -1 indica que o vertice ainda nao recebeu cor (nao visitado)
    for (int i = 0; i < g->num_vertices; i++) {
        cores[i] = -1;
    }

    int fila[MAX_VERTICES];

    // Faz o laco em todos os vertices para funcionar mesmo se o grafo tiver varias componentes conexas
    for (int s = 0; s < g->num_vertices; s++) {
        if (!g->disciplinas[s].ativo || cores[s] != -1) {
            continue;
        }

        // Comeca a componente pintando o primeiro vertice com a cor 0 (Turno A)
        int inicio = 0;
        int fim = 0;
        cores[s] = 0;
        fila[fim++] = s;

        while (inicio < fim) {
            int u = fila[inicio++];

            // Checa os vizinhos de saida (u -> v): todo vizinho precisa ter a cor oposta (1 - cores[u])
            for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
                int v = p->destino;
                if (cores[v] == -1) {
                    cores[v] = 1 - cores[u]; // Alterna entre 0 e 1 a cada camada
                    fila[fim++] = v;
                } else if (cores[v] == cores[u]) {
                    // Dois vizinhos com a mesma cor provam que existe um ciclo impar
                    return false;
                }
            }

            // Checa tambem os vizinhos de entrada (v -> u), porque a biparticao vale para toda ligacao
            for (const AdjNode *p = g->adj_rev[u]; p != NULL; p = p->prox) {
                int v = p->destino;
                if (cores[v] == -1) {
                    cores[v] = 1 - cores[u];
                    fila[fim++] = v;
                } else if (cores[v] == cores[u]) {
                    return false;
                }
            }
        }
    }

    // Se conseguiu colorir todas as componentes sem conflito, o grafo e bipartido
    return true;
}
