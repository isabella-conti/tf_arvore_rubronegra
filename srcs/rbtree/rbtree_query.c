#include "rbtree.h"

t_no_fla	*rb_buscar(const t_arvore_fla *arvore, int chave)
{
	t_no_fla	*atual;

	if (!arvore)
		return (NULL);
	atual = arvore->raiz;
	while (atual != NULL)
	{
		if (chave == atual->chave)
			return (atual);
		if (chave < atual->chave)
			atual = atual->esq;
		else
			atual = atual->dir;
	}
	return (NULL);
}

t_no_fla	*rb_minimo(t_no_fla *no)
{
	if (!no)
		return (NULL);
	while (no->esq != NULL)
		no = no->esq;
	return (no);
}

t_no_fla	*rb_maximo(t_no_fla *no)
{
	if (!no)
		return (NULL);
	while (no->dir != NULL)
		no = no->dir;
	return (no);
}

int	rb_altura(const t_no_fla *no)
{
	int	alt_esq;
	int	alt_dir;

	if (no == NULL)
		return (-1);
	alt_esq = rb_altura(no->esq);
	alt_dir = rb_altura(no->dir);
	if (alt_esq > alt_dir)
		return (1 + alt_esq);
	return (1 + alt_dir);
}

int	rb_contar_nos(const t_no_fla *no)
{
	if (no == NULL)
		return (0);
	return (1 + rb_contar_nos(no->esq) + rb_contar_nos(no->dir));
}
