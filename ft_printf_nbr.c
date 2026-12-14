/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_nbr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 01:35:08 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/14 21:55:18 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_nbr(int n)
{
	long	nbr;
	int		len;

	nbr = n;
	len = 0;
	if (nbr < 0)
	{
		len += ft_printf_char('-');
		nbr *= -1;
	}
	if (nbr >= 10)
	{
		len += ft_printf_nbr(nbr / 10);
	}
	len += ft_printf_char((nbr % 10) + '0');
	return (len);
}
