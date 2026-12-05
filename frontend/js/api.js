/*
 * ============================================================================
 * Arquivo: frontend/js/api.js
 * Responsavel: Eduarda
 *
 * Resumo do que tem que ter:
 * - Camada de comunicacao (fetch) entre o frontend e o servidor HTTP em C
 *   (http://localhost:8080/api/...).
 * - Funcoes para buscar o estado do grafo, consultar BFS/DFS e enviar
 *   operacoes de adicionar/remover disciplinas e pre-requisitos.
 * - Fallback automatico: se o servidor em C estiver offline, o app.js
 *   continua funcionando em modo local no navegador.
 * ============================================================================
 */

const API_BASE = "http://localhost:8080/api";
const API_TIMEOUT_MS = 1800;

async function fetchComTimeout(url, options = {}) {
  const controller = new AbortController();
  const timer = setTimeout(() => controller.abort(), API_TIMEOUT_MS);
  try {
    const res = await fetch(url, { ...options, signal: controller.signal });
    if (!res.ok) {
      throw new Error(`Erro HTTP ${res.status}`);
    }
    return await res.json();
  } finally {
    clearTimeout(timer);
  }
}

const GradeAPI = {
  async obterEstado() {
    return fetchComTimeout(`${API_BASE}/estado`);
  },

  async consultarBFS(origem, destino) {
    return fetchComTimeout(
      `${API_BASE}/bfs?origem=${encodeURIComponent(origem)}&destino=${encodeURIComponent(destino)}`
    );
  },

  async consultarDFS(id) {
    return fetchComTimeout(`${API_BASE}/dfs?id=${encodeURIComponent(id)}`);
  },

  async adicionarDisciplina(codigo, nome) {
    return fetchComTimeout(`${API_BASE}/disciplina`, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ codigo, nome })
    });
  },

  async alterarPrerequisito(origem, destino, acao = "adicionar") {
    return fetchComTimeout(`${API_BASE}/prerequisito`, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ origem, destino, acao })
    });
  },

  async resetarExemplo() {
    return fetchComTimeout(`${API_BASE}/reset`, { method: "POST" });
  }
};
