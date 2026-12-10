/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:40:45 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/10 20:30:49 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_parse_printf(char specifier, va_list *args)
{
	int	print_len;

	print_len = 0;
	if (specifier == 'c')
	{
		print_len += ft_putchar_printf(va_arg(*args, int));
	}
	else if (specifier == '%')
	{
		write(1, "%", 1);
	}
	return (print_len);
}

	// %c - OK
	// %% - OK
	// %s
	// %p
	// %d
	// %i
	// %u
	// %x
	// %X
