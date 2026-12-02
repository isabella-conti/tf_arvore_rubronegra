#include "rbtree.h"

static bool	salvar_rec(const t_no_fla *no, FILE *fp)
{
	int	marcador;
	int	cor;

	if (no == NULL)
	{
		marcador = -1;
		return (fwrite(&marcador, sizeof(int), 1, fp) == 1);
	}
	cor = 1;
	if (no->cor == VERMELHO)
		cor = 0;
	if (fwrite(&no->chave, sizeof(int), 1, fp) != 1)
		return (false);
	if (fwrite(&cor, sizeof(int), 1, fp) != 1)
		return (false);
	return (salvar_rec(no->esq, fp) && salvar_rec(no->dir, fp));
}

static t_no_fla	*carregar_rec(FILE *fp, t_no_fla *pai, bool *erro)
{
	int			chave;
	int			cor_int;
	t_cor		cor;
	t_no_fla	*no;

	if (fread(&chave, sizeof(int), 1, fp) != 1)
	{
		*erro = true;
		return (NULL);
	}
	if (chave == -1)
		return (NULL);
	if (fread(&cor_int, sizeof(int), 1, fp) != 1)
	{
		*erro = true;
		return (NULL);
	}
	cor = PRETO;
	if (cor_int == 0)
		cor = VERMELHO;
	no = rb_criar_no(chave, cor, pai);
	no->esq = carregar_rec(fp, no, erro);
	no->dir = carregar_rec(fp, no, erro);
	return (no);
}

bool	rb_salvar_binario(const t_arvore_fla *arvore, const char *arquivo)
{
	FILE	*fp;
	bool	ok;

	if (!arvore || !arquivo)
		return (false);
	fp = fopen(arquivo, "wb");
	if (!fp)
		return (false);
	ok = salvar_rec(arvore->raiz, fp);
	fclose(fp);
	return (ok);
}

bool	rb_carregar_binario(t_arvore_fla *arvore, const char *arquivo)
{
	FILE		*fp;
	t_no_fla	*nova_raiz;
	bool		erro;

	if (!arvore || !arquivo)
		return (false);
	fp = fopen(arquivo, "rb");
	if (!fp)
		return (false);
	erro = false;
	nova_raiz = carregar_rec(fp, NULL, &erro);
	fclose(fp);
	if (erro)
	{
		rb_limpar_arvore(arvore);
		return (false);
	}
	rb_limpar_arvore(arvore);
	arvore->raiz = nova_raiz;
	return (true);
}
