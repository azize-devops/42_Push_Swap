/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** utils.c - small helpers replacing forbidden library functions.
** Changes: the subject only allows read, write, malloc, free, exit and our
** own printf, so printf from stdio.h was removed. Error handling moved
** here: the old code printed "hata" on stdout.
*/

/*
** ft_putstr_fd: writes a whole string on fd (1 = stdout, 2 = stderr)
** with a single write call after measuring its length.
*/
void	ft_putstr_fd(char *s, int fd)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	write(fd, s, len);
}

/*
** ft_putnbr_fd: writes a number digit by digit, recursively: first all
** digits except the last (n / 10), then the last digit (n % 10).
** It takes a long so that it can also print the total operation count.
*/
void	ft_putnbr_fd(long n, int fd)
{
	char	c;

	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	if (n >= 10)
		ft_putnbr_fd(n / 10, fd);
	c = n % 10 + '0';
	write(fd, &c, 1);
}

/*
** ft_strcmp: returns 0 when both strings are equal. Used to recognise
** the flags exactly ("--simple" matches, "--simplex" does not).
*/
int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

/*
** is_space: true for a space or a tab/newline-like character (9..13).
*/
int	is_space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

/*
** error_exit: called for ANY invalid input. Frees what was already
** allocated (no leak even on error), prints "Error\n" on stderr and ends
** the program with exit, which the subject allows.
*/
void	error_exit(t_ps *ps)
{
	free_stack(&ps->a);
	free_stack(&ps->b);
	ft_putstr_fd("Error\n", 2);
	exit(1);
}
