/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:54:01 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/09 17:53:30 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

#include <stdio.h> /* для printf() */

// функция printf() возвращает int, т.е общее количество напечатанных символов 
// или она возвращает -1 при ошибке

// могут пригодится функции: ft_putchar_fd, ft_putstr_fd, ft_strlen

/*
void	ft_putstr(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		write(1, &str[i], 1);
		i++;
	}
	// наша функция должна возвращать длину строки
}
*/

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
			if (format[i] == 'c')
			{
				char c;
				c = va_arg(args, int);
				write(1, &c, 1);
				count++;
			}
			if (format[i] == '%')
			{
				write(1, "%", 1);
				count++;
			}
		}
		
	


		
		// else if (format[i] == '%')
		// {
		// 	if (format[i + 1] == 'c')
		// 	{
		// 		ft_printf_char(va_arg(args, int));
		// 	}
		// 	if(format[i + 1] == '%')
		// 	{
		// 		write(1, "%", 1);
		// 	}
		// }
		i++;
	}

	va_end(args);
	
	return(count);
	
	

	
	

	
	
	
	
	// %c
	// %s
	// %p
	// %d
	// %i
	// %u
	// %x
	// %X
	// %%
}

/*
static parser ()
{
	%
	
	va_list *
	
	if / else if
	
}
*/




int	main(void)
{
	printf("%d\n", printf("Test string\n"));
	printf("%d\n", ft_printf("Test string\n"));
	
	printf("%d\n", printf("One Char: %c\n", 'A'));
	printf("%d\n", ft_printf("One Char: %c\n", 'A'));

	printf("%d\n", printf("Several Chars: %c%c%c\n", '1', '2', '3'));
	printf("%d\n", ft_printf("Several Chars: %c%c%c\n", '1', '2', '3'));
	
	printf("%d\n", printf("100%% ready\n"));
	printf("%d\n", ft_printf("100%% ready\n"));
	
	
	
	
	
	// printf("%d\n", ft_printf("%c\n", 'A'));
	// printf("%d\n", printf("%c\n", 'A'));

	// printf("%d\n", ft_printf("2. Число: %d\n", 88));
	// printf("%d\n", printf("2. Число: %d\n", 88));
	
	// ft_printf("Test\n");
	// printf("Test\n");

	// printf("%d + %d = %d\n", 2, 3, 5);

	// char *str = NULL;
	// printf("%s\n", str);


	
	

	
}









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