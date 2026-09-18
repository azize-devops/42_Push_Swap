/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** stack.c - linked list helpers for the stacks.
*/

/*
** stack_add_back: appends a new node with value at the end of stack a,
** so the first argument ends on top. While walking to the end it compares
** every node with value: this is where duplicates are detected.
*/
void	stack_add_back(t_ps *ps, int value)
{
	t_list	*node;
	t_list	*last;

	last = ps->a;
	while (last && last->content != value && last->next)
		last = last->next;
	if (last && last->content == value)
		error_exit(ps);
	node = malloc(sizeof(t_list));
	if (!node)
		error_exit(ps);
	node->content = value;
	node->index = 0;
	node->next = NULL;
	if (!last)
		ps->a = node;
	else
		last->next = node;
}

/*
** stack_size: number of nodes in a stack.
*/
int	stack_size(t_list *stack)
{
	int	size;

	size = 0;
	while (stack)
	{
		size++;
		stack = stack->next;
	}
	return (size);
}

/*
** is_sorted: 1 if every element is smaller than the next one.
** Used to print nothing for a sorted input and to stop algorithms early.
*/
int	is_sorted(t_list *stack)
{
	while (stack && stack->next)
	{
		if (stack->content > stack->next->content)
			return (0);
		stack = stack->next;
	}
	return (1);
}

/*
** assign_indexes: index = how many values are smaller than this one.
** Example: 42 -7 1000  ->  indexes 1 0 2
** The algorithms work on these ranks (0 .. n-1) instead of real values:
** chunks become simple ranges and radix sort only needs few bits.
*/
void	assign_indexes(t_list *stack)
{
	t_list	*node;
	t_list	*other;

	node = stack;
	while (node)
	{
		node->index = 0;
		other = stack;
		while (other)
		{
			if (other->content < node->content)
				node->index++;
			other = other->next;
		}
		node = node->next;
	}
}

/*
** free_stack: frees every node and sets the stack to NULL.
** Changes: the old code never freed the lists (freelist was commented).
*/
void	free_stack(t_list **stack)
{
	t_list	*next;

	while (*stack)
	{
		next = (*stack)->next;
		free(*stack);
		*stack = next;
	}
}
