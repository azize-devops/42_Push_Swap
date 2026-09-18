/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_reverse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** ops_reverse.c - reverse rotate operations (rra, rrb, rrr).
*/

/*
** reverse_rotate: the last node becomes the first one.
** before: 1 -> 2 -> 3     after: 3 -> 1 -> 2
** Stops on the node before the last one, cuts the last node off and puts
** it in front of the list.
*/
static void	reverse_rotate(t_list **stack)
{
	t_list	*before_last;
	t_list	*last;

	if (!*stack || !(*stack)->next)
		return ;
	before_last = *stack;
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	before_last->next = NULL;
	last->next = *stack;
	*stack = last;
}

/*
** rra: shift down all elements of a by one.
*/
void	rra(t_ps *ps)
{
	reverse_rotate(&ps->a);
	log_op(ps, OP_RRA, "rra\n");
}

/*
** rrb: shift down all elements of b by one.
*/
void	rrb(t_ps *ps)
{
	reverse_rotate(&ps->b);
	log_op(ps, OP_RRB, "rrb\n");
}

/*
** rrr: rra and rrb at the same time, printed as one operation.
*/
void	rrr(t_ps *ps)
{
	reverse_rotate(&ps->a);
	reverse_rotate(&ps->b);
	log_op(ps, OP_RRR, "rrr\n");
}
