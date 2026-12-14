/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_unsign.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 21:37:47 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/14 21:54:48 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_unsign(unsigned int n)
{
	int	len;

	len = 0;
	if (n >= 10)
	{
		len += ft_printf_unsign(n / 10);
	}
	len += ft_printf_char((n % 10) + '0');
	return (len);
}
