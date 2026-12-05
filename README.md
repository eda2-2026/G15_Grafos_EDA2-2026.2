# G15_Grafos_EDA2-2026.2
Trabalho 4 da disciplina Estrutura de Dados 2, semestre 2026.2.

## Planejador de Grade Curricular

Este projeto foi desenvolvido para o Trabalho 4 de **Estrutura de Dados 2**, com o objetivo de aplicar de forma prática, visual e interativa os conceitos e algoritmos de **grafos não ponderados** (Capítulo 3).

O sistema modela a grade curricular de um curso como um **grafo direcionado**, no qual os **vértices** representam disciplinas e as **arestas** (`A → B`) representam pré-requisitos. A lógica dos algoritmos de grafos é implementada em **C** (backend modularizado por algoritmo) e consumida por uma interface **web interativa** (HTML/CSS/JS puro com renderização SVG em tela única).

---

## Vídeo de apresentação

**Link do vídeo:** *(Em breve — link do YouTube será adicionado após a gravação)*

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
Basta abrir o arquivo `frontend/index.html` diretamente no navegador — nenhuma instalação ou dependência externa é necessária:

```bash
xdg-open frontend/index.html
```

> **Compatibilidade:** Compatível com qualquer navegador moderno (Chrome, Firefox, Edge, Safari).

---

## Funcionalidades

| Funcionalidade | Descrição |
|---|---|
| **Mapa interativo por semestres** | Organiza automaticamente as disciplinas em colunas de semestre (camadas topológicas) com curvas suaves em SVG |
| **Explorar disciplina (DFS)** | Ao clicar em uma matéria, destaca todos os **pré-requisitos diretos e indiretos** (DFS no grafo transposto) e tudo o que ela **desbloqueia** (DFS no grafo normal) |
| **Caminho mais curto (BFS)** | Calcula o trajeto com o **menor número de etapas** entre duas disciplinas e destaca o caminho no grafo |
| **Validação de DAG e Ciclos** | Detecta automaticamente dependências circulares impossíveis (`A → B → A`) e alerta no cabeçalho |
| **Componentes Fortemente Conexas** | Quando há ciclo, usa **Kosaraju** para apontar exatamente quais matérias estão presas em dependência mútua |
| **Divisão em 2 Turnos (Bipartição)** | Testa via **2-coloração BFS** se é possível dividir a grade em 2 turnos sem dependência direta no mesmo turno |
| **Edição da grade** | Permite adicionar novas disciplinas, criar ou remover pré-requisitos e restaurar a grade de exemplo |
| **Interface em tela única** | Layout fixo (`100dvh`, sem scroll na página) com painel lateral dividido em 3 abas (*Explorar*, *Semestres* e *Editar*) |

---

## Modelagem do Grafo

O problema é modelado como um **grafo direcionado não ponderado** $G = (V, E)$, onde $n = |V|$ e $m = |E|$:

1. **Vértices ($V$):** Cada vértice representa uma disciplina (`codigo`, `nome`).
2. **Arestas direcionadas ($E$):** Uma aresta $(u, v)$ indica que a disciplina $u$ é **pré-requisito** de $v$.
3. **Lista de Adjacência (`adj`):** Representação principal escolhida por ser mais econômica em memória ($O(n + m)$), já que cada disciplina possui poucos pré-requisitos diretos.
4. **Grafo Transposto (`adj_rev`):** Mantido em paralelo com as arestas invertidas, permitindo consultar todos os pré-requisitos de uma disciplina em $O(n + m)$ e executar a segunda passada do algoritmo de Kosaraju diretamente.
5. **Graus (`in-degree` / `out-degree`):** Indicam, respectivamente, quantos pré-requisitos diretos uma matéria exige e quantas matérias ela libera diretamente.

---

## Algoritmos Implementados (Capítulo 3)

Todos os algoritmos utilizados seguem estritamente o conteúdo do Capítulo 3 da disciplina (sem algoritmos ponderados como Dijkstra):

| Algoritmo / Conceito | Seção | Arquivo | Onde é usado no projeto | Por que usamos |
|---|:---:|---|---|---|
| **Lista de Adjacência e Graus** | 3.1 | `grafo.c` | Armazenamento da grade e resumo da disciplina | Economiza memória em grafos esparsos e fornece pré-requisitos/desbloqueios diretos. |
| **BFS — Menor Caminho** | 3.2 | `bfs.c` | Aba *Explorar* (*Caminho mais curto*) | Em grafos não ponderados, garante o menor número de etapas entre duas disciplinas. |
| **BFS — Componentes Conexas** | 3.2 | `bfs.c` | Aba *Semestres* (métrica de conectividade) | Verifica se a grade forma um bloco único ou possui trilhas isoladas. |
| **Teste de Bipartição (2-Coloração)** | 3.4 | `bipartido.c` | Botão *Ver 2 turnos* no mapa | Verifica se é possível dividir as disciplinas em 2 turnos sem dependência direta no mesmo turno. |
| **DFS — Alcançabilidade e Ciclos** | 3.2 / 3.5 / 3.6 | `dfs.c` | Clique em uma disciplina e validação do topo | Encontra pré-requisitos (transposto), desbloqueios (normal) e detecta ciclos direcionados. |
| **Kosaraju (SCC)** | 3.5 | `kosaraju.c` | Alerta de erro na aba *Semestres* | Identifica exatamente quais disciplinas estão presas em ciclos de dependência mútua. |
| **Ordenação Topológica (Kahn)** | 3.6 | `topologica.c` | Aba *Semestres* e colunas do grafo | Gera uma ordem válida de matrícula e calcula o semestre mínimo de cada disciplina (DAG). |

---

## Complexidade Teórica

Sendo $n = |V|$ o número de disciplinas e $m = |E|$ o número de pré-requisitos:

| Operação / Algoritmo | Tempo | Espaço |
|---|:---:|:---:|
| **Inserção / Remoção de aresta** | $O(\text{grau}(u))$ | $O(1)$ |
| **BFS (Menor caminho / Componentes conexas)** | $O(n + m)$ | $O(n)$ |
| **Teste de Bipartição (2-coloração via BFS)** | $O(n + m)$ | $O(n)$ |
| **DFS (Pré-requisitos / Desbloqueios / Ciclos)** | $O(n + m)$ | $O(n)$ |
| **Kosaraju (Componentes Fortemente Conexas)** | $O(n + m)$ | $O(n)$ |
| **Ordenação Topológica (Kahn + Semestres)** | $O(n + m)$ | $O(n)$ |

---

## Estrutura do Repositório

```text
G15_Grafos_EDA2-2026.2/
├── README.md                   # Documentação completa do projeto
├── .gitignore                  # Arquivos ignorados pelo Git
├── docs/
│   └── RELATORIO_IDEIA.md      # Resumo da proposta e algoritmos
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
│       ├── bipartido.c         # Teste de bipartição / 2-coloração via BFS (3.4)
│       ├── dfs.c               # Alcançabilidade (pré-requisitos/desbloqueios) e ciclos
│       ├── kosaraju.c          # Componentes fortemente conexas - SCC (3.5)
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
> * **Maria Eduarda:** `grafo.c`, `bfs.c`, `bipartido.c` + toda a camada `frontend/` (`index.html`, `styles.css`, `api.js`, `graphRenderer.js`, `app.js`).
> * **Pedro Lucas:** `dfs.c`, `topologica.c`, `kosaraju.c` + integração do backend (`servidor.c`, `main.c`, `Makefile`).

---

## 📸 Capturas de tela

*(Capturas da interface serão adicionadas em `screenshots/` após a integração final.)*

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
- **CORMEN, Thomas H. et al.** *Algoritmos: teoria e prática*. 3. ed. Rio de Janeiro: Elsevier, 2012. Parte VI: Algoritmos em Grafos (Capítulos 22).
