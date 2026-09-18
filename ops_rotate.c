/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** ops_rotate.c - rotate operations (ra, rb, rr).
*/

/*
** rotate: the first node becomes the last one.
** before: 1 -> 2 -> 3     after: 2 -> 3 -> 1
** Walks to the last node, detaches the first one and links it at the end.
*/
static void	rotate(t_list **stack)
{
	t_list	*first;
	t_list	*last;

	if (!*stack || !(*stack)->next)
		return ;
	first = *stack;
	last = *stack;
	while (last->next)
		last = last->next;
	*stack = first->next;
	first->next = NULL;
	last->next = first;
}

/*
** ra: shift up all elements of a by one.
*/
void	ra(t_ps *ps)
{
	rotate(&ps->a);
	log_op(ps, OP_RA, "ra\n");
}

/*
** rb: shift up all elements of b by one.
*/
void	rb(t_ps *ps)
{
	rotate(&ps->b);
	log_op(ps, OP_RB, "rb\n");
}

/*
** rr: ra and rb at the same time. Counts as ONE operation, which is
** why the medium algorithm merges rb + ra into rr when it can.
*/
void	rr(t_ps *ps)
{
	rotate(&ps->a);
	rotate(&ps->b);
	log_op(ps, OP_RR, "rr\n");
}
