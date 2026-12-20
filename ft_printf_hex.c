/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_hex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 22:07:56 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/20 15:47:09 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_hex(unsigned long n, char *base)
{
	int	len;
	int	res;

	len = 0;
	if (n >= 16)
	{
		res = ft_printf_hex(n / 16, base);
		if (res < 0)
			return (-1);
		len += res;
	}
	if (ft_printf_char(base[n % 16]) < 0)
		return (-1);
	len++;
	return (len);
}
