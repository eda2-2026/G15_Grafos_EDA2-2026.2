// Ponto de entrada do Planejador de Grade Curricular (CLI no terminal e servidor HTTP).

#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

#include "grafo.h"
#include "algoritmos.h"
#include "servidor.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void ler_linha(const char *prompt, char *dest, size_t max_len) {
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(dest, (int)max_len, stdin) == NULL) {
        dest[0] = '\0';
        return;
    }
    size_t len = strlen(dest);
    while (len > 0 && (dest[len - 1] == '\n' || dest[len - 1] == '\r')) {
        dest[--len] = '\0';
    }
}

static void normalizar_codigo(char *codigo) {
    for (size_t i = 0; codigo[i] != '\0'; i++) {
        codigo[i] = (char)toupper((unsigned char)codigo[i]);
    }
}

static int pedir_disciplina_por_codigo(const Grafo *g, const char *prompt) {
    char codigo[MAX_CODIGO];
    ler_linha(prompt, codigo, sizeof(codigo));
    normalizar_codigo(codigo);

    int id = grafo_buscar_por_codigo(g, codigo);
    if (id == -1) {
        printf("Disciplina '%s' nao encontrada.\n", codigo);
    }
    return id;
}

static void imprimir_lista_codigos(const Grafo *g, const int ids[], int tam) {
    if (tam <= 0) {
        printf("(nenhuma)\n");
        return;
    }
    for (int i = 0; i < tam; i++) {
        int id = ids[i];
        printf("%s", g->disciplinas[id].codigo);
        if (i + 1 < tam) printf(", ");
    }
    printf("\n");
}

static void cli_explorar_dfs(const Grafo *g) {
    int id = pedir_disciplina_por_codigo(g, "Codigo da disciplina (ex: ED1): ");
    if (id == -1) return;

    bool vis_pre[MAX_VERTICES];
    bool vis_des[MAX_VERTICES];
    int pre[MAX_VERTICES];
    int des[MAX_VERTICES];
    int tam_pre = 0;
    int tam_des = 0;

    dfs_prerequisitos(g, id, vis_pre, pre, &tam_pre);
    dfs_alcancaveis(g, id, vis_des, des, &tam_des);

    printf("\nDisciplina: %s - %s (in=%d, out=%d)\n",
           g->disciplinas[id].codigo,
           g->disciplinas[id].nome,
           g->grau_entrada[id],
           g->grau_saida[id]);
    printf("Pre-requisitos (DFS no transposto): ");
    imprimir_lista_codigos(g, pre, tam_pre);
    printf("Desbloqueia (DFS no grafo normal): ");
    imprimir_lista_codigos(g, des, tam_des);
}

static void cli_menor_caminho_bfs(const Grafo *g) {
    int orig = pedir_disciplina_por_codigo(g, "Codigo de origem (ex: ALG1): ");
    if (orig == -1) return;
    int dest = pedir_disciplina_por_codigo(g, "Codigo de destino (ex: IA): ");
    if (dest == -1) return;

    int caminho[MAX_VERTICES];
    int tam = 0;
    int dist = bfs_menor_caminho(g, orig, dest, caminho, &tam);

    if (dist < 0) {
        printf("\nNao existe caminho direcionado de %s ate %s.\n",
               g->disciplinas[orig].codigo, g->disciplinas[dest].codigo);
        return;
    }

    printf("\nMenor caminho (%d etapa(s)): ", dist);
    for (int i = 0; i < tam; i++) {
        printf("%s", g->disciplinas[caminho[i]].codigo);
        if (i + 1 < tam) printf(" -> ");
    }
    printf("\n");
}

static void cli_ordenacao_topologica(const Grafo *g) {
    bool tem_ciclo = grafo_detectar_ciclo(g);
    int ordem[MAX_VERTICES];
    int niveis[MAX_VERTICES];
    int tam = 0;
    bool eh_dag = grafo_ordenacao_topologica(g, ordem, &tam, niveis);

    if (tem_ciclo || !eh_dag) {
        printf("\nCiclo detectado! Nao e possivel gerar a ordenacao topologica por semestres.\n");
        return;
    }

    int max_sem = 0;
    for (int i = 0; i < g->num_vertices; i++) {
        if (g->disciplinas[i].ativo && niveis[i] > max_sem) {
            max_sem = niveis[i];
        }
    }

    printf("\nGrade valida (DAG) - %d semestre(s) minimo(s):\n", max_sem);
    for (int sem = 1; sem <= max_sem; sem++) {
        printf("  %do Semestre: ", sem);
        bool primeiro = true;
        for (int i = 0; i < tam; i++) {
            int id = ordem[i];
            if (niveis[id] == sem) {
                if (!primeiro) printf(", ");
                printf("%s (%s)", g->disciplinas[id].codigo, g->disciplinas[id].nome);
                primeiro = false;
            }
        }
        printf("\n");
    }
}

static void cli_componentes_conexas(const Grafo *g) {
    int comp[MAX_VERTICES];
    int total = bfs_componentes_conexas(g, comp);

    printf("\nComponentes conexas encontradas: %d\n", total);
    for (int c = 0; c < total; c++) {
        printf("  Grupo %d: ", c + 1);
        bool primeiro = true;
        for (int i = 0; i < g->num_vertices; i++) {
            if (g->disciplinas[i].ativo && comp[i] == c) {
                if (!primeiro) printf(", ");
                printf("%s", g->disciplinas[i].codigo);
                primeiro = false;
            }
        }
        printf("\n");
    }
}

static void cli_adicionar_disciplina(Grafo *g) {
    char codigo[MAX_CODIGO];
    char nome[MAX_NOME];
    ler_linha("Codigo da nova disciplina: ", codigo, sizeof(codigo));
    normalizar_codigo(codigo);
    ler_linha("Nome da disciplina: ", nome, sizeof(nome));

    if (codigo[0] == '\0' || nome[0] == '\0') {
        printf("Codigo e nome nao podem ficar vazios.\n");
        return;
    }

    int id = grafo_adicionar_disciplina(g, codigo, nome);
    if (id >= 0) {
        printf("Disciplina '%s' pronta com id %d.\n", codigo, id);
    } else {
        printf("Nao foi possivel cadastrar a disciplina (limite atingido ou dados invalidos).\n");
    }
}

static void cli_alterar_prerequisito(Grafo *g, bool adicionar) {
    int orig = pedir_disciplina_por_codigo(g, "Codigo do pre-requisito (A): ");
    if (orig == -1) return;
    int dest = pedir_disciplina_por_codigo(g, "Codigo da disciplina dependente (B): ");
    if (dest == -1) return;

    bool ok = adicionar
        ? grafo_adicionar_prerequisito(g, orig, dest)
        : grafo_remover_prerequisito(g, orig, dest);

    if (ok) {
        printf("Pre-requisito %s -> %s %s com sucesso.\n",
               g->disciplinas[orig].codigo,
               g->disciplinas[dest].codigo,
               adicionar ? "adicionado" : "removido");
    } else {
        printf("Nao foi possivel %s o pre-requisito.\n",
               adicionar ? "adicionar" : "remover");
    }
}

static void imprimir_menu(void) {
    printf("\n=== Planejador de Grade Curricular (CLI) ===\n");
    printf("1. Mostrar lista de adjacencia e graus\n");
    printf("2. Explorar disciplina (DFS: pre-requisitos e desbloqueios)\n");
    printf("3. Menor caminho em etapas entre disciplinas (BFS)\n");
    printf("4. Ordenacao topologica por semestres e deteccao de ciclo\n");
    printf("5. Listar componentes conexas (BFS)\n");
    printf("6. Adicionar disciplina\n");
    printf("7. Adicionar pre-requisito (A -> B)\n");
    printf("8. Remover pre-requisito (A -> B)\n");
    printf("9. Restaurar grade de exemplo\n");
    printf("10. Iniciar servidor HTTP na porta 8080\n");
    printf("0. Sair\n");
}

static void executar_cli(Grafo *g, int porta) {
    char entrada[32];
    int opcao = -1;

    while (1) {
        imprimir_menu();
        ler_linha("Escolha uma opcao: ", entrada, sizeof(entrada));
        if (sscanf(entrada, "%d", &opcao) != 1) {
            printf("Opcao invalida.\n");
            continue;
        }

        switch (opcao) {
            case 1:  grafo_imprimir_lista_adj(g); break;
            case 2:  cli_explorar_dfs(g); break;
            case 3:  cli_menor_caminho_bfs(g); break;
            case 4:  cli_ordenacao_topologica(g); break;
            case 5:  cli_componentes_conexas(g); break;
            case 6:  cli_adicionar_disciplina(g); break;
            case 7:  cli_alterar_prerequisito(g, true); break;
            case 8:  cli_alterar_prerequisito(g, false); break;
            case 9:
                grafo_carregar_exemplo(g);
                printf("Grade de exemplo restaurada.\n");
                break;
            case 10:
                executar_servidor(g, porta);
                break;
            case 0:
                printf("Encerrando...\n");
                return;
            default:
                printf("Opcao invalida.\n");
                break;
        }
    }
}

int main(int argc, char *argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    Grafo g;
    grafo_init(&g);
    grafo_carregar_exemplo(&g);

    int porta = 8080;
    bool modo_servidor = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--server") == 0) {
            modo_servidor = true;
        } else if ((strcmp(argv[i], "--port") == 0 || strcmp(argv[i], "--porta") == 0) && i + 1 < argc) {
            int p = atoi(argv[++i]);
            if (p > 0 && p <= 65535) porta = p;
        }
    }

    if (modo_servidor) {
        executar_servidor(&g, porta);
    } else {
        executar_cli(&g, porta);
    }

    grafo_liberar(&g);
    return 0;
}
