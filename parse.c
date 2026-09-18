/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mumidill <mumidill@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:00:00 by mumidill          #+#    #+#             */
/*   Updated: 2026/09/18 12:00:00 by mumidill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** parse.c - reads the command line: flags and numbers.
** Changes compared to the old flagbulucu / flagkontrol / ft_sayiyerlestirme:
** - no ft_split: numbers are read directly from each argument, so there is
**   no char *** array to allocate and free;
** - flags are separate arguments and can be anywhere ("3 --simple 2 1");
** - negative numbers and '+' are accepted, "12abc", "-", "" are errors;
** - values outside int and duplicates are detected (Error);
** - the old loop read past the end of the array (segfault) on flags.
*/

/*
** parse_selector: recognises --simple, --medium, --complex, --adaptive.
** Returns 1 if arg is one of them, 0 otherwise. A second selector is an
** error because the program could not know which one to use.
*/
static int	parse_selector(t_ps *ps, char *arg)
{
	int	selected;

	selected = STRAT_NONE;
	if (!ft_strcmp(arg, "--simple"))
		selected = STRAT_SIMPLE;
	else if (!ft_strcmp(arg, "--medium"))
		selected = STRAT_MEDIUM;
	else if (!ft_strcmp(arg, "--complex"))
		selected = STRAT_COMPLEX;
	else if (!ft_strcmp(arg, "--adaptive"))
		selected = STRAT_ADAPTIVE;
	if (selected == STRAT_NONE)
		return (0);
	if (ps->strategy != STRAT_NONE)
		error_exit(ps);
	ps->strategy = selected;
	return (1);
}

/*
** parse_flag: handles --bench (only once), then tries the selectors.
** Returns 1 if arg was a flag, 0 if it must be read as numbers.
*/
static int	parse_flag(t_ps *ps, char *arg)
{
	if (!ft_strcmp(arg, "--bench"))
	{
		if (ps->bench)
			error_exit(ps);
		ps->bench = 1;
		return (1);
	}
	return (parse_selector(ps, arg));
}

/*
** read_number: reads ONE number starting at str[*pos] and moves *pos
** after it. Accepts an optional sign then at least one digit. The value is
** built in a long and checked after every digit, so an overflow is caught
** before it can wrap around. The number must end with a space or '\0',
** otherwise ("3a") it is an error.
*/
static int	read_number(t_ps *ps, char *str, int *pos)
{
	long	value;
	int		sign;
	int		digits;

	value = 0;
	sign = 1;
	digits = 0;
	if (str[*pos] == '-' || str[*pos] == '+')
	{
		if (str[*pos] == '-')
			sign = -1;
		(*pos)++;
	}
	while (str[*pos] >= '0' && str[*pos] <= '9')
	{
		value = value * 10 + (str[*pos] - '0');
		if (value * sign > INT_MAX_VALUE || value * sign < INT_MIN_VALUE)
			error_exit(ps);
		digits++;
		(*pos)++;
	}
	if (digits == 0 || (str[*pos] && !is_space(str[*pos])))
		error_exit(ps);
	return ((int)(value * sign));
}

/*
** parse_numbers: an argument can hold several numbers ("3 2 1").
** Skips spaces, reads each number and appends it to stack a. An argument
** without any number ("" or "   ") is an error.
*/
static void	parse_numbers(t_ps *ps, char *arg)
{
	int	pos;
	int	found;
	int	value;

	pos = 0;
	found = 0;
	while (arg[pos])
	{
		while (is_space(arg[pos]))
			pos++;
		if (arg[pos])
		{
			value = read_number(ps, arg, &pos);
			stack_add_back(ps, value);
			found++;
		}
	}
	if (found == 0)
		error_exit(ps);
}

/*
** parse_args: goes through every argument: flag or numbers.
** When no selector was given, --adaptive is the default (subject rule).
*/
void	parse_args(t_ps *ps, int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (!parse_flag(ps, argv[i]))
			parse_numbers(ps, argv[i]);
		i++;
	}
	if (ps->strategy == STRAT_NONE)
		ps->strategy = STRAT_ADAPTIVE;
}
