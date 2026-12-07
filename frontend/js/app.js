// Controle da interface, eventos e integracao com o backend em C (com fallback local).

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
    { id: 0,  codigo: "MAT0025", nome: "Cálculo 1", semestre: 1 },
    { id: 1,  codigo: "FG0161",  nome: "Engenharia e Ambiente", semestre: 1 },
    { id: 2,  codigo: "FGA0166", nome: "Desenho Industrial Assistido por Computador", semestre: 1 },
    { id: 3,  codigo: "FGA0163", nome: "Introdução à Engenharia", semestre: 1 },
    { id: 4,  codigo: "CIC0004", nome: "Algoritmo e Programação de Computadores", semestre: 1 },
    { id: 5,  codigo: "MAT0026", nome: "Cálculo 2", semestre: 2 },
    { id: 6,  codigo: "MAT0031", nome: "Introdução à Álgebra Linear", semestre: 2 },
    { id: 7,  codigo: "FGA0157", nome: "Probabilidade e Estatística Aplicada à Engenharia", semestre: 2 },
    { id: 8,  codigo: "IFD0171", nome: "Física 1", semestre: 2 },
    { id: 9,  codigo: "IFD0173", nome: "Física 1 Experimental", semestre: 2 },
    { id: 10, codigo: "FGA0133", nome: "Engenharia Econômica", semestre: 3 },
    { id: 11, codigo: "FGA0160", nome: "Métodos Numéricos para Engenharia", semestre: 3 },
    { id: 12, codigo: "FGA0158", nome: "Orientação a Objetos", semestre: 3 },
    { id: 13, codigo: "FGA0164", nome: "Humanidades e Cidadania", semestre: 3 },
    { id: 14, codigo: "FGA0071", nome: "Prática de Eletrônica Digital 1", semestre: 3 },
    { id: 15, codigo: "FGA0073", nome: "Teoria de Eletrônica Digital 1", semestre: 3 },
    { id: 16, codigo: "FGA0085", nome: "Matemática Discreta 1", semestre: 3 },
    { id: 17, codigo: "FGA0108", nome: "Matemática Discreta 2", semestre: 4 },
    { id: 18, codigo: "FGA0146", nome: "Estrutura de Dados 1", semestre: 4 },
    { id: 19, codigo: "FGA0142", nome: "Fundamentos de Arquitetura de Computadores", semestre: 4 },
    { id: 20, codigo: "FGA0184", nome: "Gestão da Produção e Qualidade", semestre: 4 },
    { id: 21, codigo: "FGA0150", nome: "Projeto Integrador de Engenharia 1", semestre: 4 },
    { id: 22, codigo: "FGA0138", nome: "Métodos de Desenvolvimento de Software", semestre: 4 },
    { id: 23, codigo: "FGA0172", nome: "Requisitos de Software", semestre: 5 },
    { id: 24, codigo: "FGA0137", nome: "Sistemas de Banco de Dados 1", semestre: 5 },
    { id: 25, codigo: "FGA0003", nome: "Compiladores 1", semestre: 5 },
    { id: 26, codigo: "FGA0030", nome: "Estruturas de Dados 2", semestre: 5 },
    { id: 27, codigo: "FGA0173", nome: "Interação Humano Computador", semestre: 5 },
    { id: 28, codigo: "FGA0170", nome: "Fundamentos de Sistemas Operacionais", semestre: 5 },
    { id: 29, codigo: "FGA0208", nome: "Arquitetura e Desenho de Software", semestre: 6 },
    { id: 30, codigo: "FGA0238", nome: "Testes de Software", semestre: 6 },
    { id: 31, codigo: "FGA0060", nome: "Sistemas de Banco de Dados 2", semestre: 6 },
    { id: 32, codigo: "FGA0211", nome: "Fundamentos de Redes de Computadores", semestre: 6 },
    { id: 33, codigo: "FGA0278", nome: "Qualidade de Software 1", semestre: 6 },
    { id: 34, codigo: "FGA0109", nome: "Fundamentos de Sistemas Embarcados", semestre: 7 },
    { id: 35, codigo: "FGA0210", nome: "Paradigmas de Programação", semestre: 7 },
    { id: 36, codigo: "FGA0244", nome: "Programação para Sistemas Paralelos e Distribuídos", semestre: 7 },
    { id: 37, codigo: "FGA0242", nome: "Técnicas de Programação em Plataformas Emergentes", semestre: 7 },
    { id: 38, codigo: "FGA0206", nome: "Engenharia de Produto de Software", semestre: 8 },
    { id: 39, codigo: "FGA0240", nome: "Gerência de Configuração e Evolução de Software", semestre: 8 },
    { id: 40, codigo: "FGA0250", nome: "Projeto Integrador de Engenharia 2", semestre: 8 }
  ];
  state.arestas = [
    { origem: 0,  destino: 5  },
    { origem: 0,  destino: 7  },
    { origem: 5,  destino: 11 },
    { origem: 4,  destino: 12 },
    { origem: 6,  destino: 14 },
    { origem: 6,  destino: 15 },
    { origem: 16, destino: 17 },
    { origem: 4,  destino: 18 },
    { origem: 15, destino: 19 },
    { origem: 14, destino: 19 },
    { origem: 10, destino: 20 },
    { origem: 12, destino: 22 },
    { origem: 22, destino: 23 },
    { origem: 17, destino: 24 },
    { origem: 18, destino: 25 },
    { origem: 18, destino: 26 },
    { origem: 22, destino: 27 },
    { origem: 19, destino: 28 },
    { origem: 23, destino: 29 },
    { origem: 22, destino: 30 },
    { origem: 24, destino: 31 },
    { origem: 28, destino: 32 },
    { origem: 20, destino: 33 },
    { origem: 27, destino: 33 },
    { origem: 28, destino: 34 },
    { origem: 12, destino: 35 },
    { origem: 25, destino: 35 },
    { origem: 32, destino: 36 },
    { origem: 30, destino: 37 },
    { origem: 29, destino: 37 },
    { origem: 37, destino: 38 },
    { origem: 30, destino: 39 },
    { origem: 21, destino: 40 }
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

// Fallback local caso o servidor em C nao esteja rodando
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
  const niveis = Array.from({ length: g.n }, (_, i) => {
    const sem = state.vertices[i]?.semestre;
    return typeof sem === "number" && sem > 0 ? sem : 1;
  });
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

// Atualizacao da interface
function obterAnalises(g) {
  const topoLocal = calcularTopologica(g);
  const kosLocal = calcularKosaraju(g);
  const compLocal = calcularComponentesConexas(g);

  if (!usandoBackend || !backendAnalise) {
    return { topo: topoLocal, kos: kosLocal, numComp: compLocal };
  }

  return {
    topo: (backendAnalise.ehDag !== null && backendAnalise.ordem && backendAnalise.niveis)
      ? { ehDag: backendAnalise.ehDag, ordem: backendAnalise.ordem, niveis: backendAnalise.niveis }
      : topoLocal,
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
  const { topo, kos, numComp } = obterAnalises(g);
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
    selectedId,
    highlightPre,
    highlightDes,
    highlightBfsPath,
    onSelectNode: selecionarNo
  });
}

function ativarAba(nome) {
  document.querySelectorAll(".tab-btn").forEach(b => b.classList.toggle("active", b.dataset.tab === nome));
  document.querySelectorAll(".tab-content").forEach(c => c.classList.toggle("active", c.id === `tab-${nome}`));
}

// Eventos dos botoes e formularios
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
