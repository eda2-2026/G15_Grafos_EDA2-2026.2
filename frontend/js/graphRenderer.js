// Renderiza o grafo direcionado em SVG (faixas de semestre, arestas curvas e destaques).

function renderizarGrafoSVG({
  vertices,
  arestas,
  topo,
  selectedId,
  highlightPre,
  highlightDes,
  highlightBfsPath,
  onSelectNode
}) {
  const lanesLayer = document.getElementById("lanesLayer");
  const edgesLayer = document.getElementById("edgesLayer");
  const nodesLayer = document.getElementById("nodesLayer");
  lanesLayer.innerHTML = "";
  edgesLayer.innerHTML = "";
  nodesLayer.innerHTML = "";

  const svg = document.getElementById("graphSvg");
  const n = vertices.length;
  const pos = Array(n);

  let W = 900;
  let H = 540;
  let cardW = 128;
  let cardH = 52;

  if (topo.ehDag) {
    const grupos = {};
    for (let i = 0; i < n; i++) (grupos[topo.niveis[i]] ||= []).push(i);
    const sems = Object.keys(grupos).map(Number).sort((a, b) => a - b);
    const maxNos = Math.max(1, ...sems.map(s => grupos[s].length));

    cardW = n > 16 ? 124 : 128;
    cardH = n > 16 ? 44 : 52;
    const colGap = n > 16 ? 44 : 60;
    const rowGap = n > 16 ? 12 : 18;
    const padX = 36;

    W = Math.max(900, padX * 2 + sems.length * (cardW + colGap));
    H = Math.max(540, 82 + maxNos * (cardH + rowGap) + 64);
    svg.setAttribute("viewBox", `0 0 ${W} ${H}`);

    const colW = (W - padX * 2) / Math.max(1, sems.length);

    sems.forEach((sem, cIdx) => {
      const cx = padX + colW * cIdx + colW / 2;

      const lane = document.createElementNS("http://www.w3.org/2000/svg", "rect");
      lane.setAttribute("x", padX + colW * cIdx + 6);
      lane.setAttribute("y", 18);
      lane.setAttribute("width", colW - 12);
      lane.setAttribute("height", H - 76);
      lane.setAttribute("rx", 14);
      lane.setAttribute("fill", "rgba(255, 255, 255, 0.018)");
      lane.setAttribute("stroke", "rgba(148, 163, 184, 0.08)");
      lanesLayer.appendChild(lane);

      const lbl = document.createElementNS("http://www.w3.org/2000/svg", "text");
      lbl.setAttribute("x", cx);
      lbl.setAttribute("y", 40);
      lbl.setAttribute("text-anchor", "middle");
      lbl.setAttribute("fill", "#64748b");
      lbl.setAttribute("font-size", "11");
      lbl.setAttribute("font-weight", "700");
      lbl.setAttribute("letter-spacing", "0.06em");
      lbl.textContent = `${sem}º SEMESTRE`;
      lanesLayer.appendChild(lbl);

      const nos = grupos[sem];
      const areaTop = 58;
      const areaBottom = H - 64;
      const stepY = (areaBottom - areaTop) / (nos.length + 1);
      nos.forEach((id, rIdx) => {
        pos[id] = { x: cx, y: areaTop + stepY * (rIdx + 1) };
      });
    });
  } else {
    cardW = n > 16 ? 116 : 128;
    cardH = n > 16 ? 42 : 52;
    const rx = Math.max(280, n * 12);
    const ry = Math.max(185, n * 9);
    W = rx * 2 + cardW + 80;
    H = ry * 2 + cardH + 100;
    svg.setAttribute("viewBox", `0 0 ${W} ${H}`);

    for (let i = 0; i < n; i++) {
      const ang = (2 * Math.PI * i) / Math.max(1, n) - Math.PI / 2;
      pos[i] = { x: W / 2 + rx * Math.cos(ang), y: H / 2 - 15 + ry * Math.sin(ang) };
    }
  }

  const bfsEdges = new Set();
  for (let i = 0; i + 1 < highlightBfsPath.length; i++) {
    bfsEdges.add(`${highlightBfsPath[i]}->${highlightBfsPath[i + 1]}`);
  }

  for (const e of arestas) {
    const p1 = pos[e.origem];
    const p2 = pos[e.destino];
    const isForward = p2.x > p1.x + 20;
    const x1 = isForward ? p1.x + cardW / 2 : p1.x;
    const y1 = p1.y;
    const x2 = isForward ? p2.x - cardW / 2 - 4 : p2.x;
    const y2 = p2.y;

    const dx = Math.abs(x2 - x1) * 0.48;
    const d = isForward
      ? `M ${x1} ${y1} C ${x1 + dx} ${y1}, ${x2 - dx} ${y2}, ${x2} ${y2}`
      : `M ${p1.x} ${p1.y - cardH / 2} Q ${(p1.x + p2.x) / 2} ${Math.min(p1.y, p2.y) - 70} ${p2.x} ${p2.y - cardH / 2}`;

    const isBfs = bfsEdges.has(`${e.origem}->${e.destino}`);
    const isRelated = selectedId !== null && (e.origem === selectedId || e.destino === selectedId);
    const dimmed = (selectedId !== null || highlightBfsPath.length > 0) && !isBfs && !isRelated;

    const path = document.createElementNS("http://www.w3.org/2000/svg", "path");
    path.setAttribute("d", d);
    path.setAttribute("fill", "none");
    path.setAttribute("stroke", isBfs ? "#a78bfa" : isRelated ? "#38bdf8" : "#475569");
    path.setAttribute("stroke-width", isBfs ? "3" : isRelated ? "2.2" : "1.6");
    path.setAttribute("opacity", dimmed ? "0.25" : "0.9");
    path.setAttribute("marker-end", isBfs ? "url(#arrow-bfs)" : isRelated ? "url(#arrow-hi)" : "url(#arrow)");
    edgesLayer.appendChild(path);
  }

  vertices.forEach((v, id) => {
    const { x, y } = pos[id];
    const grp = document.createElementNS("http://www.w3.org/2000/svg", "g");
    grp.setAttribute("class", "node-group");
    grp.onclick = () => onSelectNode(id);

    let fill = "#162036";
    let stroke = "#334155";
    let sw = "1.6";

    if (highlightPre.has(id)) { fill = "#33220a"; stroke = "#fbbf24"; sw = "2"; }
    if (highlightDes.has(id)) { fill = "#0b2e26"; stroke = "#34d399"; sw = "2"; }
    if (highlightBfsPath.includes(id)) { stroke = "#a78bfa"; sw = "2.4"; }
    if (selectedId === id) { fill = "#0e314d"; stroke = "#38bdf8"; sw = "2.6"; }

    const hasFocus = selectedId !== null || highlightBfsPath.length > 0;
    const isActive = selectedId === id || highlightPre.has(id) || highlightDes.has(id) || highlightBfsPath.includes(id);
    grp.setAttribute("opacity", hasFocus && !isActive ? "0.42" : "1");

    const rect = document.createElementNS("http://www.w3.org/2000/svg", "rect");
    rect.setAttribute("class", "node-card");
    rect.setAttribute("x", x - cardW / 2);
    rect.setAttribute("y", y - cardH / 2);
    rect.setAttribute("width", cardW);
    rect.setAttribute("height", cardH);
    rect.setAttribute("rx", 11);
    rect.setAttribute("fill", fill);
    rect.setAttribute("stroke", stroke);
    rect.setAttribute("stroke-width", sw);

    const codeTxt = document.createElementNS("http://www.w3.org/2000/svg", "text");
    codeTxt.setAttribute("x", x);
    codeTxt.setAttribute("y", y - 3);
    codeTxt.setAttribute("text-anchor", "middle");
    codeTxt.setAttribute("fill", "#f8fafc");
    codeTxt.setAttribute("font-size", "13");
    codeTxt.setAttribute("font-weight", "700");
    codeTxt.textContent = v.codigo;

    const nameTxt = document.createElementNS("http://www.w3.org/2000/svg", "text");
    nameTxt.setAttribute("x", x);
    nameTxt.setAttribute("y", y + 14);
    nameTxt.setAttribute("text-anchor", "middle");
    nameTxt.setAttribute("fill", "#94a3b8");
    nameTxt.setAttribute("font-size", "10.5");
    nameTxt.textContent = v.nome.length > 16 ? v.nome.slice(0, 15) + "…" : v.nome;

    const title = document.createElementNS("http://www.w3.org/2000/svg", "title");
    title.textContent = `${v.codigo} — ${v.nome}`;

    grp.appendChild(title);
    grp.appendChild(rect);
    grp.appendChild(codeTxt);
    grp.appendChild(nameTxt);
    nodesLayer.appendChild(grp);
  });
}
