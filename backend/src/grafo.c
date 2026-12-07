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
        g->disciplinas[i].semestre = 1;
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
    g->disciplinas[id].semestre = 1;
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

// Funcao auxiliar para cadastrar disciplina com o semestre recomendado do fluxograma
static int adicionar_com_semestre(Grafo *g, const char *codigo, const char *nome, int semestre) {
    int id = grafo_adicionar_disciplina(g, codigo, nome);
    if (id >= 0 && semestre > 0) {
        g->disciplinas[id].semestre = semestre;
    }
    return id;
}

// Monta a grade curricular de Engenharia de Software (41 disciplinas obrigatorias e 33 pre-requisitos)
void grafo_carregar_exemplo(Grafo *g) {
    if (g == NULL) return;

    grafo_liberar(g);
    grafo_init(g);

    // 1o semestre
    int mat0025 = adicionar_com_semestre(g, "MAT0025", "Cálculo 1", 1);
    (void)adicionar_com_semestre(g, "FG0161", "Engenharia e Ambiente", 1);
    (void)adicionar_com_semestre(g, "FGA0166", "Desenho Industrial Assistido por Computador", 1);
    (void)adicionar_com_semestre(g, "FGA0163", "Introdução à Engenharia", 1);
    int cic0004 = adicionar_com_semestre(g, "CIC0004", "Algoritmo e Programação de Computadores", 1);

    // 2o semestre
    int mat0026 = adicionar_com_semestre(g, "MAT0026", "Cálculo 2", 2);
    int mat0031 = adicionar_com_semestre(g, "MAT0031", "Introdução à Álgebra Linear", 2);
    int fga0157 = adicionar_com_semestre(g, "FGA0157", "Probabilidade e Estatística Aplicada à Engenharia", 2);
    (void)adicionar_com_semestre(g, "IFD0171", "Física 1", 2);
    (void)adicionar_com_semestre(g, "IFD0173", "Física 1 Experimental", 2);

    // 3o semestre
    int fga0133 = adicionar_com_semestre(g, "FGA0133", "Engenharia Econômica", 3);
    int fga0160 = adicionar_com_semestre(g, "FGA0160", "Métodos Numéricos para Engenharia", 3);
    int fga0158 = adicionar_com_semestre(g, "FGA0158", "Orientação a Objetos", 3);
    (void)adicionar_com_semestre(g, "FGA0164", "Humanidades e Cidadania", 3);
    int fga0071 = adicionar_com_semestre(g, "FGA0071", "Prática de Eletrônica Digital 1", 3);
    int fga0073 = adicionar_com_semestre(g, "FGA0073", "Teoria de Eletrônica Digital 1", 3);
    int fga0085 = adicionar_com_semestre(g, "FGA0085", "Matemática Discreta 1", 3);

    // 4o semestre
    int fga0108 = adicionar_com_semestre(g, "FGA0108", "Matemática Discreta 2", 4);
    int fga0146 = adicionar_com_semestre(g, "FGA0146", "Estrutura de Dados 1", 4);
    int fga0142 = adicionar_com_semestre(g, "FGA0142", "Fundamentos de Arquitetura de Computadores", 4);
    int fga0184 = adicionar_com_semestre(g, "FGA0184", "Gestão da Produção e Qualidade", 4);
    int fga0150 = adicionar_com_semestre(g, "FGA0150", "Projeto Integrador de Engenharia 1", 4);
    int fga0138 = adicionar_com_semestre(g, "FGA0138", "Métodos de Desenvolvimento de Software", 4);

    // 5o semestre
    int fga0172 = adicionar_com_semestre(g, "FGA0172", "Requisitos de Software", 5);
    int fga0137 = adicionar_com_semestre(g, "FGA0137", "Sistemas de Banco de Dados 1", 5);
    int fga0003 = adicionar_com_semestre(g, "FGA0003", "Compiladores 1", 5);
    int fga0030 = adicionar_com_semestre(g, "FGA0030", "Estruturas de Dados 2", 5);
    int fga0173 = adicionar_com_semestre(g, "FGA0173", "Interação Humano Computador", 5);
    int fga0170 = adicionar_com_semestre(g, "FGA0170", "Fundamentos de Sistemas Operacionais", 5);

    // 6o semestre
    int fga0208 = adicionar_com_semestre(g, "FGA0208", "Arquitetura e Desenho de Software", 6);
    int fga0238 = adicionar_com_semestre(g, "FGA0238", "Testes de Software", 6);
    int fga0060 = adicionar_com_semestre(g, "FGA0060", "Sistemas de Banco de Dados 2", 6);
    int fga0211 = adicionar_com_semestre(g, "FGA0211", "Fundamentos de Redes de Computadores", 6);
    int fga0278 = adicionar_com_semestre(g, "FGA0278", "Qualidade de Software 1", 6);

    // 7o semestre
    int fga0109 = adicionar_com_semestre(g, "FGA0109", "Fundamentos de Sistemas Embarcados", 7);
    int fga0210 = adicionar_com_semestre(g, "FGA0210", "Paradigmas de Programação", 7);
    int fga0244 = adicionar_com_semestre(g, "FGA0244", "Programação para Sistemas Paralelos e Distribuídos", 7);
    int fga0242 = adicionar_com_semestre(g, "FGA0242", "Técnicas de Programação em Plataformas Emergentes", 7);

    // 8o semestre
    int fga0206 = adicionar_com_semestre(g, "FGA0206", "Engenharia de Produto de Software", 8);
    int fga0240 = adicionar_com_semestre(g, "FGA0240", "Gerência de Configuração e Evolução de Software", 8);
    int fga0250 = adicionar_com_semestre(g, "FGA0250", "Projeto Integrador de Engenharia 2", 8);

    // Pre-requisitos (origem -> destino)
    grafo_adicionar_prerequisito(g, mat0025, mat0026);
    grafo_adicionar_prerequisito(g, mat0025, fga0157);
    grafo_adicionar_prerequisito(g, mat0026, fga0160);
    grafo_adicionar_prerequisito(g, cic0004, fga0158);
    grafo_adicionar_prerequisito(g, mat0031, fga0071);
    grafo_adicionar_prerequisito(g, mat0031, fga0073);
    grafo_adicionar_prerequisito(g, fga0085, fga0108);
    grafo_adicionar_prerequisito(g, cic0004, fga0146);
    grafo_adicionar_prerequisito(g, fga0073, fga0142);
    grafo_adicionar_prerequisito(g, fga0071, fga0142);
    grafo_adicionar_prerequisito(g, fga0133, fga0184);
    grafo_adicionar_prerequisito(g, fga0158, fga0138);
    grafo_adicionar_prerequisito(g, fga0138, fga0172);
    grafo_adicionar_prerequisito(g, fga0108, fga0137);
    grafo_adicionar_prerequisito(g, fga0146, fga0003);
    grafo_adicionar_prerequisito(g, fga0146, fga0030);
    grafo_adicionar_prerequisito(g, fga0138, fga0173);
    grafo_adicionar_prerequisito(g, fga0142, fga0170);
    grafo_adicionar_prerequisito(g, fga0172, fga0208);
    grafo_adicionar_prerequisito(g, fga0138, fga0238);
    grafo_adicionar_prerequisito(g, fga0137, fga0060);
    grafo_adicionar_prerequisito(g, fga0170, fga0211);
    grafo_adicionar_prerequisito(g, fga0184, fga0278);
    grafo_adicionar_prerequisito(g, fga0173, fga0278);
    grafo_adicionar_prerequisito(g, fga0170, fga0109);
    grafo_adicionar_prerequisito(g, fga0158, fga0210);
    grafo_adicionar_prerequisito(g, fga0003, fga0210);
    grafo_adicionar_prerequisito(g, fga0211, fga0244);
    grafo_adicionar_prerequisito(g, fga0238, fga0242);
    grafo_adicionar_prerequisito(g, fga0208, fga0242);
    grafo_adicionar_prerequisito(g, fga0242, fga0206);
    grafo_adicionar_prerequisito(g, fga0238, fga0240);
    grafo_adicionar_prerequisito(g, fga0150, fga0250);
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
