#include "rbtree.h"

static bool	checar_ponteiros_e_cor(const t_no_fla *no)
{
	if (no->cor != VERMELHO && no->cor != PRETO)
		return (false);
	if (no->cor == VERMELHO)
	{
		if (no->esq && no->esq->cor == VERMELHO)
			return (false);
		if (no->dir && no->dir->cor == VERMELHO)
			return (false);
	}
	if (no->esq && (no->esq->chave >= no->chave || no->esq->pai != no))
		return (false);
	if (no->dir && (no->dir->chave <= no->chave || no->dir->pai != no))
		return (false);
	return (true);
}

static int	verificar_rec(const t_no_fla *no)
{
	int	negra_esq;
	int	negra_dir;

	if (no == NULL)
		return (1);
	if (!checar_ponteiros_e_cor(no))
		return (-1);
	negra_esq = verificar_rec(no->esq);
	negra_dir = verificar_rec(no->dir);
	if (negra_esq == -1 || negra_dir == -1 || negra_esq != negra_dir)
		return (-1);
	if (no->cor == PRETO)
		return (negra_esq + 1);
	return (negra_esq);
}

bool	rb_verificar_propriedades(const t_arvore_fla *arvore)
{
	if (!arvore)
		return (false);
	if (arvore->raiz == NULL)
		return (true);
	if (arvore->raiz->cor != PRETO || arvore->raiz->pai != NULL)
		return (false);
	return (verificar_rec(arvore->raiz) != -1);
}
