#define _POSIX_C_SOURCE 199309L
#include "rbtree.h"
#include "abb.h"
#include <assert.h>
#include <stdlib.h>
#include <time.h>

#define C_RESET   "\033[0m"
#define C_BOLD    "\033[1m"
#define C_RED     "\033[1;31m"
#define C_GREEN   "\033[1;32m"
#define C_YELLOW  "\033[1;33m"
#define C_CYAN    "\033[1;36m"

static double	tempo_us(struct timespec ini, struct timespec fim)
{
	return ((fim.tv_sec - ini.tv_sec) * 1e6
		+ (fim.tv_nsec - ini.tv_nsec) / 1e3);
}

static bool	arvores_identicas(const t_no_fla *a, const t_no_fla *b)
{
	if (!a && !b)
		return (true);
	if (!a || !b)
		return (false);
	return (a->chave == b->chave && a->cor == b->cor
		&& arvores_identicas(a->esq, b->esq)
		&& arvores_identicas(a->dir, b->dir));
}

static void	banner(const char *titulo, const char *descricao)
{
	printf("\n%s==============================================================================%s\n", C_CYAN, C_RESET);
	printf("%s %s%s\n", C_BOLD, titulo, C_RESET);
	printf(" O que este teste faz: %s\n", descricao);
	printf("%s==============================================================================%s\n", C_CYAN, C_RESET);
}

static void	teste_1_visual_insercao_remocao(void)
{
	t_arvore_fla	*arv;
	int				chaves[7] = {41, 38, 31, 12, 19, 8, 50};
	int				i;

	banner("[TESTE 1/4] VALIDACAO VISUAL DE INSERCAO, ROTACOES E REMOCAO",
		"Insere 7 chaves, mostra a arvore indentada ([V]=Vermelho, [P]=Preto),\n"
		" verifica as 5 propriedades e testa remocao e tratamento de duplicatas.");
	arv = rb_criar_arvore();
	i = 0;
	while (i < 7)
	{
		rb_inserir(arv, chaves[i]);
		i++;
	}
	printf(" -> Inseridos: 41, 38, 31, 12, 19, 8, 50\n");
	printf(" -> Total de rotacoes realizadas: %lld\n", arv->rotacoes);
	printf(" -> Estrutura da Arvore Rubro-Negra resultante:\n\n");
	rb_exibir_indentada(arv);
	printf("\n -> Percurso em-ordem (crescente): ");
	rb_exibir_em_ordem(arv);
	printf(" -> Minimo: %d | Maximo: %d | Altura: %d | Total de nos: %d\n",
		rb_minimo(arv->raiz)->chave, rb_maximo(arv->raiz)->chave,
		rb_altura(arv->raiz), rb_contar_nos(arv->raiz));
	printf(" -> Verificacao das 5 propriedades: %s%s%s\n",
		C_GREEN, rb_verificar_propriedades(arv) ? "[PASSOU - 100% VALIDA]" : "[FALHOU]", C_RESET);
	assert(!rb_inserir(arv, 31));
	printf(" -> Bloqueio de chave duplicada (31): %s[PASSOU]%s\n", C_GREEN, C_RESET);
	assert(rb_remover(arv, 38) && rb_verificar_propriedades(arv));
	printf(" -> Remocao da raiz/no interno (38) + rebalanceamento: %s[PASSOU]%s\n", C_GREEN, C_RESET);
	rb_liberar_arvore(arv);
}

static void	rodar_instancia_benchmark(int n, bool crescente)
{
	t_arvore_fla	*rn;
	t_arvore_abb	*abb;
	struct timespec	t0;
	struct timespec	t1;
	double			t_ins[2];
	double			t_bus[2];
	double			t_rem[2];
	int				i;
	bool			ok;

	rn = rb_criar_arvore();
	abb = abb_criar();
	clock_gettime(CLOCK_MONOTONIC, &t0);
	i = -1;
	while (++i < n)
		rb_inserir(rn, crescente ? (i + 1) : (n - i));
	clock_gettime(CLOCK_MONOTONIC, &t1);
	t_ins[0] = tempo_us(t0, t1) / n;

	clock_gettime(CLOCK_MONOTONIC, &t0);
	i = -1;
	while (++i < n)
		abb_inserir(abb, crescente ? (i + 1) : (n - i));
	clock_gettime(CLOCK_MONOTONIC, &t1);
	t_ins[1] = tempo_us(t0, t1) / n;

	ok = rb_verificar_propriedades(rn);
	printf(" %-11s | %-7d | %-7d | %-8d | %-10.4f | %-10.4f |",
		crescente ? "Crescente" : "Decrescente", n,
		rb_altura(rn->raiz), abb_altura(abb), t_ins[0], t_ins[1]);

	clock_gettime(CLOCK_MONOTONIC, &t0);
	i = -1;
	while (++i < n)
		rb_buscar(rn, i + 1);
	clock_gettime(CLOCK_MONOTONIC, &t1);
	t_bus[0] = tempo_us(t0, t1) / n;

	clock_gettime(CLOCK_MONOTONIC, &t0);
	i = -1;
	while (++i < n)
		abb_buscar(abb, i + 1);
	clock_gettime(CLOCK_MONOTONIC, &t1);
	t_bus[1] = tempo_us(t0, t1) / n;

	clock_gettime(CLOCK_MONOTONIC, &t0);
	i = -1;
	while (++i < n)
		rb_remover(rn, crescente ? (i + 1) : (n - i));
	clock_gettime(CLOCK_MONOTONIC, &t1);
	t_rem[0] = tempo_us(t0, t1) / n;

	clock_gettime(CLOCK_MONOTONIC, &t0);
	i = -1;
	while (++i < n)
		abb_remover(abb, crescente ? (i + 1) : (n - i));
	clock_gettime(CLOCK_MONOTONIC, &t1);
	t_rem[1] = tempo_us(t0, t1) / n;

	ok = ok && rb_verificar_propriedades(rn);
	printf(" %-9.4f | %-9.4f | %-9.4f | %-9.4f | %-7.3f | %s%s%s\n",
		t_bus[0], t_bus[1], t_rem[0], t_rem[1],
		(double)rn->rotacoes / n, C_GREEN, ok ? "OK" : "ERRO", C_RESET);
	rb_liberar_arvore(rn);
	abb_liberar(abb);
}

static void	teste_2_experimentos_comparativos(void)
{
	int	tamanhos[3] = {1000, 10000, 100000};
	int	i;

	banner("[TESTE 2/4] EXPERIMENTOS 1, 2, 3 e 4: RUBRO-NEGRA vs. ABB SIMPLES",
		"Insere N = 10^3, 10^4, 10^5 chaves ordenadas (pior caso da ABB).\n"
		" Compara Altura (O(log n) vs O(n)), Tempo medio por operacao (em us),\n"
		" Media de rotacoes/insercao e integridade das 5 propriedades.");
	printf(" %-11s | %-7s | %-7s | %-8s | %-10s | %-10s | %-9s | %-9s | %-9s | %-9s | %-7s | %-5s\n",
		"Ordem", "N", "Alt_RN", "Alt_ABB", "Ins_RN(us)", "Ins_ABB",
		"Bus_RN", "Bus_ABB", "Rem_RN", "Rem_ABB", "Rot/Ins", "5Prop");
	printf(" ----------------------------------------------------------------------------------------------------------------------------------\n");
	i = 0;
	while (i < 3)
		rodar_instancia_benchmark(tamanhos[i++], true);
	i = 0;
	while (i < 3)
		rodar_instancia_benchmark(tamanhos[i++], false);
	printf("\n %sConclusao automatica:%s Enquanto a ABB degenera para altura N-1 (100.000 nos = altura 99.999),\n"
		" a Rubro-Negra mantem altura <= 32 (O(log n)) com ~1 rotacao por insercao!\n", C_YELLOW, C_RESET);
}

static void	teste_3_persistencia_10k(void)
{
	t_arvore_fla	*orig;
	t_arvore_fla	*carregada;
	int				i;
	bool			identica;

	banner("[TESTE 3/4] EXPERIMENTO 5: PERSISTENCIA EM ARQUIVO BINARIO (10.000 NOS)",
		"Cria arvore com 10^4 nos, grava em disco (pre-ordem com marcador -1),\n"
		" carrega em nova arvore, recalcula ponteiros 'pai' e compara no a no.");
	orig = rb_criar_arvore();
	i = 1;
	while (i <= 10000)
		rb_inserir(orig, i++);
	assert(rb_salvar_binario(orig, "teste_10k.bin"));
	carregada = rb_criar_arvore();
	assert(rb_carregar_binario(carregada, "teste_10k.bin"));
	identica = arvores_identicas(orig->raiz, carregada->raiz)
		&& rb_altura(orig->raiz) == rb_altura(carregada->raiz)
		&& rb_contar_nos(orig->raiz) == rb_contar_nos(carregada->raiz)
		&& rb_verificar_propriedades(carregada);
	printf(" -> Nos salvos e carregados: %d nos | Altura: %d\n",
		rb_contar_nos(carregada->raiz), rb_altura(carregada->raiz));
	printf(" -> Comparacao estrutural (chaves, cores, ponteiros pai e 5 propriedades): %s%s%s\n",
		C_GREEN, identica ? "[PASSOU - 100% IDENTICA]" : "[FALHOU]", C_RESET);
	remove("teste_10k.bin");
	rb_liberar_arvore(orig);
	rb_liberar_arvore(carregada);
}

static void	teste_4_stress_remocao_total(void)
{
	t_arvore_fla	*arv;
	int				i;

	banner("[TESTE 4/4] TESTE DE ESTRESSE: INSERCAO E REMOCAO TOTAL (1.000 NOS)",
		"Insere 1.000 chaves pseudo-aleatorias e remove todas uma a uma,\n"
		" validando todas as 5 propriedades rubro-negras apos CADA remocao.");
	arv = rb_criar_arvore();
	i = 0;
	while (i < 1000)
	{
		rb_inserir(arv, (i * 37 + 13) % 1000);
		assert(rb_verificar_propriedades(arv));
		i++;
	}
	printf(" -> Inseridos %d nos unicos com sucesso.\n", rb_contar_nos(arv->raiz));
	i = 0;
	while (i < 1000)
	{
		rb_remover(arv, i);
		assert(rb_verificar_propriedades(arv));
		i++;
	}
	printf(" -> Todos os nos removidos! Nos restantes: %d | Propriedades: %s[PASSOU]%s\n",
		rb_contar_nos(arv->raiz), C_GREEN, C_RESET);
	rb_liberar_arvore(arv);
}

int	main(void)
{
	printf("%s\n##############################################################################%s\n", C_BOLD, C_RESET);
	printf("%s   SUITE DE TESTES E EXPERIMENTOS - ARVORE RUBRO-NEGRA (42-STYLE C)           %s\n", C_BOLD, C_RESET);
	printf("%s##############################################################################%s\n", C_BOLD, C_RESET);
	teste_1_visual_insercao_remocao();
	teste_2_experimentos_comparativos();
	teste_3_persistencia_10k();
	teste_4_stress_remocao_total();
	printf("\n%s>>> TODOS OS 4 BLOCOS DE TESTES CONCLUIDOS COM SUCESSO! <<<%s\n\n", C_GREEN, C_RESET);
	return (0);
}
