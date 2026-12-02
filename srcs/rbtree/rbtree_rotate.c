#include "rbtree.h"

void	rb_rotacao_esquerda(t_arvore_fla *arvore, t_no_fla *x)
{
	t_no_fla	*y;

	if (!arvore || !x || !x->dir)
		return ;
	y = x->dir;
	x->dir = y->esq;
	if (y->esq != NULL)
		y->esq->pai = x;
	y->pai = x->pai;
	if (x->pai == NULL)
		arvore->raiz = y;
	else if (x == x->pai->esq)
		x->pai->esq = y;
	else
		x->pai->dir = y;
	y->esq = x;
	x->pai = y;
	arvore->rotacoes++;
}

void	rb_rotacao_direita(t_arvore_fla *arvore, t_no_fla *y)
{
	t_no_fla	*x;

	if (!arvore || !y || !y->esq)
		return ;
	x = y->esq;
	y->esq = x->dir;
	if (x->dir != NULL)
		x->dir->pai = y;
	x->pai = y->pai;
	if (y->pai == NULL)
		arvore->raiz = x;
	else if (y == y->pai->dir)
		y->pai->dir = x;
	else
		y->pai->esq = x;
	x->dir = y;
	y->pai = x;
	arvore->rotacoes++;
}
