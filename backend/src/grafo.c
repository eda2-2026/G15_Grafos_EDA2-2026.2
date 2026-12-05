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

void grafo_init(Grafo *g) {
    // TODO (Eduarda): zerar num_vertices, listas adj/adj_rev e graus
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
    // TODO (Eduarda): percorrer e dar free() em todos os nos de adj e adj_rev
    (void)g;
}

int grafo_buscar_por_codigo(const Grafo *g, const char *codigo) {
    // TODO (Eduarda): buscar vertice pelo codigo e retornar indice (ou -1)
    (void)g;
    (void)codigo;
    return -1;
}

int grafo_adicionar_disciplina(Grafo *g, const char *codigo, const char *nome) {
    // TODO (Eduarda): cadastrar nova disciplina se nao existir e retornar id
    (void)g;
    (void)codigo;
    (void)nome;
    return -1;
}

bool grafo_adicionar_prerequisito(Grafo *g, int origem, int destino) {
    // TODO (Eduarda): inserir aresta origem -> destino em adj e adj_rev + atualizar graus
    (void)g;
    (void)origem;
    (void)destino;
    return false;
}

bool grafo_remover_prerequisito(Grafo *g, int origem, int destino) {
    // TODO (Eduarda): remover aresta de adj e adj_rev + atualizar graus
    (void)g;
    (void)origem;
    (void)destino;
    return false;
}

void grafo_carregar_exemplo(Grafo *g) {
    // TODO (Eduarda): popular grade exemplo (ALG1, MAT1, ED1, ED2, BD1, POO, ES1, IA, COMP)
    grafo_init(g);
}

void grafo_imprimir_lista_adj(const Grafo *g) {
    // TODO (Eduarda): exibir cada disciplina, graus (in/out) e seus vizinhos
    printf("Lista de adjacencia (%d vertices) - ainda nao implementada.\n", g->num_vertices);
}
