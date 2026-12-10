/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 21:19:11 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/10 20:30:35 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef	FT_PRINTF
# define FT_PRINTF

# include <stdarg.h> /* для va_list, va_start, va_arg, va_end */
# include <unistd.h> /* для write() */

int	ft_printf(const char *, ...);
int	ft_putchar_printf(char c);
int	ft_parse_printf(char specifier, va_list *args);

#endif