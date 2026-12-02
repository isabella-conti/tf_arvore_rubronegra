#ifndef RBTREE_H
# define RBTREE_H

# include <stdbool.h>
# include <stdio.h>

typedef enum Cor		Cor;
typedef struct NoFLA	NoFLA;
typedef NoFLA			t_no_fla;
typedef Cor				t_cor;

enum Cor
{
	VERMELHO = 0,
	PRETO = 1
};

struct NoFLA
{
	int		chave;
	Cor		cor;
	NoFLA	*esq;
	NoFLA	*dir;
	NoFLA	*pai;
};

typedef struct s_arvore_fla
{
	t_no_fla	*raiz;
	long long	rotacoes;
}	t_arvore_fla;

/* rbtree_init.c */
t_arvore_fla	*rb_criar_arvore(void);
t_no_fla		*rb_criar_no(int chave, t_cor cor, t_no_fla *pai);
void			rb_limpar_arvore(t_arvore_fla *arvore);
void			rb_liberar_arvore(t_arvore_fla *arvore);

/* rbtree_rotate.c */
void			rb_rotacao_esquerda(t_arvore_fla *arvore, t_no_fla *x);
void			rb_rotacao_direita(t_arvore_fla *arvore, t_no_fla *y);

/* rbtree_insert.c */
bool			rb_inserir(t_arvore_fla *arvore, int chave);

/* rbtree_delete.c */
bool			rb_remover(t_arvore_fla *arvore, int chave);

/* rbtree_query.c */
t_no_fla		*rb_buscar(const t_arvore_fla *arvore, int chave);
t_no_fla		*rb_minimo(t_no_fla *no);
t_no_fla		*rb_maximo(t_no_fla *no);
int				rb_altura(const t_no_fla *no);
int				rb_contar_nos(const t_no_fla *no);

/* rbtree_print.c */
void			rb_exibir_em_ordem(const t_arvore_fla *arvore);
void			rb_exibir_indentada(const t_arvore_fla *arvore);

/* rbtree_verify.c */
bool			rb_verificar_propriedades(const t_arvore_fla *arvore);

/* rbtree_io.c */
bool			rb_salvar_binario(const t_arvore_fla *arvore, const char *arquivo);
bool			rb_carregar_binario(t_arvore_fla *arvore, const char *arquivo);

# define rotacao_esquerda rb_rotacao_esquerda
# define rotacao_direita rb_rotacao_direita

#endif