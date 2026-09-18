/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** sort_medium.c - Medium strategy, O(n * sqrt(n)): chunk / range sort.
*/

/*
** chunk_range: window size, about 1.5 * sqrt(size).
** Integer square root by trying 1, 2, 3 ... (no math library allowed).
** 100 numbers -> 15, 500 numbers -> 33.
*/
static int	chunk_range(int size)
{
	int	root;

	root = 1;
	while ((root + 1) * (root + 1) <= size)
		root++;
	return (root * 3 / 2);
}

/*
** push_low: pushes a small element to b and sends it to the bottom of b.
** If the next top of a will be rotated anyway (too big for the window),
** rr is used instead of rb + ra: one operation instead of two.
*/
static void	push_low(t_ps *ps, int pushed, int range)
{
	pb(ps);
	if (!ps->b->next)
		return ;
	if (ps->a && ps->a->index > pushed + range)
		rr(ps);
	else
		rb(ps);
}

/*
** push_chunks: empties a into b. "pushed" = elements already in b.
** - index <= pushed          : small  -> pb then rb (bottom of b)
** - index <= pushed + range  : medium -> pb (top of b)
** - otherwise                : too big for now -> ra
** The window moves up by one after each push, so b ends up roughly sorted
** by blocks, with the biggest elements near its top.
*/
static void	push_chunks(t_ps *ps)
{
	int	pushed;
	int	range;

	pushed = 0;
	range = chunk_range(ps->size);
	while (ps->a)
	{
		if (ps->a->index <= pushed)
		{
			push_low(ps, pushed + 1, range);
			pushed++;
		}
		else if (ps->a->index <= pushed + range)
		{
			pb(ps);
			pushed++;
		}
		else
			ra(ps);
	}
}

/*
** sort_medium: after push_chunks, repeatedly brings the biggest element
** of b to the top (shortest direction) and pushes it to a with pa.
** The biggest is always close to one end of b, so this is cheap.
** Cost: n/range passes over a + about range moves per pa -> O(n sqrt n).
*/
void	sort_medium(t_ps *ps)
{
	push_chunks(ps);
	while (ps->b)
	{
		rotate_b_to_top(ps, find_max_pos(ps->b));
		pa(ps);
	}
}
