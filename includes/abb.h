#ifndef ABB_H
# define ABB_H

# include <stdbool.h>

typedef struct s_no_abb	t_no_abb;

struct s_no_abb
{
	int			chave;
	t_no_abb	*esq;
	t_no_abb	*dir;
};

typedef struct s_arvore_abb
{
	t_no_abb	*raiz;
}	t_arvore_abb;

t_arvore_abb	*abb_criar(void);
void			abb_liberar(t_arvore_abb *abb);
bool			abb_inserir(t_arvore_abb *abb, int chave);
t_no_abb		*abb_buscar(const t_arvore_abb *abb, int chave);
bool			abb_remover(t_arvore_abb *abb, int chave);
int				abb_altura(const t_arvore_abb *abb);

#endif