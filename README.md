# Trabalho Final - Árvore Rubro-Negra (42 School Style)

Implementação modular em C (`-Wall -Wextra -Werror -std=c11`) seguindo a arquitetura e organização da **42 School**.

## Arquitetura do Projeto
```text
.
├── includes/
│   ├── rbtree.h           # Protótipos e structs (t_no_fla, t_arvore_fla, t_cor)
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
│       └── main.c          # Menu interativo padronizado (0 a 10)
├── tests/
│   └── testes.c            # Suíte visual de testes e benchmark (Seções 7 e 8)
└── Makefile                # Regras all, clean, fclean, re, run, bench
```

## Como Compilar e Executar
```bash
make          # Compila ./menu e ./testes com -Wall -Wextra -Werror
./testes      # Roda os testes visuais e os experimentos obrigatórios
./menu        # Abre o menu interativo
make fclean   # Remove objetos e binários
```
