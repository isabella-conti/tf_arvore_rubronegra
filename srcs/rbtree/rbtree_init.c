#include "rbtree.h"
#include <stdlib.h>

static void	liberar_nos_rec(t_no_fla *no)
{
	if (!no)
		return ;
	liberar_nos_rec(no->esq);
	liberar_nos_rec(no->dir);
	free(no);
}

t_no_fla	*rb_criar_no(int chave, t_cor cor, t_no_fla *pai)
{
	t_no_fla	*novo;

	novo = (t_no_fla *)malloc(sizeof(t_no_fla));
	if (!novo)
	{
		fprintf(stderr, "Erro fatal: falha de alocacao de memoria.\n");
		exit(EXIT_FAILURE);
	}
	novo->chave = chave;
	novo->cor = cor;
	novo->esq = NULL;
	novo->dir = NULL;
	novo->pai = pai;
	return (novo);
}

t_arvore_fla	*rb_criar_arvore(void)
{
	t_arvore_fla	*arvore;

	arvore = (t_arvore_fla *)malloc(sizeof(t_arvore_fla));
	if (!arvore)
	{
		fprintf(stderr, "Erro fatal: falha de alocacao de memoria.\n");
		exit(EXIT_FAILURE);
	}
	arvore->raiz = NULL;
	arvore->rotacoes = 0;
	return (arvore);
}

void	rb_limpar_arvore(t_arvore_fla *arvore)
{
	if (!arvore)
		return ;
	liberar_nos_rec(arvore->raiz);
	arvore->raiz = NULL;
	arvore->rotacoes = 0;
}

void	rb_liberar_arvore(t_arvore_fla *arvore)
{
	if (!arvore)
		return ;
	rb_limpar_arvore(arvore);
	free(arvore);
}
