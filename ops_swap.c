/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** ops_swap.c - swap operations (sa, sb, ss) and the operation logger.
** Changes: the old sa/sb/ss returned 0 without printing when a stack had
** fewer than 2 elements. The subject says "do nothing", so the swap is
** simply skipped and the operation is still valid. Every operation now
** goes through log_op, which also feeds the --bench counters.
*/

/*
** log_op: the ONLY place where an operation is printed.
** It increases the counter of that operation (used by --bench) and writes
** its name on stdout. Changing output behaviour means editing only here.
*/
void	log_op(t_ps *ps, int op, char *name)
{
	ps->counts[op]++;
	ft_putstr_fd(name, 1);
}

/*
** swap: exchanges the first two nodes of a stack by relinking pointers
** (no value is copied). Does nothing with 0 or 1 element.
** before: first -> second -> rest     after: second -> first -> rest
*/
static void	swap(t_list **stack)
{
	t_list	*first;
	t_list	*second;

	if (!*stack || !(*stack)->next)
		return ;
	first = *stack;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*stack = second;
}

/*
** sa: swap the top two elements of stack a.
*/
void	sa(t_ps *ps)
{
	swap(&ps->a);
	log_op(ps, OP_SA, "sa\n");
}

/*
** sb: swap the top two elements of stack b.
*/
void	sb(t_ps *ps)
{
	swap(&ps->b);
	log_op(ps, OP_SB, "sb\n");
}

/*
** ss: sa and sb at the same time, printed as a single operation.
*/
void	ss(t_ps *ps)
{
	swap(&ps->a);
	swap(&ps->b);
	log_op(ps, OP_SS, "ss\n");
}
