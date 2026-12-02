# Trabalho Final - Árvore Rubro-Negra (Árvore Flamenguista)

**Autores:**
* Isabella Ribeiro Conti de Freitas — 2026001463
* Felipe de Oliveira Varga — 2026002200

**Disciplina:** Algoritmos e Programação I (STCO01) — Bacharelado em Sistemas de Informação (UNIFEI)  
**Professor:** Sávio S. Dias[cite: 1]

---

## Sobre o Projeto

Implementação modular em **C puro (`C11`)** de uma **Árvore Rubro-Negra** auto-balanceada (`struct NoFLA`), garantindo complexidade $O(\log n)$ no pior caso para inserção, busca e remoção, além de persistência em arquivo binário e suíte automatizada de testes e benchmarks comparativos contra uma Árvore Binária de Busca (ABB) simples[cite: 1, 2, 3].

### Funcionalidades Implementadas
* **Operações Fundamentais:** Inserção com balanceamento (recoloração e rotações), busca, remoção com rebalanceamento (casos 1 a 4), mínimo, máximo, altura e contagem de nós.
* **Visualização:** Percurso em-ordem (crescente) e exibição hierárquica indentada indicando a cor de cada nó (`[V]` para Vermelho e `[P]` para Preto).
* **Auditoria das 5 Propriedades:** Verificação automática de cores, raiz preta, folhas `NULL` pretas, ausência de nós vermelhos consecutivos, igualdade de altura negra em todos os caminhos e integridade dos ponteiros `pai`[cite: 1, 2].
* **Persistência Binária:** Serialização e desserialização em pré-ordem com marcador `-1` para ponteiros `NULL` e reconstrução automática dos ponteiros `pai`.
* **Experimentação Comparativa:** Benchmark automatizado comparando altura, tempo médio por operação (em $\mu\text{s}$), média de rotações por inserção e integridade estrutural entre a Árvore Rubro-Negra e uma ABB comum para $N = 10^3, 10^4, 10^5$ chaves em ordem crescente e decrescente[cite: 3].

---

## Arquitetura do Projeto

```text
.
├── includes/
│   ├── rbtree.h           # Protótipos e structs (NoFLA, Cor, t_arvore_fla)
│   └── abb.h              # Protótipos da ABB iterativa de comparação
├── srcs/
│   ├── rbtree/
│   │   ├── rbtree_init.c   # Alocação, limpeza e liberação de memória
│   │   ├── rbtree_rotate.c # Rotações à esquerda e à direita
│   │   ├── rbtree_insert.c # Inserção e balanceamento (casos 1, 2 e 3)
│   │   ├── rbtree_delete.c # Remoção e rebalanceamento (casos 1 a 4)
│   │   ├── rbtree_query.c  # Busca, mínimo, máximo, altura e contagem
│   │   ├── rbtree_print.c  # Exibição em-ordem e indentada [V/P]
│   │   ├── rbtree_verify.c # Validação das 5 propriedades rubro-negras
│   │   └── rbtree_io.c     # Serialização e desserialização binária
│   ├── abb/
│   │   └── abb.c           # Árvore Binária de Busca simples iterativa
│   └── menu/
│       └── main.c          # Menu interativo padronizado (opções 0 a 10)
├── tests/
│   └── testes.c            # Suíte visual de testes e benchmark (Seções 7 e 8)
└── Makefile                # Regras all, clean, fclean, re, run, bench