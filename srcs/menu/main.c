#include "rbtree.h"
#include <stdlib.h>
#include <string.h>

static void	limpar_buffer(void)
{
	int	c;

	c = getchar();
	while (c != '\n' && c != EOF)
		c = getchar();
}

static void	exibir_menu(void)
{
	printf("\n===== ARVORE RUBRO-NEGRA =====\n");
	printf("1. Inserir chave\n");
	printf("2. Buscar chave\n");
	printf("3. Remover chave\n");
	printf("4. Exibir em-ordem\n");
	printf("5. Exibir arvore (indentada)\n");
	printf("6. Minimo e Maximo\n");
	printf("7. Altura e numero de nos\n");
	printf("8. Verificar propriedades\n");
	printf("9. Salvar em arquivo binario\n");
	printf("10. Carregar de arquivo binario\n");
	printf("0. Sair\n");
	printf("Escolha uma opcao: ");
}

static void	acao_inserir_buscar_remover(t_arvore_fla *arv, int op)
{
	int			chave;
	t_no_fla	*res;

	printf("Digite a chave inteira: ");
	if (scanf("%d", &chave) != 1)
	{
		printf("Entrada invalida.\n");
		return (limpar_buffer());
	}
	limpar_buffer();
	if (op == 1 && rb_inserir(arv, chave))
		printf("Chave %d inserida com sucesso.\n", chave);
	else if (op == 1)
		printf("Aviso: A chave %d ja existe na arvore.\n", chave);
	else if (op == 2)
	{
		res = rb_buscar(arv, chave);
		if (res)
			printf("Chave %d ENCONTRADA (Cor: %s).\n", chave,
				res->cor == VERMELHO ? "VERMELHO" : "PRETO");
		else
			printf("Chave %d NAO encontrada.\n", chave);
	}
	else if (op == 3 && rb_remover(arv, chave))
		printf("Chave %d removida com sucesso.\n", chave);
	else if (op == 3)
		printf("Aviso: A chave %d nao existe na arvore.\n", chave);
}

static void	acao_arquivo(t_arvore_fla *arv, int op)
{
	char	arq[256];

	printf("Digite o nome do arquivo binario (ex: arvore.bin): ");
	if (!fgets(arq, sizeof(arq), stdin))
		return ;
	arq[strcspn(arq, "\r\n")] = '\0';
	if (op == 9 && rb_salvar_binario(arv, arq))
		printf("Arvore salva com sucesso em '%s'.\n", arq);
	else if (op == 9)
		printf("Erro ao salvar a arvore em '%s'.\n", arq);
	else if (op == 10 && rb_carregar_binario(arv, arq))
		printf("Arvore carregada com sucesso de '%s'.\n", arq);
	else if (op == 10)
		printf("Erro ao carregar a arvore de '%s'.\n", arq);
}

static void	processar_opcao(t_arvore_fla *arv, int op)
{
	if (op >= 1 && op <= 3)
		acao_inserir_buscar_remover(arv, op);
	else if (op == 4)
		rb_exibir_em_ordem(arv);
	else if (op == 5)
		rb_exibir_indentada(arv);
	else if (op == 6 && arv->raiz)
		printf("Minimo: %d | Maximo: %d\n",
			rb_minimo(arv->raiz)->chave, rb_maximo(arv->raiz)->chave);
	else if (op == 6)
		printf("A arvore esta vazia.\n");
	else if (op == 7)
		printf("Altura: %d | Numero de nos: %d\n",
			rb_altura(arv->raiz), rb_contar_nos(arv->raiz));
	else if (op == 8 && rb_verificar_propriedades(arv))
		printf("VALIDA: Todas as 5 propriedades foram satisfeitas.\n");
	else if (op == 8)
		printf("INVALIDA: Violacao detectada nas propriedades!\n");
	else if (op == 9 || op == 10)
		acao_arquivo(arv, op);
	else
		printf("Opcao invalida! Escolha entre 0 e 10.\n");
}

int	main(void)
{
	t_arvore_fla	*arvore;
	int				opcao;

	arvore = rb_criar_arvore();
	while (1)
	{
		exibir_menu();
		if (scanf("%d", &opcao) != 1)
		{
			printf("Entrada invalida. Digite um numero.\n");
			limpar_buffer();
			continue ;
		}
		limpar_buffer();
		if (opcao == 0)
		{
			rb_liberar_arvore(arvore);
			printf("Memoria liberada. Encerrando programa...\n");
			return (0);
		}
		processar_opcao(arvore, opcao);
	}
}
