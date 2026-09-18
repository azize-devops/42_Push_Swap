/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** bench.c - the --bench output, always on stderr so that stdout only
** contains operations and can still be piped to the checker.
*/

/*
** print_disorder: disorder as a percentage with two decimals, without
** floating point: hundredths = mistakes * 10000 / pairs, rounded.
** Example: 4 mistakes / 10 pairs -> 4000 hundredths -> "40.00%".
*/
static void	print_disorder(t_ps *ps)
{
	long	hundredths;

	hundredths = 0;
	if (ps->pairs > 0)
		hundredths = (ps->mistakes * 20000 + ps->pairs) / (ps->pairs * 2);
	ft_putstr_fd("[bench] disorder:  ", 2);
	ft_putnbr_fd(hundredths / 100, 2);
	ft_putstr_fd(".", 2);
	if (hundredths % 100 < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd(hundredths % 100, 2);
	ft_putstr_fd("%\n", 2);
}

/*
** print_strategy: "Adaptive / O(n sqrt n)" style line: the flag selected by
** the user, then the class of the algorithm really used.
*/
static void	print_strategy(t_ps *ps)
{
	ft_putstr_fd("[bench] strategy:  ", 2);
	ft_putstr_fd(strategy_name(ps->strategy), 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(strategy_class(ps->used), 2);
	ft_putstr_fd("\n", 2);
}

/*
** print_count: one "name:  value" pair.
*/
static void	print_count(char *name, int count)
{
	ft_putstr_fd(name, 2);
	ft_putstr_fd(":  ", 2);
	ft_putnbr_fd(count, 2);
}

/*
** print_counts: the 11 operation counters on two lines.
*/
static void	print_counts(t_ps *ps)
{
	ft_putstr_fd("[bench] ", 2);
	print_count("sa", ps->counts[OP_SA]);
	print_count("  sb", ps->counts[OP_SB]);
	print_count("  ss", ps->counts[OP_SS]);
	print_count("  pa", ps->counts[OP_PA]);
	print_count("  pb", ps->counts[OP_PB]);
	ft_putstr_fd("\n[bench] ", 2);
	print_count("ra", ps->counts[OP_RA]);
	print_count("  rb", ps->counts[OP_RB]);
	print_count("  rr", ps->counts[OP_RR]);
	print_count("  rra", ps->counts[OP_RRA]);
	print_count("  rrb", ps->counts[OP_RRB]);
	print_count("  rrr", ps->counts[OP_RRR]);
	ft_putstr_fd("\n", 2);
}

/*
** print_bench: sums the counters for total_ops, then prints every line.
** Called by main after sorting, only when --bench was given.
*/
void	print_bench(t_ps *ps)
{
	long	total;
	int		i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
		total += ps->counts[i++];
	print_disorder(ps);
	print_strategy(ps);
	ft_putstr_fd("[bench] total_ops:  ", 2);
	ft_putnbr_fd(total, 2);
	ft_putstr_fd("\n", 2);
	print_counts(ps);
}
