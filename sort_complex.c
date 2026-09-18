/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** sort_complex.c - Complex strategy, O(n log n): LSD radix sort on the
** indexes (0 .. n-1) written in binary.
*/

/*
** count_bits: number of bits needed for the biggest index.
** Example: 99 = 1100011 -> 7 bits, so 7 passes for 100 numbers.
*/
static int	count_bits(int max_index)
{
	int	bits;

	bits = 0;
	while ((max_index >> bits) != 0)
		bits++;
	return (bits);
}

/*
** radix_pass: looks at one bit of every element of a (exactly size
** times): bit 0 -> pb, bit 1 -> ra. Then all of b comes back with pa.
** After the pass, elements with this bit at 0 are above those with 1,
** and the order from the previous passes is kept (stable).
*/
static void	radix_pass(t_ps *ps, int bit)
{
	int	count;

	count = ps->size;
	while (count-- > 0)
	{
		if ((ps->a->index >> bit) & 1)
			ra(ps);
		else
			pb(ps);
	}
	while (ps->b)
		pa(ps);
}

/*
** sort_complex: one pass per bit, from the least significant one.
** Stops early if a is already sorted.
** Cost: log2(n) passes * at most 2n operations -> O(n log n).
*/
void	sort_complex(t_ps *ps)
{
	int	bit;
	int	bits;

	bit = 0;
	bits = count_bits(ps->size - 1);
	while (bit < bits && !is_sorted(ps->a))
	{
		radix_pass(ps, bit);
		bit++;
	}
}
