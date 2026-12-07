/*
 * ============================================================================
 * Arquivo: grafo.h
 * Responsavel: Contrato compartilhado (Eduarda & Pedro Lucas / Pwdrinho)
 *
 * Resumo do que deve conter:
 * - Definicao das structs principais: AdjNode, Disciplina e Grafo.
 * - Representacao por Lista de Adjacencia (adj) e Grafo Transposto (adj_rev),
 *   alem dos vetores de grau de entrada e grau de saida (Secao 3.1).
 * - Assinaturas das funcoes basicas de inicializacao, insercao, remocao,
 *   busca, carga de exemplo e liberacao de memoria (implementadas em grafo.c).
 * ============================================================================
 */

#ifndef GRAFO_H
#define GRAFO_H

#include <stdbool.h>

#define MAX_VERTICES 64
#define MAX_CODIGO 16
#define MAX_NOME 64

typedef struct AdjNode {
    int destino;
    struct AdjNode *prox;
} AdjNode;

typedef struct {
    char codigo[MAX_CODIGO];
    char nome[MAX_NOME];
    int semestre;
    bool ativo;
} Disciplina;

typedef struct {
    int num_vertices;
    Disciplina disciplinas[MAX_VERTICES];
    AdjNode *adj[MAX_VERTICES];       // A -> B (A eh pre-requisito de B)
    AdjNode *adj_rev[MAX_VERTICES];   // B -> A (grafo transposto)
    int grau_entrada[MAX_VERTICES];
    int grau_saida[MAX_VERTICES];
} Grafo;

void grafo_init(Grafo *g);
void grafo_liberar(Grafo *g);
int  grafo_adicionar_disciplina(Grafo *g, const char *codigo, const char *nome);
bool grafo_adicionar_prerequisito(Grafo *g, int origem, int destino);
bool grafo_remover_prerequisito(Grafo *g, int origem, int destino);
int  grafo_buscar_por_codigo(const Grafo *g, const char *codigo);
void grafo_carregar_exemplo(Grafo *g);
void grafo_imprimir_lista_adj(const Grafo *g);

#endif
