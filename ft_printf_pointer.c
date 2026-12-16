/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_pointer.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 10:28:49 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/16 17:55:39 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_pointer(void *ptr)
{
	int				len;
	unsigned long	ptr_new;

	if (ptr == NULL)
	{
		write(1, "(nil)", 5);
		return (5);
	}
	len = 0;
	ptr_new = (unsigned long)ptr;
	
	len += write(1, "0x", 2);
	len += ft_printf_hex(ptr_new, "0123456789abcdef");
	return (len);
}
