/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_hex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 22:07:56 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/14 22:16:53 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_hex(unsigned int n, char *base)
{
	int	len;

	len = 0;
	if (n >= 16)
	{
		len += ft_printf_hex(n / 16, base);
	}
	len += ft_printf_char(base[n % 16]);
	return (len);
}
