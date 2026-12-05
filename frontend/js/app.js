/*
 * ============================================================================
 * Arquivo: frontend/js/app.js
 * Responsavel: Eduarda
 *
 * Resumo do que tem que ter:
 * - Controle de estado da interface, troca de abas (Explorar, Semestres, Editar),
 *   eventos dos formularios, atualizacao dos cards/chips e chamada ao
 *   renderizarGrafoSVG().
 * - Conecta automaticamente ao backend em C via GradeAPI (js/api.js) quando
 *   o servidor esta rodando em http://localhost:8080; caso contrario, opera
 *   em modo local transparente para testes imediatos no navegador.
 * ============================================================================
 */

let state = { vertices: [], arestas: [] };
let backendAnalise = null;
let usandoBackend = false;

let selectedId = null;
let highlightBfsPath = [];
let highlightPre = new Set();
let highlightDes = new Set();

function carregarExemploLocal() {
  usandoBackend = false;
  backendAnalise = null;
  state.vertices = [
    { id: 0, codigo: "ALG1", nome: "Algoritmos" },
    { id: 1, codigo: "MAT1", nome: "Mat. Discreta" },
    { id: 2, codigo: "ED1",  nome: "Est. de Dados I" },
    { id: 3, codigo: "ED2",  nome: "Est. de Dados II" },
    { id: 4, codigo: "BD1",  nome: "Banco de Dados" },
    { id: 5, codigo: "POO",  nome: "Orient. a Objetos" },
    { id: 6, codigo: "ES1",  nome: "Eng. de Software" },
    { id: 7, codigo: "IA",   nome: "Inteligência Art." },
    { id: 8, codigo: "COMP", nome: "Compiladores" }
  ];
  state.arestas = [
    { origem: 0, destino: 2 },
    { origem: 0, destino: 5 },
    { origem: 1, destino: 2 },
    { origem: 2, destino: 3 },
    { origem: 2, destino: 4 },
    { origem: 5, destino: 6 },
    { origem: 4, destino: 6 },
    { origem: 3, destino: 7 },
    { origem: 3, destino: 8 },
    { origem: 1, destino: 7 }
  ];
  limparFoco();
}

function aplicarEstadoBackend(dados) {
  if (!dados || !Array.isArray(dados.vertices) || !Array.isArray(dados.arestas)) {
    throw new Error("Resposta JSON incompleta do servidor C.");
  }

  state.vertices = dados.vertices;
  state.arestas = dados.arestas;
  backendAnalise = {
    ehDag: typeof dados.eh_dag === "boolean" ? dados.eh_dag : null,
    ordem: Array.isArray(dados.topologica) ? dados.topologica : null,
    niveis: Array.isArray(dados.niveis) ? dados.niveis : null,
    bipartido: typeof dados.bipartido === "boolean" ? dados.bipartido : null,
    cores: Array.isArray(dados.cores) ? dados.cores : null,
    numComp: typeof dados.componentes_conexas === "number" ? dados.componentes_conexas : null,
    numScc: typeof dados.num_scc === "number" ? dados.num_scc : null,
    scc: Array.isArray(dados.scc) ? dados.scc : null
  };
  usandoBackend = true;
}

async function sincronizarComBackend() {
  try {
    const dados = await GradeAPI.obterEstado();
    aplicarEstadoBackend(dados);
    atualizarTudo();
    return true;
  } catch {
    usandoBackend = false;
    backendAnalise = null;
    return false;
  }
}

function limparFoco() {
  selectedId = null;
  highlightBfsPath = [];
  highlightPre.clear();
  highlightDes.clear();
  document.getElementById("bfsOut").textContent = "Escolha duas matérias para ver o menor número de etapas.";
  atualizarTudo();
}

// ============================================================================
// Calculo local (fallback quando o servidor em C ainda nao estiver rodando)
// ============================================================================
function montarListas() {
  const n = state.vertices.length;
  const adj = Array.from({ length: n }, () => []);
  const rev = Array.from({ length: n }, () => []);
  const inDeg = Array(n).fill(0);
  const outDeg = Array(n).fill(0);
  for (const e of state.arestas) {
    adj[e.origem].push(e.destino);
    rev[e.destino].push(e.origem);
    outDeg[e.origem]++;
    inDeg[e.destino]++;
  }
  return { n, adj, rev, inDeg, outDeg };
}

function calcularTopologica(g) {
  const inDeg = [...g.inDeg];
  const niveis = Array(g.n).fill(1);
  const fila = [];
  for (let i = 0; i < g.n; i++) if (inDeg[i] === 0) fila.push(i);
  const ordem = [];
  while (fila.length) {
    const u = fila.shift();
    ordem.push(u);
    for (const v of g.adj[u]) {
      niveis[v] = Math.max(niveis[v], niveis[u] + 1);
      inDeg[v]--;
      if (inDeg[v] === 0) fila.push(v);
    }
  }
  return { ehDag: ordem.length === g.n, ordem, niveis };
}

function calcularBipartido(g) {
  const cores = Array(g.n).fill(-1);
  for (let s = 0; s < g.n; s++) {
    if (cores[s] !== -1) continue;
    cores[s] = 0;
    const fila = [s];
    while (fila.length) {
      const u = fila.shift();
      for (const v of [...g.adj[u], ...g.rev[u]]) {
        if (cores[v] === -1) {
          cores[v] = 1 - cores[u];
          fila.push(v);
        } else if (cores[v] === cores[u]) {
          return { bipartido: false, cores };
        }
      }
    }
  }
  return { bipartido: true, cores };
}

function calcularKosaraju(g) {
  const vis = Array(g.n).fill(false);
  const pilha = [];
  const dfs1 = (u) => {
    vis[u] = true;
    for (const v of g.adj[u]) if (!vis[v]) dfs1(v);
    pilha.push(u);
  };
  for (let i = 0; i < g.n; i++) if (!vis[i]) dfs1(i);

  const scc = Array(g.n).fill(-1);
  let numScc = 0;
  const dfs2 = (u, id) => {
    scc[u] = id;
    for (const v of g.rev[u]) if (scc[v] === -1) dfs2(v, id);
  };
  for (let i = pilha.length - 1; i >= 0; i--) {
    if (scc[pilha[i]] === -1) dfs2(pilha[i], numScc++);
  }
  return { numScc, scc };
}

function calcularComponentesConexas(g) {
  const comp = Array(g.n).fill(-1);
  let num = 0;
  for (let s = 0; s < g.n; s++) {
    if (comp[s] !== -1) continue;
    comp[s] = num;
    const fila = [s];
    while (fila.length) {
      const u = fila.shift();
      for (const v of [...g.adj[u], ...g.rev[u]]) {
        if (comp[v] === -1) { comp[v] = num; fila.push(v); }
      }
    }
    num++;
  }
  return num;
}

function bfsCaminho(g, orig, dest) {
  const dist = Array(g.n).fill(-1);
  const pai = Array(g.n).fill(-1);
  dist[orig] = 0;
  const fila = [orig];
  while (fila.length) {
    const u = fila.shift();
    if (u === dest) break;
    for (const v of g.adj[u]) {
      if (dist[v] === -1) {
        dist[v] = dist[u] + 1;
        pai[v] = u;
        fila.push(v);
      }
    }
  }
  if (dist[dest] === -1) return [];
  const path = [];
  for (let v = dest; v !== -1; v = pai[v]) path.push(v);
  return path.reverse();
}

function dfsLista(listas, start) {
  const vis = new Set();
  const res = [];
  const go = (u) => {
    vis.add(u);
    res.push(u);
    for (const v of listas[u]) if (!vis.has(v)) go(v);
  };
  go(start);
  return res.slice(1);
}

// ============================================================================
// Atualizacao da interface
// ============================================================================
function obterAnalises(g) {
  const topoLocal = calcularTopologica(g);
  const bipLocal = calcularBipartido(g);
  const kosLocal = calcularKosaraju(g);
  const compLocal = calcularComponentesConexas(g);

  if (!usandoBackend || !backendAnalise) {
    return { topo: topoLocal, bip: bipLocal, kos: kosLocal, numComp: compLocal };
  }

  return {
    topo: (backendAnalise.ehDag !== null && backendAnalise.ordem && backendAnalise.niveis)
      ? { ehDag: backendAnalise.ehDag, ordem: backendAnalise.ordem, niveis: backendAnalise.niveis }
      : topoLocal,
    bip: (backendAnalise.bipartido !== null && backendAnalise.cores)
      ? { bipartido: backendAnalise.bipartido, cores: backendAnalise.cores }
      : bipLocal,
    kos: (backendAnalise.numScc !== null && backendAnalise.scc)
      ? { numScc: backendAnalise.numScc, scc: backendAnalise.scc }
      : kosLocal,
    numComp: backendAnalise.numComp !== null ? backendAnalise.numComp : compLocal
  };
}

function popularSelects() {
  const ids = ["selOrig", "selDest", "bfsOrig", "bfsDest"];
  for (const id of ids) {
    const el = document.getElementById(id);
    const prev = el.value;
    el.innerHTML = "";
    for (const v of state.vertices) {
      const opt = document.createElement("option");
      opt.value = v.id;
      opt.textContent = `${v.codigo} — ${v.nome}`;
      el.appendChild(opt);
    }
    if (prev && state.vertices.some(v => String(v.id) === prev)) el.value = prev;
  }
  const bfsDest = document.getElementById("bfsDest");
  if (state.vertices.length > 1 && (!bfsDest.value || bfsDest.value === "0")) {
    bfsDest.value = String(state.vertices[state.vertices.length - 1].id);
  }
}

function atualizarInspector(g, topo) {
  const empty = document.getElementById("dfsEmpty");
  const detail = document.getElementById("dfsDetail");
  const badge = document.getElementById("inspectorBadge");

  if (selectedId === null || !state.vertices[selectedId]) {
    empty.style.display = "block";
    detail.style.display = "none";
    badge.style.display = "none";
    return;
  }

  const v = state.vertices[selectedId];
  empty.style.display = "none";
  detail.style.display = "flex";
  badge.style.display = "inline-flex";
  badge.textContent = topo.ehDag ? `${topo.niveis[selectedId]}º Sem` : "Ciclo";

  document.getElementById("selCodeName").textContent = `${v.codigo} — ${v.nome}`;
  document.getElementById("selDegrees").textContent =
    `${g.inDeg[selectedId]} pré-requisito(s) direto(s) · libera ${g.outDeg[selectedId]} matéria(s)`;

  const renderChips = (containerId, ids, cls) => {
    const el = document.getElementById(containerId);
    el.innerHTML = "";
    if (!ids.length) {
      el.innerHTML = `<span class="muted">Nenhuma</span>`;
      return;
    }
    ids.forEach(id => {
      if (!state.vertices[id]) return;
      const c = document.createElement("span");
      c.className = `chip ${cls}`;
      c.textContent = state.vertices[id].codigo;
      c.title = state.vertices[id].nome;
      c.onclick = () => selecionarNo(id);
      el.appendChild(c);
    });
  };

  renderChips("chipsPre", [...highlightPre], "chip-pre");
  renderChips("chipsDes", [...highlightDes], "chip-des");
}

async function selecionarNo(id) {
  selectedId = id;
  if (usandoBackend) {
    try {
      const res = await GradeAPI.consultarDFS(id);
      highlightPre = new Set(Array.isArray(res.prerequisitos) ? res.prerequisitos : []);
      highlightDes = new Set(Array.isArray(res.desbloqueia) ? res.desbloqueia : []);
      ativarAba("explorar");
      atualizarTudo();
      return;
    } catch {
      usandoBackend = false;
      backendAnalise = null;
    }
  }

  const g = montarListas();
  highlightPre = new Set(dfsLista(g.rev, id));
  highlightDes = new Set(dfsLista(g.adj, id));
  ativarAba("explorar");
  atualizarTudo();
}

function atualizarTudo() {
  popularSelects();
  const g = montarListas();
  const { topo, bip, kos, numComp } = obterAnalises(g);
  const maxSem = topo.ehDag && topo.niveis.length ? Math.max(1, ...topo.niveis) : 0;

  const badge = document.getElementById("statusDag");
  const modo = usandoBackend ? " · Backend C" : "";
  if (topo.ehDag) {
    badge.className = "pill pill-ok";
    badge.textContent = `✓ Grade válida · ${maxSem} semestres${modo}`;
  } else {
    badge.className = "pill pill-danger";
    badge.textContent = `⚠ Ciclo detectado nos pré-requisitos${modo}`;
  }

  document.getElementById("statSemestres").textContent = topo.ehDag ? maxSem : "—";
  document.getElementById("statBipartido").textContent = bip.bipartido ? "Sim" : "Não";
  document.getElementById("statComp").textContent = numComp;
  document.getElementById("statScc").textContent = kos.numScc;

  const semGrid = document.getElementById("semGrid");
  semGrid.innerHTML = "";
  if (!topo.ehDag) {
    const gruposScc = {};
    kos.scc.forEach((s, i) => {
      if (state.vertices[i]) (gruposScc[s] ||= []).push(state.vertices[i].codigo);
    });
    const ciclos = Object.values(gruposScc).filter(a => a.length > 1);
    semGrid.innerHTML = `<div class="bfs-result" style="border-color: rgba(248,113,113,0.4); color: var(--danger);">
      <strong>Ciclo encontrado!</strong><br>
      Remova uma dependência em ciclo para gerar os semestres.<br>
      ${ciclos.length ? `<br>Envolvidas: ${ciclos.map(c => c.join(" ↔ ")).join(", ")}` : ""}
    </div>`;
  } else {
    for (let s = 1; s <= maxSem; s++) {
      const mats = topo.ordem.filter(id => topo.niveis[id] === s);
      const row = document.createElement("div");
      row.className = "sem-row";
      row.innerHTML = `<div class="sem-header">${s}º Semestre</div>`;
      const grp = document.createElement("div");
      grp.className = "chip-group";
      mats.forEach(id => {
        if (!state.vertices[id]) return;
        const chip = document.createElement("span");
        chip.className = "chip chip-neutral";
        chip.textContent = state.vertices[id].codigo;
        chip.title = state.vertices[id].nome;
        chip.onclick = () => selecionarNo(id);
        grp.appendChild(chip);
      });
      row.appendChild(grp);
      semGrid.appendChild(row);
    }
  }

  atualizarInspector(g, topo);
  renderizarGrafoSVG({
    vertices: state.vertices,
    arestas: state.arestas,
    topo,
    bip,
    selectedId,
    highlightPre,
    highlightDes,
    highlightBfsPath,
    showBip: document.getElementById("chkBipartite").checked,
    onSelectNode: selecionarNo
  });
}

function ativarAba(nome) {
  document.querySelectorAll(".tab-btn").forEach(b => b.classList.toggle("active", b.dataset.tab === nome));
  document.querySelectorAll(".tab-content").forEach(c => c.classList.toggle("active", c.id === `tab-${nome}`));
}

// ============================================================================
// Eventos
// ============================================================================
document.querySelectorAll(".tab-btn").forEach(btn => {
  btn.onclick = () => ativarAba(btn.dataset.tab);
});

document.getElementById("btnLimparSelecao").onclick = limparFoco;

document.getElementById("btnReset").onclick = async () => {
  if (usandoBackend) {
    try {
      await GradeAPI.resetarExemplo();
      await sincronizarComBackend();
      limparFoco();
      return;
    } catch {
      usandoBackend = false;
      backendAnalise = null;
    }
  }
  carregarExemploLocal();
};

document.getElementById("chkBipartite").onchange = (e) => {
  const { bip } = obterAnalises(montarListas());
  if (e.target.checked && !bip.bipartido) {
    e.target.checked = false;
    alert("Esta grade possui ciclo ímpar, então não é possível dividir em 2 turnos sem dependência direta no mesmo turno.");
    return;
  }
  atualizarTudo();
};

document.getElementById("btnBfs").onclick = async () => {
  const orig = Number(document.getElementById("bfsOrig").value);
  const dest = Number(document.getElementById("bfsDest").value);

  if (usandoBackend) {
    try {
      const res = await GradeAPI.consultarBFS(orig, dest);
      highlightBfsPath = Array.isArray(res.caminho) ? res.caminho : [];
    } catch {
      usandoBackend = false;
      backendAnalise = null;
      highlightBfsPath = bfsCaminho(montarListas(), orig, dest);
    }
  } else {
    highlightBfsPath = bfsCaminho(montarListas(), orig, dest);
  }

  const out = document.getElementById("bfsOut");
  if (!highlightBfsPath.length) {
    out.textContent = "Não existe caminho direcionado entre essas duas matérias.";
  } else {
    const trail = highlightBfsPath.map(i => state.vertices[i]?.codigo ?? i).join(" → ");
    out.innerHTML = `<strong style="color:var(--purple)">${highlightBfsPath.length - 1} etapa(s):</strong><br>${trail}`;
  }
  atualizarTudo();
};

document.getElementById("formDisciplina").onsubmit = async (e) => {
  e.preventDefault();
  const cod = document.getElementById("inpCod").value.trim().toUpperCase();
  const nome = document.getElementById("inpNome").value.trim();
  if (!cod || !nome) return;
  if (state.vertices.some(v => v.codigo === cod)) return alert("Esse código já existe.");

  if (usandoBackend) {
    try {
      await GradeAPI.adicionarDisciplina(cod, nome);
      await sincronizarComBackend();
      document.getElementById("inpCod").value = "";
      document.getElementById("inpNome").value = "";
      return;
    } catch {
      usandoBackend = false;
      backendAnalise = null;
    }
  }

  state.vertices.push({ id: state.vertices.length, codigo: cod, nome });
  document.getElementById("inpCod").value = "";
  document.getElementById("inpNome").value = "";
  atualizarTudo();
};

document.getElementById("formAresta").onsubmit = async (e) => {
  e.preventDefault();
  const orig = Number(document.getElementById("selOrig").value);
  const dest = Number(document.getElementById("selDest").value);
  if (orig === dest) return alert("Uma disciplina não pode ser pré-requisito dela mesma.");
  if (state.arestas.some(a => a.origem === orig && a.destino === dest)) return;

  if (usandoBackend) {
    try {
      await GradeAPI.alterarPrerequisito(orig, dest, "adicionar");
      await sincronizarComBackend();
      return;
    } catch {
      usandoBackend = false;
      backendAnalise = null;
    }
  }

  state.arestas.push({ origem: orig, destino: dest });
  atualizarTudo();
};

document.getElementById("btnRemAresta").onclick = async () => {
  const orig = Number(document.getElementById("selOrig").value);
  const dest = Number(document.getElementById("selDest").value);

  if (usandoBackend) {
    try {
      await GradeAPI.alterarPrerequisito(orig, dest, "remover");
      await sincronizarComBackend();
      return;
    } catch {
      usandoBackend = false;
      backendAnalise = null;
    }
  }

  state.arestas = state.arestas.filter(a => !(a.origem === orig && a.destino === dest));
  atualizarTudo();
};

// Inicializacao: tenta conectar ao backend C; se estiver offline, carrega exemplo local
(async function iniciar() {
  const conectado = await sincronizarComBackend();
  if (!conectado) {
    carregarExemploLocal();
  }
})();
