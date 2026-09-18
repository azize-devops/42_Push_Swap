/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   position.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** position.c - find an element and bring it to the top in the cheapest
** direction. Changes: the old simple sort always used ra, even when the
** element was near the bottom; now rra is used when it is shorter.
*/

/*
** find_min_pos: position (0 = top) of the smallest index.
*/
int	find_min_pos(t_list *stack)
{
	int	pos;
	int	min_pos;
	int	min_index;

	pos = 0;
	min_pos = 0;
	min_index = stack->index;
	while (stack)
	{
		if (stack->index < min_index)
		{
			min_index = stack->index;
			min_pos = pos;
		}
		pos++;
		stack = stack->next;
	}
	return (min_pos);
}

/*
** find_max_pos: position (0 = top) of the biggest index.
*/
int	find_max_pos(t_list *stack)
{
	int	pos;
	int	max_pos;
	int	max_index;

	pos = 0;
	max_pos = 0;
	max_index = stack->index;
	while (stack)
	{
		if (stack->index > max_index)
		{
			max_index = stack->index;
			max_pos = pos;
		}
		pos++;
		stack = stack->next;
	}
	return (max_pos);
}

/*
** rotate_a_to_top: brings the element at position pos to the top of a.
** In the upper half: pos times ra. In the lower half: (size - pos) times
** rra. So it never costs more than size / 2 operations.
*/
void	rotate_a_to_top(t_ps *ps, int pos)
{
	int	size;

	size = stack_size(ps->a);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			ra(ps);
	}
	else
	{
		while (pos++ < size)
			rra(ps);
	}
}

/*
** rotate_b_to_top: same as rotate_a_to_top, for stack b.
*/
void	rotate_b_to_top(t_ps *ps, int pos)
{
	int	size;

	size = stack_size(ps->b);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			rb(ps);
	}
	else
	{
		while (pos++ < size)
			rrb(ps);
	}
}
