/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** main.c - program entry point.
** Main changes compared to the first version:
** - Parsing, flags, operations, algorithms and bench output now live in
**   their own files; main only calls them in the order the subject needs.
** - The whole program state (both stacks, chosen strategy, --bench flag,
**   disorder and operation counters) is kept in one t_ps struct, so every
**   function receives a single pointer instead of many parameters.
** - No printf: operations go to stdout with write, the bench to stderr.
** - Nothing but operations is printed on stdout, so the checker works.
** - Every allocated node is freed before returning.
*/

/*
** init_ps: gives every field of the state a known starting value.
** ps is a local variable of main, so its content is garbage at first.
** The old code allocated t_main with malloc and never freed it; a local
** struct needs neither malloc nor free.
*/
static void	init_ps(t_ps *ps)
{
	int	i;

	ps->a = NULL;
	ps->b = NULL;
	ps->size = 0;
	ps->strategy = STRAT_NONE;
	ps->used = STRAT_NONE;
	ps->bench = 0;
	ps->mistakes = 0;
	ps->pairs = 0;
	i = 0;
	while (i < OP_COUNT)
		ps->counts[i++] = 0;
}

/*
** main: order of work
** 1. No argument: print nothing and give the prompt back (subject rule).
** 2. parse_args: reads the flags (--simple, --medium, --complex,
**    --adaptive, --bench) and the numbers. On any invalid input it prints
**    "Error\n" on stderr and exits. The old code printed "hata" on stdout
**    and crashed (segfault) on flags or on an empty string.
** 3. Only flags and no number: nothing to sort, print nothing.
** 4. assign_indexes: gives each value its rank (0 .. n-1), so the
**    algorithms behave the same for negative, huge or sparse values.
** 5. compute_disorder: measured BEFORE any move, as the subject requires.
** 6. run_strategy: chooses the algorithm (adaptive by default) and prints
**    the operations. An already sorted input prints nothing.
** 7. --bench: the metrics are printed on stderr after sorting.
** 8. Both stacks are freed; the old code never freed any memory.
*/
int	main(int argc, char **argv)
{
	t_ps	ps;

	if (argc < 2)
		return (0);
	init_ps(&ps);
	parse_args(&ps, argc, argv);
	if (!ps.a)
		return (0);
	ps.size = stack_size(ps.a);
	assign_indexes(ps.a);
	compute_disorder(&ps);
	run_strategy(&ps);
	if (ps.bench)
		print_bench(&ps);
	free_stack(&ps.a);
	free_stack(&ps.b);
	return (0);
}
