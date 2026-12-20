/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_nbr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 01:35:08 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/20 15:44:45 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_nbr(int n)
{
	long	nbr;
	int		len;
	int		res;

	nbr = n;
	len = 0;
	if (nbr < 0)
	{
		if (ft_printf_char('-') < 0)
			return (-1);
		len++;
		nbr *= -1;
	}
	if (nbr >= 10)
	{
		res = ft_printf_nbr(nbr / 10);
		if (res < 0)
			return (-1);
		len += res;
	}
	if (ft_printf_char((nbr % 10) + '0') < 0)
		return (-1);
	len++;
	return (len);
}
