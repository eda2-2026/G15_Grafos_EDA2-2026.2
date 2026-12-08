# G15_Grafos_EDA2-2026.2
Trabalho 4 da disciplina Estrutura de Dados 2, semestre 2026.2.

## Planejador de Grade Curricular

Este projeto foi desenvolvido para o Trabalho 4 de **Estrutura de Dados 2**, com o objetivo de aplicar de forma prática, visual e interativa os conceitos e algoritmos de **grafos não ponderados** (Capítulo 3).

O sistema modela a grade curricular de um curso — trazendo por padrão as **41 disciplinas obrigatórias e 33 pré-requisitos** de **Engenharia de Software (UnB/FGA)** — como um **grafo direcionado**, no qual os **vértices** representam disciplinas e as **arestas** (`A → B`) representam pré-requisitos. A lógica dos algoritmos de grafos é implementada em **C** (backend modularizado por algoritmo) e consumida por uma interface **web interativa** (HTML/CSS/JS puro com renderização SVG em tela única).

---

## Vídeo de apresentação

**Link do vídeo:** [Assista à apresentação no YouTube](https://youtu.be/HYkIcn3HlBA)

---

## Como compilar e executar

### 1. Backend em C
No diretório `backend/`, compile todos os módulos com `make` (requer apenas `gcc`):

```bash
cd backend
make
```

O executável `./planejador` suporta dois modos:

```bash
# Modo 1: Menu interativo no terminal (CLI)
./planejador

# Modo 2: Servidor HTTP local (JSON na porta 8080) para integrar com o frontend
./planejador --server
```

### 2. Frontend Web
Você pode acessar a versão publicada diretamente pelo **GitHub Pages** em [eda2-2026.github.io/G15_Grafos_EDA2-2026.2](https://eda2-2026.github.io/G15_Grafos_EDA2-2026.2/), ou abrir o arquivo `frontend/index.html` localmente no navegador (conectando automaticamente ao servidor C em `localhost:8080`):

```bash
xdg-open frontend/index.html
```

> **Compatibilidade:** Compatível com qualquer navegador moderno (Chrome, Firefox, Edge, Safari).

---

## Funcionalidades

| Funcionalidade | Descrição |
|---|---|
| **Mapa interativo por semestres** | Organiza automaticamente as disciplinas em colunas de semestre com curvas suaves em SVG — permitindo alternar entre o **fluxograma recomendado (8 semestres)** e a **Ordem Topológica pura via Kahn (7 semestres mínimos)** |
| **Explorar disciplina (DFS)** | Ao clicar em uma matéria, destaca todos os **pré-requisitos diretos e indiretos** (DFS no grafo transposto) e tudo o que ela **desbloqueia** (DFS no grafo normal) |
| **Caminho mais curto (BFS)** | Calcula o trajeto com o **menor número de etapas** entre duas disciplinas e destaca o caminho no grafo |
| **Validação de DAG e Ciclos** | Detecta automaticamente dependências circulares impossíveis (`A → B → A`) e alerta no cabeçalho |
| **Edição da grade** | Permite adicionar novas disciplinas, criar ou remover pré-requisitos e restaurar a grade de exemplo |
| **Interface em tela única** | Layout fixo (`100dvh`, sem scroll na página) com painel lateral dividido em 3 abas (*Explorar*, *Semestres* e *Editar*) |

---

## Modelagem do Grafo

O problema é modelado como um **grafo direcionado não ponderado** $G = (V, E)$, onde $n = |V|$ e $m = |E|$:

1. **Vértices ($V$):** Cada vértice representa uma disciplina (`codigo`, `nome`, `semestre`).
2. **Arestas direcionadas ($E$):** Uma aresta $(u, v)$ indica que a disciplina $u$ é **pré-requisito** de $v$.
3. **Lista de Adjacência (`adj`):** Representação principal escolhida por ser mais econômica em memória ($O(n + m)$), já que cada disciplina possui poucos pré-requisitos diretos.
4. **Grafo Transposto (`adj_rev`):** Mantido em paralelo com as arestas invertidas, permitindo consultar todos os pré-requisitos de uma disciplina em $O(n + m)$.
5. **Graus (`in-degree` / `out-degree`):** Indicam, respectivamente, quantos pré-requisitos diretos uma matéria exige e quantas matérias ela libera diretamente.

---

## Algoritmos Implementados (Capítulo 3)

Todos os algoritmos utilizados seguem estritamente o conteúdo do Capítulo 3 da disciplina (sem algoritmos ponderados como Dijkstra):

| Algoritmo / Conceito | Seção | Arquivo | Onde é usado no projeto | Por que usamos |
|---|:---:|---|---|---|
| **Lista de Adjacência e Graus** | 3.1 | `grafo.c` | Armazenamento da grade e resumo da disciplina | Economiza memória em grafos esparsos e fornece pré-requisitos/desbloqueios diretos. |
| **BFS — Menor Caminho** | 3.2 | `bfs.c` | Aba *Explorar* (*Caminho mais curto*) | Em grafos não ponderados, garante o menor número de etapas entre duas disciplinas. |
| **BFS — Componentes Conexas** | 3.2 | `bfs.c` | Aba *Semestres* (métrica de conectividade) | Verifica se a grade forma um bloco único ou possui trilhas isoladas. |
| **DFS — Alcançabilidade e Ciclos** | 3.2 / 3.5 / 3.6 | `dfs.c` | Clique em uma disciplina e validação do topo | Encontra pré-requisitos (transposto), desbloqueios (normal) e detecta ciclos direcionados. |
| **Ordenação Topológica (Kahn)** | 3.6 | `topologica.c` | Aba *Semestres* e colunas do grafo | Gera uma ordem válida de matrícula e calcula o semestre mínimo de cada disciplina (DAG). |

---

## Complexidade Teórica

Sendo $n = |V|$ o número de disciplinas e $m = |E|$ o número de pré-requisitos:

| Operação / Algoritmo | Tempo | Espaço |
|---|:---:|:---:|
| **Inserção / Remoção de aresta** | $O(\text{grau}(u))$ | $O(1)$ |
| **BFS (Menor caminho / Componentes conexas)** | $O(n + m)$ | $O(n)$ |
| **DFS (Pré-requisitos / Desbloqueios / Ciclos)** | $O(n + m)$ | $O(n)$ |
| **Ordenação Topológica (Kahn + Semestres)** | $O(n + m)$ | $O(n)$ |

---

## Estrutura do Repositório

```text
G15_Grafos_EDA2-2026.2/
├── README.md                   # Documentação completa do projeto
├── .gitignore                  # Arquivos ignorados pelo Git
├── screenshots/                # Capturas de tela da interface web e CLI
├── backend/
│   ├── Makefile                # Compilação unificada de todos os módulos em C
│   ├── include/
│   │   ├── grafo.h             # Structs (Grafo, AdjNode, Disciplina) e CRUD (3.1)
│   │   ├── algoritmos.h        # Assinaturas de todos os algoritmos do Cap. 3
│   │   └── servidor.h          # Interface do servidor HTTP/JSON
│   └── src/
│       ├── main.c              # Ponto de entrada: conecta todos os módulos (CLI e --server)
│       ├── grafo.c             # Lista de adjacência, grafo transposto e graus (3.1)
│       ├── bfs.c               # Menor caminho em etapas + componentes conexas (3.2)
│       ├── dfs.c               # Alcançabilidade (pré-requisitos/desbloqueios) e ciclos
│       ├── topologica.c        # Ordenação topológica (Kahn) + semestre mínimo (3.6)
│       └── servidor.c          # Micro-servidor HTTP em C (API JSON para o frontend)
└── frontend/
    ├── index.html              # Interface gráfica web (tela única sem scroll)
    ├── css/
    │   └── styles.css          # Estilos, tema escuro e layout responsivo
    └── js/
        ├── api.js              # Comunicação fetch() com o backend em C
        ├── graphRenderer.js    # Renderizador SVG do grafo (colunas, curvas Bézier e nós)
        └── app.js              # Controlador: eventos, abas e atualização da interface
```

> **Separação Arquitetural e Divisão da Dupla:** Cada algoritmo do backend vive em seu próprio arquivo `.c`, conectado pelos contratos em `backend/include/`.
> * **Maria Eduarda:** `grafo.c`, `bfs.c` + toda a camada `frontend/` (`index.html`, `styles.css`, `api.js`, `graphRenderer.js`, `app.js`).
> * **Pedro Lucas:** `dfs.c`, `topologica.c` + integração do backend (`servidor.c`, `main.c`, `Makefile`).

---

## 📸 Capturas de tela

### Fluxograma completo (8 semestres) — DFS (pré-requisitos e desbloqueios)
![Fluxograma com DFS em FGA0073](screenshots/01_fluxograma_dfs.jpg)

### Caminho mais curto entre disciplinas — BFS (`CIC0004 → FGA0240`, 4 etapas)
![Caminho mais curto BFS](screenshots/02_fluxograma_bfs.jpg)

### Ordem Topológica pura (7 semestres · Backend C) — BFS + DFS + Caminho Crítico (`FGA0206`)
![Ordem Topológica pura comparando BFS e DFS em FGA0206](screenshots/03_topologica_pura_bfs_dfs.jpg)

### Interface de Terminal (CLI em C) — Menu interativo e Lista de Adjacência com graus
![Interface CLI em C mostrando Lista de Adjacência e graus](screenshots/04_cli_lista_adjacencia.jpg)

---

## Equipe

<div align="center">

| [<img src="https://res.cloudinary.com/dll5ypaj7/image/fetch/f_auto,w_250,h_250,c_fill,r_30,bo_2px_solid_rgb:2d333b/https://github.com/eduarda-ogomes.png" width="200">](https://github.com/eduarda-ogomes)<br><nobr><sub style="font-size: 160%;">Maria Eduarda de Oliveira</sub></nobr> | [<img src="https://res.cloudinary.com/dll5ypaj7/image/fetch/f_auto,w_250,h_250,c_fill,r_30,bo_2px_solid_rgb:2d333b/https://github.com/pwdrinho.png" width="200">](https://github.com/pwdrinho)<br><nobr><sub style="font-size: 160%;">Pedro Lucas Barbosa</sub></nobr> |
| :---: | :---: |
| 242028842 | 241025710 |

</div>

---

## Referências

- **KLEINBERG, Jon; TARDOS, Éva.** *Algorithm Design*. Pearson-Addison Wesley, 2005. Chapter 3: Graphs (Slides por Kevin Wayne).
- **CORMEN, Thomas H. et al.** *Algoritmos: teoria e prática*. 3. ed. Rio de Janeiro: Elsevier, 2012. Parte VI: Algoritmos em Grafos (Capítulo 22).
