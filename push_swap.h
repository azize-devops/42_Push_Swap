/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

/*
** stdlib.h: malloc, free, exit      unistd.h: write
** Only functions allowed by the subject are used.
*/

/*
** Operation ids: position of each operation in t_ps.counts (--bench).
*/
# define OP_SA 0
# define OP_SB 1
# define OP_SS 2
# define OP_PA 3
# define OP_PB 4
# define OP_RA 5
# define OP_RB 6
# define OP_RR 7
# define OP_RRA 8
# define OP_RRB 9
# define OP_RRR 10
# define OP_COUNT 11

/*
** Strategy ids. STRAT_NONE means "no selector given yet"; it becomes
** STRAT_ADAPTIVE after parsing (default behaviour of the subject).
*/
# define STRAT_NONE 0
# define STRAT_SIMPLE 1
# define STRAT_MEDIUM 2
# define STRAT_COMPLEX 3
# define STRAT_ADAPTIVE 4

/*
** int limits written by hand (as long) to check overflow while parsing.
*/
# define INT_MAX_VALUE 2147483647L
# define INT_MIN_VALUE -2147483648L

/*
** One node of a stack.
** content: the real value given by the user.
** index:   its rank among all values (0 = smallest), set by
**          assign_indexes and used by the algorithms.
** Changes: index was added; the old code had only content.
*/
typedef struct s_list
{
	int				content;
	int				index;
	struct s_list	*next;
}	t_list;

/*
** Whole program state, passed as one pointer to every function.
** a, b:            the two stacks (top = first node).
** size:            number of values given.
** strategy:        selector chosen by the user (or adaptive).
** used:            algorithm really run (differs only for adaptive).
** bench:           1 if --bench was given.
** mistakes, pairs: disorder = mistakes / pairs, measured before sorting.
** counts:          how many times each operation was printed.
** Changes: replaces the old t_main (a, b, flags) and the unused
** t_counter; defined in the header because the Norm forbids structure
** declarations in .c files (the old main.c declared them there).
*/
typedef struct s_ps
{
	t_list	*a;
	t_list	*b;
	int		size;
	int		strategy;
	int		used;
	int		bench;
	long	mistakes;
	long	pairs;
	int		counts[OP_COUNT];
}	t_ps;

void	log_op(t_ps *ps, int op, char *name);
void	sa(t_ps *ps);
void	sb(t_ps *ps);
void	ss(t_ps *ps);
void	pa(t_ps *ps);
void	pb(t_ps *ps);
void	ra(t_ps *ps);
void	rb(t_ps *ps);
void	rr(t_ps *ps);
void	rra(t_ps *ps);
void	rrb(t_ps *ps);
void	rrr(t_ps *ps);

void	parse_args(t_ps *ps, int argc, char **argv);

void	stack_add_back(t_ps *ps, int value);
int		stack_size(t_list *stack);
int		is_sorted(t_list *stack);
void	assign_indexes(t_list *stack);
void	free_stack(t_list **stack);

int		find_min_pos(t_list *stack);
int		find_max_pos(t_list *stack);
void	rotate_a_to_top(t_ps *ps, int pos);
void	rotate_b_to_top(t_ps *ps, int pos);

void	compute_disorder(t_ps *ps);
void	sort_three(t_ps *ps);
void	sort_simple(t_ps *ps);
void	sort_medium(t_ps *ps);
void	sort_complex(t_ps *ps);
void	run_strategy(t_ps *ps);
char	*strategy_name(int strategy);
char	*strategy_class(int strategy);
void	print_bench(t_ps *ps);

void	ft_putstr_fd(char *s, int fd);
void	ft_putnbr_fd(long n, int fd);
int		ft_strcmp(char *s1, char *s2);
int		is_space(char c);
void	error_exit(t_ps *ps);

#endif
