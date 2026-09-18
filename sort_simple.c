/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** sort_simple.c - Simple strategy, O(n^2): minimum extraction.
** This is the idea of the first version (ft_getmin + ra + pb), improved.
*/

/*
** sort_three: sorts 3 (or 2) elements of a in at most 2 operations.
** 1. put the biggest at the bottom: ra if it is on top, rra if in middle;
** 2. if the two remaining on top are reversed: sa.
*/
void	sort_three(t_ps *ps)
{
	int	max_pos;

	if (is_sorted(ps->a))
		return ;
	max_pos = find_max_pos(ps->a);
	if (max_pos == 0)
		ra(ps);
	else if (max_pos == 1)
		rra(ps);
	if (ps->a->index > ps->a->next->index)
		sa(ps);
}

/*
** sort_simple: while a is not sorted and has more than 3 elements:
** bring the minimum to the top (shortest direction) and push it to b.
** Then sort the last 3 with sort_three and push everything back with pa.
** b receives increasing minimums, so pa puts them back in the right order.
** Changes: stops as soon as the rest of a is sorted (very cheap for low
** disorder) and the old version pushed every element even when sorted.
** Cost: at most n/2 rotations + 2 pushes per element -> O(n^2).
*/
void	sort_simple(t_ps *ps)
{
	while (!is_sorted(ps->a) && stack_size(ps->a) > 3)
	{
		rotate_a_to_top(ps, find_min_pos(ps->a));
		if (!is_sorted(ps->a))
			pb(ps);
	}
	sort_three(ps);
	while (ps->b)
		pa(ps);
}
