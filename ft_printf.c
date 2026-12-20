/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:54:01 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/20 18:11:24 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_printf_parse(char specifier, va_list *args)
{
	if (specifier == '%')
		return (ft_printf_char('%'));
	else if (specifier == 'c')
		return (ft_printf_char(va_arg(*args, int)));
	else if (specifier == 's')
		return (ft_printf_str(va_arg(*args, char *)));
	else if (specifier == 'd' || specifier == 'i')
		return (ft_printf_nbr(va_arg(*args, int)));
	else if (specifier == 'u')
		return (ft_printf_unsigned(va_arg(*args, unsigned int)));
	else if (specifier == 'x')
		return (ft_printf_hex(va_arg(*args, unsigned int),
				"0123456789abcdef"));
	else if (specifier == 'X')
		return (ft_printf_hex(va_arg(*args, unsigned int),
				"0123456789ABCDEF"));
	else if (specifier == 'p')
		return (ft_printf_pointer(va_arg(*args, void *)));
	return (0);
}

static int	ft_printf_checker(const char *format, va_list *args)
{
	int		i;
	int		count;
	int		res;

	i = 0;
	count = 0;
	while (format[i] != '\0')
	{
		if (format[i] != '%')
			res = ft_printf_char(format[i]);
		else
		{
			if (format[i + 1] == '\0')
				return (-1);
			i++;
			res = ft_printf_parse(format[i], args);
		}
		if (res < 0)
			return (-1);
		count += res;
		i++;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	int		count;
	va_list	args;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	count = ft_printf_checker(format, &args);
	va_end(args);
	return (count);
}

/*
#include <stdio.h> // для printf()
#include <limits.h> // для тестирования с INT_MIN

int	main(void)
{
	
	// printf("%d\n", printf("Test string\n"));
	// printf("%d\n", ft_printf("Test string\n"));

	// printf("%d\n", printf(NULL));
	// printf("%d\n", ft_printf(NULL));

	// char *str = "Test %";
	// printf("%d\n", printf("%s", str)); // ???
	// printf("%d\n", ft_printf("%s", str)); // ???

	// printf("%d\n", printf("hello %z")); // ???
	// printf("%d\n", ft_printf("hello %z")); // ???
	
	
	//////
	
	// Tests for %c:
	
	// printf("%d\n", printf("One Char: %c\n", 'A'));
	// printf("%d\n", ft_printf("One Char: %c\n", 'A'));

	// printf("%d\n", printf("Several Chars: %c%c%c\n", '1', '2', '3'));
	// printf("%d\n", ft_printf("Several Chars: %c%c%c\n", '1', '2', '3'));
	
	//////
	
	// printf("%d\n", printf("101%%\n"));
	// printf("%d\n", ft_printf("101%%\n"));
	
	// printf("%d\n", printf("100%%%%%% ready\n"));
	// printf("%d\n", ft_printf("100%%%%%% ready\n"));

	
	//////
	
	// printf("%d\n", printf("%s", ""));
	// printf("%d\n", ft_printf("%s", ""));

	// printf("%d\n", printf("%s\n", "Hello"));
	// printf("%d\n", ft_printf("%s\n", "Hello"));

	// char *str = NULL;
	// printf("%s\n", str);
	// ft_printf("%s\n", str);
	
	//////
	
	// printf("%d\n", printf("%d\n", 123));
	// printf("%d\n", ft_printf("%d\n", 123));

	// printf("%d\n", printf("%d\n", 0));
	// printf("%d\n", ft_printf("%d\n", 0));

	// printf("%d\n", printf("%d\n", -256));
	// printf("%d\n", ft_printf("%d\n", -256));

	// printf("%d\n", printf("%d\n", INT_MIN));
	// printf("%d\n", ft_printf("%d\n", INT_MIN)); // -2147483648

	// printf("%d\n", printf("%d\n", INT_MAX));
	// printf("%d\n", ft_printf("%d\n", INT_MAX)); // 2147483647
	
	

	// printf("%d\n", printf("%i\n", 123));
	// printf("%d\n", ft_printf("%i\n", 123));

	// printf("%d\n", printf("%i\n", 0));
	// printf("%d\n", ft_printf("%i\n", 0));

	// printf("%d\n", printf("%i\n", -256));
	// printf("%d\n", ft_printf("%i\n", -256));

	// printf("%d\n", printf("%i\n", INT_MIN));
	// printf("%d\n", ft_printf("%i\n", INT_MIN)); // -2147483648

	// printf("%d\n", printf("%i\n", INT_MAX));
	// printf("%d\n", ft_printf("%i\n", INT_MAX)); // 2147483647
	

	
	
	//////
	
	
	
	// printf("%d\n", printf("%u", 0));
	// printf("%d\n", ft_printf("%u", 0));

	// printf("%d\n", printf("%u", 10));
	// printf("%d\n", ft_printf("%u", 10));
	
	// printf("%d\n", printf("%u", 15));
	// printf("%d\n", ft_printf("%u", 15));

	// printf("%d\n", printf("%u", 16));
	// printf("%d\n", ft_printf("%u", 16));

	// printf("%d\n", printf("%u", 42));
	// printf("%d\n", ft_printf("%u", 42));

	// printf("%d\n", printf("%u", 255));
	// printf("%d\n", ft_printf("%u", 255));

	// printf("%d\n", printf("%u", UINT_MAX));
	// printf("%d\n", ft_printf("%u", UINT_MAX));

	// printf("%d\n", printf("%u", -1));
	// printf("%d\n", ft_printf("%u", -1));

	

	// printf("%d\n", printf("%x", 0));
	// printf("%d\n", ft_printf("%x", 0));

	// printf("%d\n", printf("%x", 10));
	// printf("%d\n", ft_printf("%x", 10));
	
	// printf("%d\n", printf("%x", 15));
	// printf("%d\n", ft_printf("%x", 15));

	// printf("%d\n", printf("%x", 16));
	// printf("%d\n", ft_printf("%x", 16));

	// printf("%d\n", printf("%x", 42));
	// printf("%d\n", ft_printf("%x", 42));

	// printf("%d\n", printf("%x", 255));
	// printf("%d\n", ft_printf("%x", 255));

	// printf("%d\n", printf("%x", UINT_MAX));
	// printf("%d\n", ft_printf("%x", UINT_MAX));

	// printf("%d\n", printf("%x", -1));
	// printf("%d\n", ft_printf("%x", -1));
	


	// printf("%d\n", printf("%X", 0));
	// printf("%d\n", ft_printf("%X", 0));

	// printf("%d\n", printf("%X", 10));
	// printf("%d\n", ft_printf("%X", 10));
	
	// printf("%d\n", printf("%X", 15));
	// printf("%d\n", ft_printf("%X", 15));

	// printf("%d\n", printf("%X", 16));
	// printf("%d\n", ft_printf("%X", 16));

	// printf("%d\n", printf("%X", 42));
	// printf("%d\n", ft_printf("%X", 42));

	// printf("%d\n", printf("%X", 255));
	// printf("%d\n", ft_printf("%X", 255));

	// printf("%d\n", printf("%X", UINT_MAX));
	// printf("%d\n", ft_printf("%X", UINT_MAX));

	// printf("%d\n", printf("%X", -1));
	// printf("%d\n", ft_printf("%X", -1));
	
	//////

	// testing %p:
	
	// int x;
	// x = 42;
	
	// char *s;
	// s = "Hello";
	
	// printf("%d\n", printf("%p\n", &x));
	// printf("%d\n", ft_printf("%p\n", &x));

	// printf("%d\n", printf("%p\n", s));
	// printf("%d\n", ft_printf("%p\n", s));

	// printf("%d\n", printf("%p\n", NULL));
	// printf("%d\n", ft_printf("%p\n", NULL));

	// printf("%d\n", printf("%p\n", (void *)1));
	// printf("%d\n", ft_printf("%p\n", (void *)1));

	// printf("%d\n", printf("%p\n", (void *)16));
	// printf("%d\n", ft_printf("%p\n", (void *)16));

	// printf("%d\n", printf("%p\n", (void *)-16));
	// printf("%d\n", ft_printf("%p\n", (void *)-16));

	// printf("%d\n", printf("%p\n", (void *)-1));
	// printf("%d\n", ft_printf("%p\n", (void *)-1));

	// printf("%d\n", printf("%p %p %p\n", (void *)101, &x, s));
	// printf("%d\n", ft_printf("%p %p %p\n", (void *)101, &x, s));
	
	//////
	
}
*/

// cc -Wall -Wextra -Werror ft_printf.c ft_printf_char.c ft_printf_str.c 
// ft_printf_nbr.c ft_printf_unsigned.c ft_printf_hex.c ft_printf_pointer.c
///////
/*
void	print(int n, ...)
{
	va_list	args;

	va_start(args, n);

	for (int i = 0; i < n; i++)
	{
		if (i % 2 == 0)
		{
			printf("Integer: %d\n", va_arg(args, int));
		}
		else
		{
			printf("Float: %.2f\n", va_arg(args, double));
		}
	}
	va_end(args);
}

int	main()
{
	print(4, 10, 3.14, 20, 2.71);
	return (0);
}
*/

/*
int	getSum(int n, ...)
{
	int	sum;

	sum = 0;
	
	va_list	list;
	va_start(list, n);
	
	for (int i = 0; i < n; i++)
		sum = sum + va_arg(list, int);
	
	va_end(list);

	return (sum);
}

int	main()
{
	printf("1 + 2 = %d\n", getSum(2, 1, 2));
	
	printf("3 + 4 + 5 = %d\n", getSum(3, 3, 4, 5));

	printf("6 + 7 + 8 + 9 = %d\n", getSum(4, 6, 7, 8, 9));

	return (0);
}
*/

/*
void	print(int n, ...)
{
	va_list		args;
	va_start(args, n);
	
	for (int i = 0; i < n; i++)
		printf("%d ", va_arg(args, int));
	printf("\n");
	
	va_end(args);
}

int	main()
{
	print(3, 3, 2, 1);
	print(5, 5, 4, 3, 2, 1);
	return (0);
}
*/