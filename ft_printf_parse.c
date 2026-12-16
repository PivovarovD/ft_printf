/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:40:45 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/16 22:34:04 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_parse(char specifier, va_list *args)
{
	int	print_len;

	print_len = 0;
	if (specifier == '%')
		print_len += ft_printf_char('%');
	else if (specifier == 'c')
		print_len += ft_printf_char(va_arg(*args, int));
	else if (specifier == 's')
		print_len += ft_printf_str(va_arg(*args, char *));
	else if (specifier == 'd' || specifier == 'i')
		print_len += ft_printf_nbr(va_arg(*args, int));
	else if (specifier == 'u')
		print_len += ft_printf_unsigned(va_arg(*args, unsigned int));
	else if (specifier == 'x')
		print_len += ft_printf_hex(va_arg(*args, unsigned int),
				"0123456789abcdef");
	else if (specifier == 'X')
		print_len += ft_printf_hex(va_arg(*args, unsigned int),
				"0123456789ABCDEF");
	else if (specifier == 'p')
		print_len += ft_printf_pointer(va_arg(*args, void *));
	return (print_len);
}

	// %% - OK
	// %c - OK
	// %s - OK
	// %d and %i - OK
	// %u - OK
	// %x - OK
	// %X - OK
	// %p - OK