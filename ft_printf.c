/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dpivovar <dpivovar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:54:01 by dpivovar          #+#    #+#             */
/*   Updated: 2026/12/04 19:10:09 by dpivovar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h> /* для printf() */
#include <stdarg.h> /* для va_list, va_start, va_arg, va_end */
#include <unistd.h> /* для write() */

int	ft_printf(const char *, ...)
{
	write(1, ..., ...)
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