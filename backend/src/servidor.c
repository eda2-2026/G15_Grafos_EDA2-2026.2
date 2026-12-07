// Micro-servidor HTTP em C (compativel com POSIX e Windows/Winsock2) na porta 8080.
// Expoe as rotas JSON com cabecalhos CORS para conectar o backend em C ao frontend Web.

#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <winsock2.h>
  #include <ws2tcpip.h>
  typedef SOCKET socket_t;
  typedef int socklen_compat_t;
  #define SOCKET_INVALID INVALID_SOCKET
  #define fechar_socket(s) closesocket(s)
#else
  #include <sys/types.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  typedef int socket_t;
  typedef socklen_t socklen_compat_t;
  #define SOCKET_INVALID (-1)
  #define fechar_socket(s) close(s)
#endif

#include "servidor.h"
#include "algoritmos.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_BUF_REQ 16384

// Buffer dinamico simples para montar respostas JSON sem risco de truncamento.
typedef struct {
    char *dados;
    size_t len;
    size_t cap;
} BufferJson;

static bool jbuf_init(BufferJson *b, size_t cap_inicial) {
    b->dados = (char *)malloc(cap_inicial);
    if (b->dados == NULL) {
        b->len = 0;
        b->cap = 0;
        return false;
    }
    b->dados[0] = '\0';
    b->len = 0;
    b->cap = cap_inicial;
    return true;
}

static void jbuf_free(BufferJson *b) {
    free(b->dados);
    b->dados = NULL;
    b->len = 0;
    b->cap = 0;
}

static bool jbuf_garantir(BufferJson *b, size_t extra) {
    if (b->dados == NULL) return false;
    size_t necessario = b->len + extra + 1;
    if (necessario <= b->cap) return true;

    size_t nova_cap = b->cap;
    while (nova_cap < necessario) {
        nova_cap *= 2;
    }
    char *novo = (char *)realloc(b->dados, nova_cap);
    if (novo == NULL) return false;
    b->dados = novo;
    b->cap = nova_cap;
    return true;
}

static void jbuf_append_n(BufferJson *b, const char *s, size_t n) {
    if (!jbuf_garantir(b, n)) return;
    memcpy(b->dados + b->len, s, n);
    b->len += n;
    b->dados[b->len] = '\0';
}

static void jbuf_append(BufferJson *b, const char *s) {
    jbuf_append_n(b, s, strlen(s));
}

static void jbuf_appendf(BufferJson *b, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int qtd = vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    if (qtd < 0 || !jbuf_garantir(b, (size_t)qtd)) return;

    va_start(args, fmt);
    vsnprintf(b->dados + b->len, b->cap - b->len, fmt, args);
    va_end(args);
    b->len += (size_t)qtd;
}

// Serializa uma string escapando aspas, barras e controles, preservando UTF-8.
static void jbuf_append_json_str(BufferJson *b, const char *s) {
    jbuf_append_n(b, "\"", 1);
    for (const unsigned char *p = (const unsigned char *)s; *p != '\0'; p++) {
        switch (*p) {
            case '\"': jbuf_append(b, "\\\""); break;
            case '\\': jbuf_append(b, "\\\\"); break;
            case '\n': jbuf_append(b, "\\n");  break;
            case '\r': jbuf_append(b, "\\r");  break;
            case '\t': jbuf_append(b, "\\t");  break;
            default:
                if (*p < 0x20) {
                    jbuf_appendf(b, "\\u%04x", (unsigned int)*p);
                } else {
                    jbuf_append_n(b, (const char *)p, 1);
                }
                break;
        }
    }
    jbuf_append_n(b, "\"", 1);
}

static void jbuf_append_int_array(BufferJson *b, const int arr[], int n) {
    jbuf_append_n(b, "[", 1);
    for (int i = 0; i < n; i++) {
        if (i > 0) jbuf_append_n(b, ",", 1);
        jbuf_appendf(b, "%d", arr[i]);
    }
    jbuf_append_n(b, "]", 1);
}

static int comparar_sem_case_n(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];
        int diff = tolower(ca) - tolower(cb);
        if (diff != 0 || ca == '\0') return diff;
    }
    return 0;
}

// Procura o valor de Content-Length no cabecalho HTTP sem depender de extensoes POSIX.
static int extrair_content_length(const char *cabecalho, size_t tam_cabecalho) {
    const char *chave = "Content-Length:";
    size_t tam_chave = strlen(chave);

    for (size_t i = 0; i + tam_chave <= tam_cabecalho; i++) {
        if ((i == 0 || cabecalho[i - 1] == '\n') &&
            comparar_sem_case_n(cabecalho + i, chave, tam_chave) == 0) {
            const char *p = cabecalho + i + tam_chave;
            while (*p == ' ' || *p == '\t') p++;
            long val = strtol(p, NULL, 10);
            return (val > 0) ? (int)val : 0;
        }
    }
    return 0;
}

static const char *encontrar_fim_cabecalho(const char *buf, size_t len) {
    for (size_t i = 0; i + 3 < len; i++) {
        if (buf[i] == '\r' && buf[i + 1] == '\n' && buf[i + 2] == '\r' && buf[i + 3] == '\n') {
            return buf + i + 4;
        }
    }
    for (size_t i = 0; i + 1 < len; i++) {
        if (buf[i] == '\n' && buf[i + 1] == '\n') {
            return buf + i + 2;
        }
    }
    return NULL;
}

static int hex_valor(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static void url_decodificar(const char *src, char *dest, size_t max_len) {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0' && j + 1 < max_len; i++) {
        if (src[i] == '+') {
            dest[j++] = ' ';
        } else if (src[i] == '%' && isxdigit((unsigned char)src[i + 1]) && isxdigit((unsigned char)src[i + 2])) {
            int hi = hex_valor(src[i + 1]);
            int lo = hex_valor(src[i + 2]);
            dest[j++] = (char)((hi << 4) | lo);
            i += 2;
        } else {
            dest[j++] = src[i];
        }
    }
    dest[j] = '\0';
}

// Extrai um parametro da query string (ex: "origem=0&destino=3").
static bool obter_parametro_query(const char *query, const char *nome, char *dest, size_t max_len) {
    if (query == NULL || nome == NULL || dest == NULL || max_len == 0) return false;
    size_t tam_nome = strlen(nome);
    const char *p = query;

    while (*p != '\0') {
        const char *amp = strchr(p, '&');
        size_t seg_len = (amp != NULL) ? (size_t)(amp - p) : strlen(p);

        if (seg_len > tam_nome && strncmp(p, nome, tam_nome) == 0 && p[tam_nome] == '=') {
            char bruto[256];
            size_t val_len = seg_len - tam_nome - 1;
            if (val_len >= sizeof(bruto)) val_len = sizeof(bruto) - 1;
            memcpy(bruto, p + tam_nome + 1, val_len);
            bruto[val_len] = '\0';
            url_decodificar(bruto, dest, max_len);
            return true;
        }

        if (amp == NULL) break;
        p = amp + 1;
    }
    return false;
}

// Aceita tanto ID numerico ("0") quanto codigo da disciplina ("ALG1").
static int resolver_vertice(const Grafo *g, const char *valor) {
    if (g == NULL || valor == NULL || valor[0] == '\0') return -1;

    bool eh_numero = true;
    for (size_t i = 0; valor[i] != '\0'; i++) {
        if (!isdigit((unsigned char)valor[i])) {
            eh_numero = false;
            break;
        }
    }

    if (eh_numero) {
        long id = strtol(valor, NULL, 10);
        if (id >= 0 && id < g->num_vertices && g->disciplinas[id].ativo) {
            return (int)id;
        }
        return -1;
    }

    return grafo_buscar_por_codigo(g, valor);
}

// Avanca ate o inicio do valor de uma chave JSON ("chave": ...).
static const char *json_encontrar_valor(const char *json, const char *chave) {
    if (json == NULL || chave == NULL) return NULL;

    char padrao[64];
    snprintf(padrao, sizeof(padrao), "\"%s\"", chave);
    size_t tam_padrao = strlen(padrao);

    const char *p = json;
    while ((p = strstr(p, padrao)) != NULL) {
        const char *q = p + tam_padrao;
        while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++;
        if (*q == ':') {
            q++;
            while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++;
            return q;
        }
        p += tam_padrao;
    }
    return NULL;
}

static bool json_extrair_string(const char *json, const char *chave, char *dest, size_t max_len) {
    if (dest == NULL || max_len == 0) return false;
    const char *v = json_encontrar_valor(json, chave);
    if (v == NULL || *v != '\"') return false;
    v++;

    size_t i = 0;
    while (*v != '\0' && *v != '\"' && i + 1 < max_len) {
        if (*v == '\\' && v[1] != '\0') {
            v++;
            switch (*v) {
                case 'n': dest[i++] = '\n'; break;
                case 'r': dest[i++] = '\r'; break;
                case 't': dest[i++] = '\t'; break;
                default:  dest[i++] = *v;   break;
            }
        } else {
            dest[i++] = *v;
        }
        v++;
    }
    dest[i] = '\0';
    return (*v == '\"');
}

static bool json_extrair_vertice(const Grafo *g, const char *json, const char *chave, int *id_out) {
    const char *v = json_encontrar_valor(json, chave);
    if (v == NULL) return false;

    if (*v == '\"') {
        char texto[MAX_CODIGO];
        if (!json_extrair_string(json, chave, texto, sizeof(texto))) return false;
        *id_out = resolver_vertice(g, texto);
        return (*id_out != -1);
    }

    if (isdigit((unsigned char)*v)) {
        long id = strtol(v, NULL, 10);
        if (id >= 0 && id < g->num_vertices && g->disciplinas[id].ativo) {
            *id_out = (int)id;
            return true;
        }
    }
    return false;
}

static bool enviar_tudo(socket_t sock, const char *dados, size_t len) {
    size_t enviado = 0;
    while (enviado < len) {
        int n = send(sock, dados + enviado, (int)(len - enviado), 0);
        if (n <= 0) return false;
        enviado += (size_t)n;
    }
    return true;
}

static void enviar_resposta_http(socket_t sock, int status, const char *status_texto, const char *corpo_json) {
    const char *corpo = (corpo_json != NULL) ? corpo_json : "";
    unsigned long tam_corpo = (unsigned long)strlen(corpo);

    char cabecalho[512];
    int tam_cab = snprintf(
        cabecalho,
        sizeof(cabecalho),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: application/json; charset=utf-8\r\n"
        "Content-Length: %lu\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Access-Control-Allow-Private-Network: true\r\n"
        "Connection: close\r\n"
        "\r\n",
        status,
        status_texto,
        tam_corpo
    );

    if (tam_cab > 0) {
        enviar_tudo(sock, cabecalho, (size_t)tam_cab);
    }
    if (tam_corpo > 0) {
        enviar_tudo(sock, corpo, (size_t)tam_corpo);
    }
}

// Monta o JSON completo de GET /api/estado com grafo, ordem topologica e conexidade.
static void responder_estado(socket_t sock, const Grafo *g) {
    int ordem[MAX_VERTICES];
    int tam_topo = 0;
    int niveis[MAX_VERTICES];
    int niveis_min[MAX_VERTICES];
    int comp[MAX_VERTICES];

    bool tem_ciclo = grafo_detectar_ciclo(g);
    bool topo_ok = grafo_ordenacao_topologica(g, ordem, &tam_topo, niveis);
    grafo_ordenacao_topologica_minima(g, NULL, NULL, niveis_min);
    bool eh_dag = (!tem_ciclo && topo_ok);
    int num_comp = bfs_componentes_conexas(g, comp);

    BufferJson b;
    if (!jbuf_init(&b, 8192)) {
        enviar_resposta_http(sock, 500, "Internal Server Error", "{\"erro\":\"Sem memoria\"}");
        return;
    }

    jbuf_append(&b, "{\"vertices\":[");
    bool primeiro = true;
    for (int i = 0; i < g->num_vertices; i++) {
        if (!g->disciplinas[i].ativo) continue;
        if (!primeiro) jbuf_append(&b, ",");
        primeiro = false;
        jbuf_appendf(&b, "{\"id\":%d,\"codigo\":", i);
        jbuf_append_json_str(&b, g->disciplinas[i].codigo);
        jbuf_append(&b, ",\"nome\":");
        jbuf_append_json_str(&b, g->disciplinas[i].nome);
        jbuf_appendf(&b, ",\"semestre\":%d}", g->disciplinas[i].semestre);
    }

    jbuf_append(&b, "],\"arestas\":[");
    primeiro = true;
    for (int u = 0; u < g->num_vertices; u++) {
        if (!g->disciplinas[u].ativo) continue;
        for (const AdjNode *p = g->adj[u]; p != NULL; p = p->prox) {
            if (!primeiro) jbuf_append(&b, ",");
            primeiro = false;
            jbuf_appendf(&b, "{\"origem\":%d,\"destino\":%d}", u, p->destino);
        }
    }

    jbuf_appendf(&b, "],\"eh_dag\":%s,\"tem_ciclo\":%s,\"topologica\":",
                 eh_dag ? "true" : "false",
                 tem_ciclo ? "true" : "false");
    jbuf_append_int_array(&b, ordem, tam_topo);
    jbuf_append(&b, ",\"niveis\":");
    jbuf_append_int_array(&b, niveis, g->num_vertices);
    jbuf_append(&b, ",\"niveis_min\":");
    jbuf_append_int_array(&b, niveis_min, g->num_vertices);
    jbuf_appendf(&b, ",\"componentes_conexas\":%d}", num_comp);

    enviar_resposta_http(sock, 200, "OK", b.dados);
    jbuf_free(&b);
}

static void responder_bfs(socket_t sock, const Grafo *g, const char *query) {
    char arg_orig[MAX_CODIGO];
    char arg_dest[MAX_CODIGO];

    if (!obter_parametro_query(query, "origem", arg_orig, sizeof(arg_orig)) ||
        !obter_parametro_query(query, "destino", arg_dest, sizeof(arg_dest))) {
        enviar_resposta_http(sock, 400, "Bad Request", "{\"erro\":\"Informe origem e destino\"}");
        return;
    }

    int orig = resolver_vertice(g, arg_orig);
    int dest = resolver_vertice(g, arg_dest);
    if (orig == -1 || dest == -1) {
        enviar_resposta_http(sock, 404, "Not Found", "{\"erro\":\"Disciplina nao encontrada\"}");
        return;
    }

    int caminho[MAX_VERTICES];
    int tam_caminho = 0;
    int dist = bfs_menor_caminho(g, orig, dest, caminho, &tam_caminho);

    BufferJson b;
    if (!jbuf_init(&b, 1024)) {
        enviar_resposta_http(sock, 500, "Internal Server Error", "{\"erro\":\"Sem memoria\"}");
        return;
    }

    jbuf_appendf(&b, "{\"origem\":%d,\"destino\":%d,\"distancia\":%d,\"caminho\":",
                 orig, dest, dist);
    jbuf_append_int_array(&b, caminho, tam_caminho);
    jbuf_append(&b, "}");

    enviar_resposta_http(sock, 200, "OK", b.dados);
    jbuf_free(&b);
}

static void responder_dfs(socket_t sock, const Grafo *g, const char *query) {
    char arg_id[MAX_CODIGO];
    if (!obter_parametro_query(query, "id", arg_id, sizeof(arg_id))) {
        enviar_resposta_http(sock, 400, "Bad Request", "{\"erro\":\"Informe o parametro id\"}");
        return;
    }

    int id = resolver_vertice(g, arg_id);
    if (id == -1) {
        enviar_resposta_http(sock, 404, "Not Found", "{\"erro\":\"Disciplina nao encontrada\"}");
        return;
    }

    bool vis_pre[MAX_VERTICES];
    bool vis_des[MAX_VERTICES];
    int ordem_pre[MAX_VERTICES];
    int ordem_des[MAX_VERTICES];
    int tam_pre = 0;
    int tam_des = 0;

    dfs_prerequisitos(g, id, vis_pre, ordem_pre, &tam_pre);
    dfs_alcancaveis(g, id, vis_des, ordem_des, &tam_des);

    BufferJson b;
    if (!jbuf_init(&b, 2048)) {
        enviar_resposta_http(sock, 500, "Internal Server Error", "{\"erro\":\"Sem memoria\"}");
        return;
    }

    jbuf_appendf(&b, "{\"id\":%d,\"prerequisitos\":", id);
    jbuf_append_int_array(&b, ordem_pre, tam_pre);
    jbuf_append(&b, ",\"desbloqueia\":");
    jbuf_append_int_array(&b, ordem_des, tam_des);
    jbuf_append(&b, "}");

    enviar_resposta_http(sock, 200, "OK", b.dados);
    jbuf_free(&b);
}

static void responder_post_disciplina(socket_t sock, Grafo *g, const char *body) {
    char codigo[MAX_CODIGO];
    char nome[MAX_NOME];

    if (!json_extrair_string(body, "codigo", codigo, sizeof(codigo)) ||
        !json_extrair_string(body, "nome", nome, sizeof(nome))) {
        enviar_resposta_http(sock, 400, "Bad Request", "{\"ok\":false,\"erro\":\"JSON invalido\"}");
        return;
    }

    int id = grafo_adicionar_disciplina(g, codigo, nome);
    char resp[128];
    if (id >= 0) {
        snprintf(resp, sizeof(resp), "{\"ok\":true,\"id\":%d}", id);
    } else {
        snprintf(resp, sizeof(resp), "{\"ok\":false,\"erro\":\"Nao foi possivel adicionar\"}");
    }
    enviar_resposta_http(sock, 200, "OK", resp);
}

static void responder_post_prerequisito(socket_t sock, Grafo *g, const char *body) {
    int orig = -1;
    int dest = -1;
    if (!json_extrair_vertice(g, body, "origem", &orig) ||
        !json_extrair_vertice(g, body, "destino", &dest)) {
        enviar_resposta_http(sock, 400, "Bad Request", "{\"ok\":false,\"erro\":\"Origem ou destino invalido\"}");
        return;
    }

    char acao[32] = "adicionar";
    json_extrair_string(body, "acao", acao, sizeof(acao));

    bool ok = false;
    if (strcmp(acao, "remover") == 0) {
        ok = grafo_remover_prerequisito(g, orig, dest);
    } else {
        ok = grafo_adicionar_prerequisito(g, orig, dest);
    }

    char resp[64];
    snprintf(resp, sizeof(resp), "{\"ok\":%s}", ok ? "true" : "false");
    enviar_resposta_http(sock, 200, "OK", resp);
}

static void processar_cliente(socket_t cliente, Grafo *g) {
    char req[TAM_BUF_REQ];
    size_t total = 0;
    const char *fim_cab = NULL;

    while (total + 1 < sizeof(req)) {
        int n = recv(cliente, req + total, (int)(sizeof(req) - 1 - total), 0);
        if (n <= 0) break;
        total += (size_t)n;
        req[total] = '\0';

        fim_cab = encontrar_fim_cabecalho(req, total);
        if (fim_cab != NULL) break;
    }

    if (total == 0 || fim_cab == NULL) {
        return;
    }

    size_t tam_cab = (size_t)(fim_cab - req);
    int content_len = extrair_content_length(req, tam_cab);
    while ((int)(total - tam_cab) < content_len && total + 1 < sizeof(req)) {
        int n = recv(cliente, req + total, (int)(sizeof(req) - 1 - total), 0);
        if (n <= 0) break;
        total += (size_t)n;
        req[total] = '\0';
    }

    char metodo[16] = {0};
    char alvo[512] = {0};
    if (sscanf(req, "%15s %511s", metodo, alvo) != 2) {
        enviar_resposta_http(cliente, 400, "Bad Request", "{\"erro\":\"Requisicao HTTP invalida\"}");
        return;
    }

    char *interrogacao = strchr(alvo, '?');
    const char *query = "";
    if (interrogacao != NULL) {
        *interrogacao = '\0';
        query = interrogacao + 1;
    }

    if (strcmp(metodo, "OPTIONS") == 0) {
        enviar_resposta_http(cliente, 204, "No Content", "");
    } else if (strcmp(metodo, "GET") == 0 && (strcmp(alvo, "/api/estado") == 0 || strcmp(alvo, "/") == 0)) {
        responder_estado(cliente, g);
    } else if (strcmp(metodo, "GET") == 0 && strcmp(alvo, "/api/bfs") == 0) {
        responder_bfs(cliente, g, query);
    } else if (strcmp(metodo, "GET") == 0 && strcmp(alvo, "/api/dfs") == 0) {
        responder_dfs(cliente, g, query);
    } else if (strcmp(metodo, "POST") == 0 && strcmp(alvo, "/api/disciplina") == 0) {
        responder_post_disciplina(cliente, g, fim_cab);
    } else if (strcmp(metodo, "POST") == 0 && strcmp(alvo, "/api/prerequisito") == 0) {
        responder_post_prerequisito(cliente, g, fim_cab);
    } else if (strcmp(metodo, "POST") == 0 && strcmp(alvo, "/api/reset") == 0) {
        grafo_carregar_exemplo(g);
        enviar_resposta_http(cliente, 200, "OK", "{\"ok\":true}");
    } else {
        enviar_resposta_http(cliente, 404, "Not Found", "{\"erro\":\"Rota nao encontrada\"}");
    }
}

void executar_servidor(Grafo *g, int porta) {
    if (g == NULL) return;

#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "Erro ao inicializar Winsock.\n");
        return;
    }
#endif

    socket_t srv = socket(AF_INET, SOCK_STREAM, 0);
    if (srv == SOCKET_INVALID) {
        fprintf(stderr, "Erro ao criar socket do servidor.\n");
#ifdef _WIN32
        WSACleanup();
#endif
        return;
    }

    int opt = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons((unsigned short)porta);

    if (bind(srv, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        fprintf(stderr, "Erro ao associar a porta %d (talvez ja esteja em uso).\n", porta);
        fechar_socket(srv);
#ifdef _WIN32
        WSACleanup();
#endif
        return;
    }

    if (listen(srv, 16) != 0) {
        fprintf(stderr, "Erro ao escutar conexoes na porta %d.\n", porta);
        fechar_socket(srv);
#ifdef _WIN32
        WSACleanup();
#endif
        return;
    }

    printf("Servidor HTTP do Planejador rodando em http://localhost:%d\n", porta);
    printf("Rotas ativas: /api/estado, /api/bfs, /api/dfs, /api/disciplina, /api/prerequisito, /api/reset\n");
    printf("Pressione Ctrl+C para encerrar.\n");
    fflush(stdout);

    while (1) {
        struct sockaddr_in cli_addr;
        socklen_compat_t cli_len = sizeof(cli_addr);
        socket_t cliente = accept(srv, (struct sockaddr *)&cli_addr, &cli_len);
        if (cliente == SOCKET_INVALID) {
            continue;
        }
        processar_cliente(cliente, g);
        fechar_socket(cliente);
    }

    fechar_socket(srv);
#ifdef _WIN32
    WSACleanup();
#endif
}
