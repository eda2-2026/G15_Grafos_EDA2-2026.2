/*
 * ============================================================================
 * Arquivo: grafo.c
 * Responsavel: Eduarda
 * Secao do PDF: 3.1 - Definicoes Basicas e Representacao (Lista de Adjacencia)
 *
 * Resumo do que tem que ter:
 * - Inicializar e liberar memoria do grafo (listas adj e adj_rev).
 * - Adicionar disciplinas (vertices) evitando codigos duplicados.
 * - Adicionar e remover pre-requisitos (arestas A -> B) atualizando tanto a
 *   lista principal (adj) quanto o grafo transposto (adj_rev) e os graus
 *   (grau_entrada e grau_saida), sem permitir auto-lacos nem duplicatas.
 * - Buscar disciplina por codigo, carregar uma grade de exemplo e imprimir
 *   a lista de adjacencia no terminal.
 * ============================================================================
 */

#include "grafo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool lista_contem(const AdjNode *lista, int destino) {
    for (const AdjNode *p = lista; p != NULL; p = p->prox) {
        if (p->destino == destino) {
            return true;
        }
    }
    return false;
}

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

static bool lista_remover(AdjNode **lista, int destino) {
    AdjNode *ant = NULL;
    AdjNode *atual = *lista;

    while (atual != NULL) {
        if (atual->destino == destino) {
            if (ant == NULL) {
                *lista = atual->prox;
            } else {
                ant->prox = atual->prox;
            }
            free(atual);
            return true;
        }
        ant = atual;
        atual = atual->prox;
    }
    return false;
}

static void lista_liberar(AdjNode **lista) {
    AdjNode *atual = *lista;
    while (atual != NULL) {
        AdjNode *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    *lista = NULL;
}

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

int grafo_adicionar_disciplina(Grafo *g, const char *codigo, const char *nome) {
    if (g == NULL || codigo == NULL || nome == NULL || codigo[0] == '\0' || nome[0] == '\0') {
        return -1;
    }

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

bool grafo_adicionar_prerequisito(Grafo *g, int origem, int destino) {
    if (g == NULL) return false;
    if (origem < 0 || origem >= g->num_vertices || destino < 0 || destino >= g->num_vertices) {
        return false;
    }
    if (!g->disciplinas[origem].ativo || !g->disciplinas[destino].ativo) {
        return false;
    }
    if (origem == destino) {
        return false; // Sem auto-lacos
    }
    if (lista_contem(g->adj[origem], destino)) {
        return false; // Evita aresta duplicada
    }

    if (!lista_inserir_inicio(&g->adj[origem], destino)) {
        return false;
    }
    if (!lista_inserir_inicio(&g->adj_rev[destino], origem)) {
        lista_remover(&g->adj[origem], destino);
        return false;
    }

    g->grau_saida[origem]++;
    g->grau_entrada[destino]++;
    return true;
}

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
