/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 21:19:11 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/16 22:05:56 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h> /* для va_list, va_start, va_arg, va_end */
# include <unistd.h> /* для write() */

int	ft_printf(const char *format, ...);
int	ft_printf_char(char c);
int	ft_printf_parse(char specifier, va_list *args);
int	ft_printf_str(char *str);
int	ft_printf_nbr(int n);
int	ft_printf_unsigned(unsigned int n);
int	ft_printf_hex(unsigned long n, char *base);
int	ft_printf_pointer(void *ptr);

#endif