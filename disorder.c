/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** disorder.c - the disorder metric required by the subject.
*/

/*
** compute_disorder: same algorithm as the subject's pseudo code.
** Every pair (i before j) is counted; the pair is a mistake if i > j.
** disorder = mistakes / pairs  (0 = sorted, 1 = reverse sorted).
** Changes: the two counters are kept as integers in ps instead of
** returning a double. strategy.c compares them without floating point
** (mistakes * 5 < pairs means disorder < 0.2), which avoids rounding
** errors exactly at the thresholds. Called before any move.
*/
void	compute_disorder(t_ps *ps)
{
	t_list	*i;
	t_list	*j;

	ps->mistakes = 0;
	ps->pairs = 0;
	i = ps->a;
	while (i)
	{
		j = i->next;
		while (j)
		{
			ps->pairs++;
			if (i->content > j->content)
				ps->mistakes++;
			j = j->next;
		}
		i = i->next;
	}
}
