/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategy.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** strategy.c - chooses and runs the algorithm, names for --bench.
*/

/*
** select_adaptive: the adaptive rule of the subject.
** disorder < 0.2        -> Simple  (few mistakes, the minimum is near top)
** 0.2 <= disorder < 0.5 -> Medium
** disorder >= 0.5       -> Complex (random or reversed input)
** Integer comparisons: mistakes * 5 < pairs  <=>  mistakes / pairs < 0.2
*/
static int	select_adaptive(t_ps *ps)
{
	if (ps->mistakes * 5 < ps->pairs)
		return (STRAT_SIMPLE);
	if (ps->mistakes * 2 < ps->pairs)
		return (STRAT_MEDIUM);
	return (STRAT_COMPLEX);
}

/*
** run_strategy: sets ps->used, the algorithm really run (for --bench),
** then sorts. A sorted input prints nothing.
** Adaptive with 5 elements or less always runs sort_simple: at most 10
** operations, a constant, which fits every complexity class; the class
** shown in --bench still follows the disorder, as in the subject.
*/
void	run_strategy(t_ps *ps)
{
	if (ps->strategy == STRAT_ADAPTIVE)
		ps->used = select_adaptive(ps);
	else
		ps->used = ps->strategy;
	if (is_sorted(ps->a))
		return ;
	if (ps->used == STRAT_SIMPLE
		|| (ps->strategy == STRAT_ADAPTIVE && ps->size <= 5))
		sort_simple(ps);
	else if (ps->used == STRAT_MEDIUM)
		sort_medium(ps);
	else
		sort_complex(ps);
}

/*
** strategy_name: name printed by --bench for the selected flag.
*/
char	*strategy_name(int strategy)
{
	if (strategy == STRAT_SIMPLE)
		return ("Simple");
	if (strategy == STRAT_MEDIUM)
		return ("Medium");
	if (strategy == STRAT_COMPLEX)
		return ("Complex");
	return ("Adaptive");
}

/*
** strategy_class: complexity class of the algorithm really used.
** The special characters are allowed by the Norm inside strings.
*/
char	*strategy_class(int strategy)
{
	if (strategy == STRAT_SIMPLE)
		return ("O(n²)");
	if (strategy == STRAT_MEDIUM)
		return ("O(n√n)");
	return ("O(n log n)");
}
