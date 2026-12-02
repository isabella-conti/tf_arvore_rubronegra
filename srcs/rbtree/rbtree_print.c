#include "rbtree.h"

static void	em_ordem_rec(const t_no_fla *no)
{
	if (no == NULL)
		return ;
	em_ordem_rec(no->esq);
	printf("%d ", no->chave);
	em_ordem_rec(no->dir);
}

static void	indentada_rec(const t_no_fla *no, int nivel)
{
	int		i;
	char	cor_letra;

	if (no == NULL)
		return ;
	indentada_rec(no->dir, nivel + 1);
	i = 0;
	while (i < nivel)
	{
		printf("    ");
		i++;
	}
	cor_letra = 'P';
	if (no->cor == VERMELHO)
		cor_letra = 'V';
	printf("%d [%c]\n", no->chave, cor_letra);
	indentada_rec(no->esq, nivel + 1);
}

void	rb_exibir_em_ordem(const t_arvore_fla *arvore)
{
	if (!arvore || arvore->raiz == NULL)
	{
		printf("(Arvore vazia)\n");
		return ;
	}
	em_ordem_rec(arvore->raiz);
	printf("\n");
}

void	rb_exibir_indentada(const t_arvore_fla *arvore)
{
	if (!arvore || arvore->raiz == NULL)
	{
		printf("(Arvore vazia)\n");
		return ;
	}
	indentada_rec(arvore->raiz, 0);
}
