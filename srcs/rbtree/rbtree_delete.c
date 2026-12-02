#include "rbtree.h"
#include <stdlib.h>

static t_cor	obter_cor(t_no_fla *no)
{
	if (no == NULL)
		return (PRETO);
	return (no->cor);
}

static void	transplantar(t_arvore_fla *arvore, t_no_fla *u, t_no_fla *v)
{
	if (u->pai == NULL)
		arvore->raiz = v;
	else if (u == u->pai->esq)
		u->pai->esq = v;
	else
		u->pai->dir = v;
	if (v != NULL)
		v->pai = u->pai;
}

static void	fix_rem_esq(t_arvore_fla *arv, t_no_fla **x, t_no_fla **pai)
{
	t_no_fla	*w;

	w = (*pai)->dir;
	if (obter_cor(w) == VERMELHO)
	{
		w->cor = PRETO;
		(*pai)->cor = VERMELHO;
		rb_rotacao_esquerda(arv, *pai);
		w = (*pai)->dir;
	}
	if (!w || (obter_cor(w->esq) == PRETO && obter_cor(w->dir) == PRETO))
	{
		if (w)
			w->cor = VERMELHO;
		*x = *pai;
		*pai = (*x)->pai;
		return ;
	}
	if (obter_cor(w->dir) == PRETO)
	{
		if (w->esq)
			w->esq->cor = PRETO;
		w->cor = VERMELHO;
		rb_rotacao_direita(arv, w);
		w = (*pai)->dir;
	}
	w->cor = (*pai)->cor;
	(*pai)->cor = PRETO;
	if (w->dir)
		w->dir->cor = PRETO;
	rb_rotacao_esquerda(arv, *pai);
	*x = arv->raiz;
	*pai = NULL;
}

static void	fix_rem_dir(t_arvore_fla *arv, t_no_fla **x, t_no_fla **pai)
{
	t_no_fla	*w;

	w = (*pai)->esq;
	if (obter_cor(w) == VERMELHO)
	{
		w->cor = PRETO;
		(*pai)->cor = VERMELHO;
		rb_rotacao_direita(arv, *pai);
		w = (*pai)->esq;
	}
	if (!w || (obter_cor(w->dir) == PRETO && obter_cor(w->esq) == PRETO))
	{
		if (w)
			w->cor = VERMELHO;
		*x = *pai;
		*pai = (*x)->pai;
		return ;
	}
	if (obter_cor(w->esq) == PRETO)
	{
		if (w->dir)
			w->dir->cor = PRETO;
		w->cor = VERMELHO;
		rb_rotacao_esquerda(arv, w);
		w = (*pai)->esq;
	}
	w->cor = (*pai)->cor;
	(*pai)->cor = PRETO;
	if (w->esq)
		w->esq->cor = PRETO;
	rb_rotacao_direita(arv, *pai);
	*x = arv->raiz;
	*pai = NULL;
}

static void	corrigir_remocao(t_arvore_fla *arvore, t_no_fla *x, t_no_fla *pai)
{
	while (x != arvore->raiz && obter_cor(x) == PRETO)
	{
		if (x == pai->esq)
			fix_rem_esq(arvore, &x, &pai);
		else
			fix_rem_dir(arvore, &x, &pai);
	}
	if (x != NULL)
		x->cor = PRETO;
}

bool	rb_remover(t_arvore_fla *arvore, int chave)
{
	t_no_fla	*z;
	t_no_fla	*y;
	t_no_fla	*x;
	t_no_fla	*x_pai;
	t_cor		cor_orig;

	z = rb_buscar(arvore, chave);
	if (!z)
		return (false);
	y = z;
	cor_orig = y->cor;
	if (z->esq == NULL)
	{
		x = z->dir;
		x_pai = z->pai;
		transplantar(arvore, z, z->dir);
	}
	else if (z->dir == NULL)
	{
		x = z->esq;
		x_pai = z->pai;
		transplantar(arvore, z, z->esq);
	}
	else
	{
		y = rb_minimo(z->dir);
		cor_orig = y->cor;
		x = y->dir;
		x_pai = y;
		if (y->pai != z)
		{
			x_pai = y->pai;
			transplantar(arvore, y, y->dir);
			y->dir = z->dir;
			y->dir->pai = y;
		}
		transplantar(arvore, z, y);
		y->esq = z->esq;
		y->esq->pai = y;
		y->cor = z->cor;
	}
	free(z);
	if (cor_orig == PRETO)
		corrigir_remocao(arvore, x, x_pai);
	return (true);
}
