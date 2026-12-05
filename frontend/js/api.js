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
 * - Enquanto o servidor em C estiver em desenvolvimento, pode manter o
 *   fallback local para testar a interface no navegador.
 * ============================================================================
 */

const API_BASE = "http://localhost:8080/api";

const GradeAPI = {
  // TODO (Eduarda): conectar cada metodo abaixo as rotas do servidor.c
  async obterEstado() {
    const res = await fetch(`${API_BASE}/estado`);
    if (!res.ok) throw new Error(`Erro HTTP ${res.status}`);
    return res.json();
  },

  async consultarBFS(origem, destino) {
    const res = await fetch(`${API_BASE}/bfs?origem=${origem}&destino=${destino}`);
    if (!res.ok) throw new Error(`Erro HTTP ${res.status}`);
    return res.json();
  },

  async consultarDFS(id) {
    const res = await fetch(`${API_BASE}/dfs?id=${id}`);
    if (!res.ok) throw new Error(`Erro HTTP ${res.status}`);
    return res.json();
  },

  async resetarExemplo() {
    const res = await fetch(`${API_BASE}/reset`, { method: "POST" });
    if (!res.ok) throw new Error(`Erro HTTP ${res.status}`);
    return res.json();
  }
};
