/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_pointer.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 10:28:49 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/20 14:44:52 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_pointer(void *ptr)
{
	int				len;
	unsigned long	ptr_new;
	int				res;

	if (ptr == NULL)
		return (write(1, "(nil)", 5));
	len = 0;
	ptr_new = (unsigned long)ptr;
	res = write(1, "0x", 2);
	if (res < 0)
		return (-1);
	len += res;
	res = ft_printf_hex(ptr_new, "0123456789abcdef");
	if (res < 0)
		return (-1);
	len += res;
	return (len);
}
