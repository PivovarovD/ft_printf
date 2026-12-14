/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:40:45 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/14 22:27:11 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_parse(char specifier, va_list *args)
{
	int	print_len;

	print_len = 0;
	if (specifier == '%')
	{
		// write(1, "%", 1);
		ft_printf_char('%');
		print_len++;
	}	
	else if (specifier == 'c')
	{
		print_len += ft_printf_char(va_arg(*args, int));
	}
	else if (specifier == 's')
	{
		print_len += ft_printf_str(va_arg(*args, char *));
	}
	else if (specifier == 'd' || specifier == 'i')
	{
		print_len += ft_printf_nbr(va_arg(*args, int));
	}
	else if (specifier == 'u')
	{
		print_len += ft_printf_unsign(va_arg(*args, unsigned int));
	}
	else if (specifier == 'x')
	{
		print_len += ft_printf_hex(va_arg(*args, unsigned int), "0123456789abcdef");
	}
	else if (specifier == 'X')
	{
		print_len += ft_printf_hex(va_arg(*args, unsigned int), "0123456789ABCDEF");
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
