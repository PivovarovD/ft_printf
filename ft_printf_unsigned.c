/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_unsigned.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 21:37:47 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/20 15:51:18 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_unsigned(unsigned int n)
{
	int	len;
	int	res;

	len = 0;
	if (n >= 10)
	{
		res = ft_printf_unsigned(n / 10);
		if (res < 0)
			return (-1);
		len += res;
	}
	if (ft_printf_char((n % 10) + '0') < 0)
		return (-1);
	len++;
	return (len);
}
