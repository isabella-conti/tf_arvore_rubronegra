#include "rbtree.h"

static void	corrigir_esq(t_arvore_fla *arvore, t_no_fla **z, t_no_fla *avo)
{
	t_no_fla	*tio;

	tio = avo->dir;
	if (tio != NULL && tio->cor == VERMELHO)
	{
		(*z)->pai->cor = PRETO;
		tio->cor = PRETO;
		avo->cor = VERMELHO;
		*z = avo;
	}
	else
	{
		if (*z == (*z)->pai->dir)
		{
			*z = (*z)->pai;
			rb_rotacao_esquerda(arvore, *z);
		}
		(*z)->pai->cor = PRETO;
		avo->cor = VERMELHO;
		rb_rotacao_direita(arvore, avo);
	}
}

static void	corrigir_dir(t_arvore_fla *arvore, t_no_fla **z, t_no_fla *avo)
{
	t_no_fla	*tio;

	tio = avo->esq;
	if (tio != NULL && tio->cor == VERMELHO)
	{
		(*z)->pai->cor = PRETO;
		tio->cor = PRETO;
		avo->cor = VERMELHO;
		*z = avo;
	}
	else
	{
		if (*z == (*z)->pai->esq)
		{
			*z = (*z)->pai;
			rb_rotacao_direita(arvore, *z);
		}
		(*z)->pai->cor = PRETO;
		avo->cor = VERMELHO;
		rb_rotacao_esquerda(arvore, avo);
	}
}

static void	corrigir_insercao(t_arvore_fla *arvore, t_no_fla *z)
{
	t_no_fla	*avo;

	while (z->pai != NULL && z->pai->cor == VERMELHO)
	{
		avo = z->pai->pai;
		if (!avo)
			break ;
		if (z->pai == avo->esq)
			corrigir_esq(arvore, &z, avo);
		else
			corrigir_dir(arvore, &z, avo);
	}
	if (arvore->raiz != NULL)
		arvore->raiz->cor = PRETO;
}

bool	rb_inserir(t_arvore_fla *arvore, int chave)
{
	t_no_fla	*y;
	t_no_fla	*x;
	t_no_fla	*z;

	y = NULL;
	x = arvore->raiz;
	while (x != NULL)
	{
		y = x;
		if (chave == x->chave)
			return (false);
		if (chave < x->chave)
			x = x->esq;
		else
			x = x->dir;
	}
	z = rb_criar_no(chave, VERMELHO, y);
	if (y == NULL)
		arvore->raiz = z;
	else if (chave < y->chave)
		y->esq = z;
	else
		y->dir = z;
	corrigir_insercao(arvore, z);
	return (true);
}
