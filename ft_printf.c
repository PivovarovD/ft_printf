/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:54:01 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/15 13:50:40 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

#include <stdio.h> /* для printf() */

#include <limits.h> /* для тестирования с INT_MIN */

int	ft_printf(const char *format, ...)
{
	int	i;
	int	count;
	va_list	args;
	va_start(args, format);
	
	i = 0;
	count = 0;
	while (format[i] != '\0')
	{
		if (format[i] != '%')
		{
			write(1, &format[i], 1);
			count++;
		}
		else if (format[i] == '%')
		{
			i++;
			count += ft_printf_parse(format[i], &args);
			// count++;
		}
		i++;
	}
	va_end(args);
	return(count);
}

int	main(void)
{
	/*
	printf("%d\n", printf("Test string\n"));
	printf("%d\n", ft_printf("Test string\n"));
	
	//////
	
	printf("%d\n", printf("One Char: %c\n", 'A'));
	printf("%d\n", ft_printf("One Char: %c\n", 'A'));

	printf("%d\n", printf("Several Chars: %c%c%c\n", '1', '2', '3'));
	printf("%d\n", ft_printf("Several Chars: %c%c%c\n", '1', '2', '3'));
	
	//////
	
	printf("%d\n", printf("100%%%%%% ready\n"));
	printf("%d\n", ft_printf("100%%%%%% ready\n"));

	//////
	
	printf("%d\n", printf("%s", ""));
	printf("%d\n", ft_printf("%s", ""));

	printf("%d\n", printf("%s\n", "Hello"));
	printf("%d\n", ft_printf("%s\n", "Hello"));
	
	//////
	
	printf("%d\n", printf("%d\n", 123));
	printf("%d\n", ft_printf("%d\n", 123));

	printf("%d\n", printf("%d\n", 0));
	printf("%d\n", ft_printf("%d\n", 0));

	printf("%d\n", printf("%d\n", -256));
	printf("%d\n", ft_printf("%d\n", -256));

	printf("%d\n", printf("%d\n", INT_MIN));
	printf("%d\n", ft_printf("%d\n", INT_MIN)); // -2147483648

	printf("%d\n", printf("%d\n", INT_MAX));
	printf("%d\n", ft_printf("%d\n", INT_MAX)); // 2147483647
	
	

	printf("%d\n", printf("%i\n", 123));
	printf("%d\n", ft_printf("%i\n", 123));

	printf("%d\n", printf("%i\n", 0));
	printf("%d\n", ft_printf("%i\n", 0));

	printf("%d\n", printf("%i\n", -256));
	printf("%d\n", ft_printf("%i\n", -256));

	printf("%d\n", printf("%i\n", INT_MIN));
	printf("%d\n", ft_printf("%i\n", INT_MIN)); // -2147483648

	printf("%d\n", printf("%i\n", INT_MAX));
	printf("%d\n", ft_printf("%i\n", INT_MAX)); // 2147483647
	*/

	//////
	
	printf("%d\n", printf("%u", 0));
	printf("%d\n", ft_printf("%u", 0));

	printf("%d\n", printf("%u", 10));
	printf("%d\n", ft_printf("%u", 10));
	
	// printf("%d\n", printf("%u\n", 15));
	// printf("%d\n", ft_printf("%u\n", 15));

	// printf("%d\n", printf("%u\n", 16));
	// printf("%d\n", ft_printf("%u\n", 16));

	// printf("%d\n", printf("%u\n", 42));
	// printf("%d\n", ft_printf("%u\n", 42));

	// printf("%d\n", printf("%u\n", 255));
	// printf("%d\n", ft_printf("%u\n", 255));

	// printf("%d\n", printf("%u\n", UINT_MAX));
	// printf("%d\n", ft_printf("%u\n", UINT_MAX));

	// printf("%d\n", printf("%u\n", -1));
	// printf("%d\n", ft_printf("%u\n", -1));

	

	printf("%d\n", printf("%x", 0));
	printf("%d\n", ft_printf("%x", 0));

	printf("%d\n", printf("%x", 10));
	printf("%d\n", ft_printf("%x", 10));
	
	// printf("%d\n", printf("%x\n", 15));
	// printf("%d\n", ft_printf("%x\n", 15));

	// printf("%d\n", printf("%x\n", 16));
	// printf("%d\n", ft_printf("%x\n", 16));

	// printf("%d\n", printf("%x\n", 42));
	// printf("%d\n", ft_printf("%x\n", 42));

	// printf("%d\n", printf("%x\n", 255));
	// printf("%d\n", ft_printf("%x\n", 255));

	// printf("%d\n", printf("%x\n", UINT_MAX));
	// printf("%d\n", ft_printf("%x\n", UINT_MAX));

	// printf("%d\n", printf("%x\n", -1));
	// printf("%d\n", ft_printf("%x\n", -1));
	


	printf("%d\n", printf("%X", 0));
	printf("%d\n", ft_printf("%X", 0));

	printf("%d\n", printf("%X", 10));
	printf("%d\n", ft_printf("%X", 10));
	
	// printf("%d\n", printf("%X\n", 15));
	// printf("%d\n", ft_printf("%X\n", 15));

	// printf("%d\n", printf("%X\n", 16));
	// printf("%d\n", ft_printf("%X\n", 16));

	// printf("%d\n", printf("%X\n", 42));
	// printf("%d\n", ft_printf("%X\n", 42));

	// printf("%d\n", printf("%X\n", 255));
	// printf("%d\n", ft_printf("%X\n", 255));

	// printf("%d\n", printf("%X\n", UINT_MAX));
	// printf("%d\n", ft_printf("%X\n", UINT_MAX));

	// printf("%d\n", printf("%X\n", -1));
	// printf("%d\n", ft_printf("%X\n", -1));
	
	//////

	
	// char *str = NULL;
	// printf("%s\n", str);
	// ft_printf("%s\n", str);
}

// cc -Wall -Wextra -Werror ft_printf.c ft_printf_parse.c ft_printf_char.c ft_printf_str.c ft_printf_nbr.c ft_printf_unsign.c ft_printf_hex.c







// /////////////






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