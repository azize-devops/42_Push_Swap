/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_push.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** ops_push.c - push operations (pa, pb).
** Changes: the old ft_atob crashed if the source stack was empty; push
** now checks it first. pa and pb reuse one generic push function.
*/

/*
** push: moves the top node of "from" onto the top of "to".
** Only pointers change, no memory is allocated or freed.
** Does nothing if "from" is empty (subject rule).
*/
static void	push(t_list **from, t_list **to)
{
	t_list	*node;

	if (!*from)
		return ;
	node = *from;
	*from = node->next;
	node->next = *to;
	*to = node;
}

/*
** pa: take the top of b and put it on top of a.
*/
void	pa(t_ps *ps)
{
	push(&ps->b, &ps->a);
	log_op(ps, OP_PA, "pa\n");
}

/*
** pb: take the top of a and put it on top of b.
*/
void	pb(t_ps *ps)
{
	push(&ps->a, &ps->b);
	log_op(ps, OP_PB, "pb\n");
}
