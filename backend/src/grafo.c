// Representacao do grafo direcionado por lista de adjacencia (Secao 3.1).
// Cada disciplina e um vertice e cada pre-requisito A -> B e uma aresta direcionada.
// Alem da lista normal (adj), guardamos o grafo transposto (adj_rev) para achar
// os pre-requisitos de uma materia sem precisar varrer o grafo inteiro.

#include "grafo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Verifica se um destino ja esta na lista encadeada de vizinhos (usado para evitar aresta duplicada)
static bool lista_contem(const AdjNode *lista, int destino) {
    for (const AdjNode *p = lista; p != NULL; p = p->prox) {
        if (p->destino == destino) {
            return true;
        }
    }
    return false;
}

// Insere no comeco da lista encadeada em O(1), ja que a ordem dos vizinhos nao importa
static bool lista_inserir_inicio(AdjNode **lista, int destino) {
    AdjNode *novo = (AdjNode *)malloc(sizeof(AdjNode));
    if (novo == NULL) {
        return false;
    }
    novo->destino = destino;
    novo->prox = *lista;
    *lista = novo;
    return true;
}

// Remove um vizinho especifico da lista encadeada e libera a memoria do no
static bool lista_remover(AdjNode **lista, int destino) {
    AdjNode *ant = NULL;
    AdjNode *atual = *lista;

    while (atual != NULL) {
        if (atual->destino == destino) {
            if (ant == NULL) {
                *lista = atual->prox; // Era o primeiro no da lista
            } else {
                ant->prox = atual->prox; // Pula o no removido
            }
            free(atual);
            return true;
        }
        ant = atual;
        atual = atual->prox;
    }
    return false;
}

// Percorre a lista liberando todos os nos alocados com malloc para evitar vazamento de memoria
static void lista_liberar(AdjNode **lista) {
    AdjNode *atual = *lista;
    while (atual != NULL) {
        AdjNode *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    *lista = NULL;
}

// Inicializa o grafo vazio.
// Escolhemos lista de adjacencia porque ocupa O(V + E), bem menor que matriz O(V^2) em grades esparsas.
void grafo_init(Grafo *g) {
    if (g == NULL) return;

    g->num_vertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->disciplinas[i].ativo = false;
        g->disciplinas[i].codigo[0] = '\0';
        g->disciplinas[i].nome[0] = '\0';
        g->adj[i] = NULL;
        g->adj_rev[i] = NULL;
        g->grau_entrada[i] = 0;
        g->grau_saida[i] = 0;
    }
}

// Libera todas as listas de adjacencia (normal e transposta) e zera o grafo
void grafo_liberar(Grafo *g) {
    if (g == NULL) return;

    for (int i = 0; i < MAX_VERTICES; i++) {
        lista_liberar(&g->adj[i]);
        lista_liberar(&g->adj_rev[i]);
        g->disciplinas[i].ativo = false;
        g->disciplinas[i].codigo[0] = '\0';
        g->disciplinas[i].nome[0] = '\0';
        g->grau_entrada[i] = 0;
        g->grau_saida[i] = 0;
    }
    g->num_vertices = 0;
}

// Procura o indice (id) de uma disciplina pelo codigo (ex: "ED1"). Retorna -1 se nao achar.
int grafo_buscar_por_codigo(const Grafo *g, const char *codigo) {
    if (g == NULL || codigo == NULL || codigo[0] == '\0') {
        return -1;
    }

    for (int i = 0; i < g->num_vertices; i++) {
        if (g->disciplinas[i].ativo && strcmp(g->disciplinas[i].codigo, codigo) == 0) {
            return i;
        }
    }
    return -1;
}

// Cadastra um novo vertice (disciplina) no grafo e devolve o id dele
int grafo_adicionar_disciplina(Grafo *g, const char *codigo, const char *nome) {
    if (g == NULL || codigo == NULL || nome == NULL || codigo[0] == '\0' || nome[0] == '\0') {
        return -1;
    }

    // Se o codigo ja existe, nao duplica: apenas retorna o id ja cadastrado
    int existente = grafo_buscar_por_codigo(g, codigo);
    if (existente != -1) {
        return existente;
    }

    if (g->num_vertices >= MAX_VERTICES) {
        return -1;
    }

    int id = g->num_vertices++;
    strncpy(g->disciplinas[id].codigo, codigo, MAX_CODIGO - 1);
    g->disciplinas[id].codigo[MAX_CODIGO - 1] = '\0';
    strncpy(g->disciplinas[id].nome, nome, MAX_NOME - 1);
    g->disciplinas[id].nome[MAX_NOME - 1] = '\0';
    g->disciplinas[id].ativo = true;

    return id;
}

// Insere a aresta direcionada origem -> destino ("origem e pre-requisito de destino").
// Mantem o grafo simples (sem auto-laco nem aresta duplicada) e atualiza os graus de entrada e saida.
bool grafo_adicionar_prerequisito(Grafo *g, int origem, int destino) {
    if (g == NULL) return false;
    if (origem < 0 || origem >= g->num_vertices || destino < 0 || destino >= g->num_vertices) {
        return false;
    }
    if (!g->disciplinas[origem].ativo || !g->disciplinas[destino].ativo) {
        return false;
    }
    if (origem == destino) {
        return false; // Uma materia nao pode ser pre-requisito dela mesma
    }
    if (lista_contem(g->adj[origem], destino)) {
        return false; // Aresta ja cadastrada
    }

    // Insere no grafo normal (origem -> destino)
    if (!lista_inserir_inicio(&g->adj[origem], destino)) {
        return false;
    }
    // Insere tambem no grafo transposto (destino -> origem) para consultas reversas
    if (!lista_inserir_inicio(&g->adj_rev[destino], origem)) {
        lista_remover(&g->adj[origem], destino); // Desfaz se faltar memoria
        return false;
    }

    // Grau de saida = quantas materias a origem libera; grau de entrada = quantos pre-requisitos o destino tem
    g->grau_saida[origem]++;
    g->grau_entrada[destino]++;
    return true;
}

// Remove a aresta origem -> destino das duas listas (adj e adj_rev) e decrementa os graus
bool grafo_remover_prerequisito(Grafo *g, int origem, int destino) {
    if (g == NULL) return false;
    if (origem < 0 || origem >= g->num_vertices || destino < 0 || destino >= g->num_vertices) {
        return false;
    }

    if (!lista_remover(&g->adj[origem], destino)) {
        return false;
    }

    lista_remover(&g->adj_rev[destino], origem);
    if (g->grau_saida[origem] > 0) g->grau_saida[origem]--;
    if (g->grau_entrada[destino] > 0) g->grau_entrada[destino]--;
    return true;
}

// Monta a grade curricular padrao usada na demonstracao (9 disciplinas e 10 pre-requisitos)
void grafo_carregar_exemplo(Grafo *g) {
    if (g == NULL) return;

    grafo_liberar(g);
    grafo_init(g);

    int alg1 = grafo_adicionar_disciplina(g, "ALG1", "Algoritmos");
    int mat1 = grafo_adicionar_disciplina(g, "MAT1", "Mat. Discreta");
    int ed1  = grafo_adicionar_disciplina(g, "ED1",  "Est. de Dados I");
    int ed2  = grafo_adicionar_disciplina(g, "ED2",  "Est. de Dados II");
    int bd1  = grafo_adicionar_disciplina(g, "BD1",  "Banco de Dados");
    int poo  = grafo_adicionar_disciplina(g, "POO",  "Orient. a Objetos");
    int es1  = grafo_adicionar_disciplina(g, "ES1",  "Eng. de Software");
    int ia   = grafo_adicionar_disciplina(g, "IA",   "Inteligencia Art.");
    int comp = grafo_adicionar_disciplina(g, "COMP", "Compiladores");

    grafo_adicionar_prerequisito(g, alg1, ed1);
    grafo_adicionar_prerequisito(g, alg1, poo);
    grafo_adicionar_prerequisito(g, mat1, ed1);
    grafo_adicionar_prerequisito(g, ed1,  ed2);
    grafo_adicionar_prerequisito(g, ed1,  bd1);
    grafo_adicionar_prerequisito(g, poo,  es1);
    grafo_adicionar_prerequisito(g, bd1,  es1);
    grafo_adicionar_prerequisito(g, ed2,  ia);
    grafo_adicionar_prerequisito(g, ed2,  comp);
    grafo_adicionar_prerequisito(g, mat1, ia);
}

// Mostra no terminal cada disciplina, seus graus (entrada/saida) e quais materias ela libera
void grafo_imprimir_lista_adj(const Grafo *g) {
    if (g == NULL) return;

    printf("=== Lista de Adjacencia (%d disciplinas) ===\n", g->num_vertices);
    for (int i = 0; i < g->num_vertices; i++) {
        if (!g->disciplinas[i].ativo) continue;

        printf("[%d] %-5s (%-18s) | in=%d out=%d | libera: ",
               i,
               g->disciplinas[i].codigo,
               g->disciplinas[i].nome,
               g->grau_entrada[i],
               g->grau_saida[i]);

        if (g->adj[i] == NULL) {
            printf("(nenhuma)");
        } else {
            for (const AdjNode *p = g->adj[i]; p != NULL; p = p->prox) {
                printf("%s", g->disciplinas[p->destino].codigo);
                if (p->prox != NULL) printf(" -> ");
            }
        }
        printf("\n");
    }
}
