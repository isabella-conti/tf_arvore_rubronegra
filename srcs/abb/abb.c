#include "abb.h"
#include <stdio.h>
#include <stdlib.h>

static t_no_abb	*criar_no_abb(int chave)
{
	t_no_abb	*novo;

	novo = (t_no_abb *)malloc(sizeof(t_no_abb));
	if (!novo)
		exit(EXIT_FAILURE);
	novo->chave = chave;
	novo->esq = NULL;
	novo->dir = NULL;
	return (novo);
}

t_arvore_abb	*abb_criar(void)
{
	t_arvore_abb	*abb;

	abb = (t_arvore_abb *)malloc(sizeof(t_arvore_abb));
	if (!abb)
		exit(EXIT_FAILURE);
	abb->raiz = NULL;
	return (abb);
}

void	abb_liberar(t_arvore_abb *abb)
{
	t_no_abb	**pilha;
	t_no_abb	*atual;
	int			cap;
	int			topo;

	if (!abb)
		return ;
	if (!abb->raiz)
		return (free(abb));
	cap = 1024;
	topo = 0;
	pilha = (t_no_abb **)malloc(cap * sizeof(t_no_abb *));
	pilha[topo++] = abb->raiz;
	while (topo > 0)
	{
		atual = pilha[--topo];
		if (atual->esq)
		{
			if (topo == cap)
			{
				cap *= 2;
				pilha = (t_no_abb **)realloc(pilha, cap * sizeof(t_no_abb *));
			}
			pilha[topo++] = atual->esq;
		}
		if (atual->dir)
		{
			if (topo == cap)
			{
				cap *= 2;
				pilha = (t_no_abb **)realloc(pilha, cap * sizeof(t_no_abb *));
			}
			pilha[topo++] = atual->dir;
		}
		free(atual);
	}
	free(pilha);
	free(abb);
}

bool	abb_inserir(t_arvore_abb *abb, int chave)
{
	t_no_abb	*pai;
	t_no_abb	*atual;

	pai = NULL;
	atual = abb->raiz;
	while (atual != NULL)
	{
		pai = atual;
		if (chave == atual->chave)
			return (false);
		if (chave < atual->chave)
			atual = atual->esq;
		else
			atual = atual->dir;
	}
	if (pai == NULL)
		abb->raiz = criar_no_abb(chave);
	else if (chave < pai->chave)
		pai->esq = criar_no_abb(chave);
	else
		pai->dir = criar_no_abb(chave);
	return (true);
}

t_no_abb	*abb_buscar(const t_arvore_abb *abb, int chave)
{
	t_no_abb	*atual;

	if (!abb)
		return (NULL);
	atual = abb->raiz;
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

static void	remover_dois_filhos(t_no_abb *atual)
{
	t_no_abb	*pai_suc;
	t_no_abb	*suc;

	pai_suc = atual;
	suc = atual->dir;
	while (suc->esq != NULL)
	{
		pai_suc = suc;
		suc = suc->esq;
	}
	atual->chave = suc->chave;
	if (pai_suc->esq == suc)
		pai_suc->esq = suc->dir;
	else
		pai_suc->dir = suc->dir;
	free(suc);
}

bool	abb_remover(t_arvore_abb *abb, int chave)
{
	t_no_abb	*pai;
	t_no_abb	*atual;
	t_no_abb	*filho;

	pai = NULL;
	atual = abb->raiz;
	while (atual != NULL && atual->chave != chave)
	{
		pai = atual;
		if (chave < atual->chave)
			atual = atual->esq;
		else
			atual = atual->dir;
	}
	if (!atual)
		return (false);
	if (!atual->esq || !atual->dir)
	{
		filho = atual->dir;
		if (atual->esq)
			filho = atual->esq;
		if (!pai)
			abb->raiz = filho;
		else if (pai->esq == atual)
			pai->esq = filho;
		else
			pai->dir = filho;
		free(atual);
	}
	else
		remover_dois_filhos(atual);
	return (true);
}

int	abb_altura(const t_arvore_abb *abb)
{
	t_no_abb	**fila;
	t_no_abb	*no;
	int			cap;
	int			ini;
	int			fim;
	int			alt;
	int			nivel;

	if (!abb || !abb->raiz)
		return (-1);
	cap = 1024;
	fila = (t_no_abb **)malloc(cap * sizeof(t_no_abb *));
	ini = 0;
	fim = 0;
	fila[fim++] = abb->raiz;
	alt = -1;
	while (ini < fim)
	{
		nivel = fim - ini;
		alt++;
		while (nivel-- > 0)
		{
			no = fila[ini++];
			if (no->esq)
			{
				if (fim == cap)
				{
					cap *= 2;
					fila = (t_no_abb **)realloc(fila, cap * sizeof(t_no_abb *));
				}
				fila[fim++] = no->esq;
			}
			if (no->dir)
			{
				if (fim == cap)
				{
					cap *= 2;
					fila = (t_no_abb **)realloc(fila, cap * sizeof(t_no_abb *));
				}
				fila[fim++] = no->dir;
			}
		}
	}
	free(fila);
	return (alt);
}
