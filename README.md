*This project has been created as part of the 42 curriculum by dpivovar.*

# ft_printf

## Description

In this project, I implement my own version of `printf()` from the C standard library, `ft_printf()`, to understand how the original function works.

One of the main concepts explored is **variadic functions**, which accept a variable number of arguments. Each variadic function defines its own way of knowing how many arguments it received and of which types: in `ft_printf()`, this is determined at runtime from the conversion specifiers in the format string.

The implementation reproduces the main behaviors of the original function, following the requirements of the **mandatory part** of the 42 project.

## Table of Contents

- [Function Overview](#function-overview)
  - [Prototype](#prototype)
  - [Parameters](#parameters)
  - [Return Value](#return-value)
  - [Supported Conversions](#supported-conversions)
  - [Special Cases](#special-cases)
  - [Limitations](#limitations)
- [Algorithm and Data Structures](#algorithm-and-data-structures)
  - [Algorithm Overview](#algorithm-overview)
  - [Recursive Number Conversion](#recursive-number-conversion)
  - [Output](#output)
  - [Variadic Arguments with va_list](#variadic-arguments-with-va_list)
  - [Hexadecimal Conversion](#hexadecimal-conversion)
  - [String Traversal](#string-traversal)
  - [Memory Management](#memory-management)
- [Instructions](#instructions)
  - [Requirements](#requirements)
  - [Compilation](#compilation)
  - [Installation](#installation)
  - [Usage](#usage)
- [Resources](#resources)
  - [Documentation and References](#documentation-and-references)
  - [AI Usage](#ai-usage)

## Function Overview

### Prototype

```c
int	ft_printf(const char *format, ...);
```

### Parameters

The function takes two kinds of parameters:

- `const char *format` — a pointer to a format string whose characters cannot be modified through this pointer. It contains the text to print and the specifiers that determine how the additional arguments are interpreted.
- `...` — the variable arguments, whose number and types depend on the specifiers in `format`.

### Return Value

- **On success** — the total number of characters printed.

**Note:** Error handling is minimal. The return value of `write()` is not checked, so a failed write is not reported as `-1` and processing continues. A `NULL` `format` is not handled either (see [Limitations](#limitations)).

### Supported Conversions

`ft_printf()` supports the following conversion specifiers:

| Specifier | Description |
| --- | --- |
| `%c` | Prints a single character. |
| `%s` | Prints a string. |
| `%p` | Prints a pointer address in lowercase hexadecimal, prefixed with `0x`. |
| `%d` / `%i` | Prints a signed decimal integer. |
| `%u` | Prints an unsigned decimal integer. |
| `%x` | Prints an unsigned integer in lowercase hexadecimal. |
| `%X` | Prints an unsigned integer in uppercase hexadecimal. |
| `%%` | Prints a percent sign (`%`). |

### Special Cases

#### `NULL` String (`%s`)

When a `NULL` pointer is passed to `%s`, the implementation prints `(null)`.

**Example:**
```c
#include "ft_printf.h"

int	main(void)
{
	char	*name;

	name = NULL;
	ft_printf("Name: %s\n", name);
	return (0);
}
```

**Output:**
```
Name: (null)
```

#### `NULL` Pointer (`%p`)

When a `NULL` pointer is passed to `%p`, the implementation prints `(nil)`.

**Example:**
```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Address: %p\n", NULL);
	return (0);
}
```

**Output:**
```
Address: (nil)
```

**Note:** These behaviors for `NULL` strings and pointers follow the conventions of the glibc `printf()` used as the reference on the 42 campus. They are not necessarily the same in every C library.

### Limitations

The bonus part was not implemented, so the following features are not supported:

- Formatting flags (`-`, `0`, `#`, `+` and space).
- Minimum field width.
- Precision.

In addition:

- As required by the subject, the buffer management of the original `printf()` is not implemented.
- The behavior of an **invalid conversion** (a `%` followed by a character that is not a supported specifier) is undefined by the **ISO C standard**. In this implementation, the `%` and the character after it are consumed and nothing is printed for them, and no argument is read.
- A `%` as the **last character** of the format string is not supported.
- A `NULL` `format` is not supported.
- Write errors are not detected or propagated.

## Algorithm and Data Structures

### Algorithm Overview

`ft_printf()` uses a **sequential traversal**: it reads the format string character by character, in a single pass, using an index.

The work is split among functions with specific responsibilities, so that traversing the string and printing each type of argument are not concentrated in a single function:

| Function | Responsibility |
| --- | --- |
| `ft_printf()` | Traverses the format string, initializes and ends the variable arguments and counts the characters printed. |
| `ft_printf_parse()` | Receives the specifier, retrieves the matching argument and calls the right conversion function. |
| `ft_printf_char()` | Writes a single character with `write()`. |
| `ft_printf_str()` | Prints a string, or `(null)`. |
| `ft_printf_nbr()` | Prints a signed decimal integer. |
| `ft_printf_unsigned()` | Prints an unsigned decimal integer. |
| `ft_printf_hex()` | Prints a number in hexadecimal, using the table it receives. |
| `ft_printf_pointer()` | Prints a pointer as `0x` followed by its hexadecimal value, or `(nil)`. |

At each iteration, `ft_printf()` decides how to handle the current character:

1. **Regular character** — it is written directly with `write()` and counted.
2. **`%`** — the index moves to the next character (the specifier) and `ft_printf_parse()` is called with it. The returned length is added to `count`. For `%%`, `ft_printf_parse()` prints a single `%` without reading any argument.

After each step, the index advances, so the next iteration starts right after the specifier. When the end of the string is reached, `ft_printf()` calls `va_end()` and returns `count`.

### Recursive Number Conversion

**Functions:** `ft_printf_nbr()`, `ft_printf_unsigned()` and `ft_printf_hex()`.

To print integers in decimal or hexadecimal, I chose to use **recursion**.

The main challenge is printing the digits from left to right, starting with the most significant one.

The solution is to divide the number by the base repeatedly, stacking the calls on the call stack. As those calls return, the modulo operator (`%`) yields each digit, which is printed in the correct order.

- `ft_printf_nbr()` — converts signed integers to base 10. It copies the value into a `long` to handle negative values correctly, including `INT_MIN`, and prints the sign separately.
- `ft_printf_unsigned()` — converts unsigned integers to base 10.
- `ft_printf_hex()` — converts values to base 16, using the character table it receives as an argument. It takes an `unsigned long`, large enough to hold a 64-bit address, so the same function handles both the `unsigned int` of `%x` / `%X` and the pointer of `%p`.

**Example with `1234` in base 10:**
```
Recursive calls:

1234 / 10 = 123
 123 / 10 = 12
  12 / 10 = 1

Returning from the calls:

   1 % 10 = 1
  12 % 10 = 2
 123 % 10 = 3
1234 % 10 = 4
```

**Output:**
```
1234
```

#### Why recursion?

- It reduces the code needed to print the digits in the correct order.
- It needs no temporary buffer to store the characters.
- It avoids dynamic allocation, unlike `ft_itoa()` from **libft**.
- It uses few local variables, which makes it easier to comply with the 42 **Norm**.

#### Recursion Depth

The maximum depth depends on how many digits are needed to represent the number in the chosen base. Assuming 32-bit integers and 64-bit pointers:

| Conversion | Function | Maximum calls |
| --- | --- | --- |
| `%d` / `%i` | `ft_printf_nbr()` | 10 |
| `%u` | `ft_printf_unsigned()` | 10 |
| `%x` / `%X` | `ft_printf_hex()` | 8 |
| `%p` | `ft_printf_hex()` | 16 |

For example, `INT_MIN` has 10 decimal digits and a minus sign, which `ft_printf_nbr()` handles before the recursion. The recursion depth is therefore small and bounded by the numeric types used.

### Output

**Functions:** `ft_printf_char()` and the functions that call it.

Most output goes through `ft_printf_char()`, which writes one character to standard output and returns the result of `write()`:

```c
int	ft_printf_char(char c)
{
	return (write(1, &c, 1));
}
```

`ft_printf_str()`, `ft_printf_nbr()`, `ft_printf_unsigned()` and `ft_printf_hex()` print through `ft_printf_char()`, accumulating the number of characters written. `ft_printf_pointer()` and the `NULL` case of `ft_printf_str()` write their fixed strings (`(nil)`, `(null)` and the `0x` prefix) directly with a single `write()` call.

The length returned by each function is added to `count` in `ft_printf()`, which is the value returned to the caller.

#### Performance

Since most characters are written one at a time, the implementation makes one `write()` call per character. Each system call has a cost, so this approach can be less efficient than the original `printf()`, which buffers its output. I chose to prioritize simplicity.

### Variadic Arguments with `va_list`

**Functions:** `ft_printf()` and `ft_printf_parse()`.

The main data structure used to process the variable arguments is `va_list`, provided by the `<stdarg.h>` header. It gives access to the arguments of a variadic function through the following macros:

- `va_start()` — initializes access to the variable arguments.
- `va_arg()` — retrieves the next argument, as the specified type.
- `va_end()` — ends access to the arguments.

In `ft_printf()`, a `va_list` variable is initialized with `va_start(args, format)`. Its address (`&args`) is passed to `ft_printf_parse()`, where `va_arg(*args, type)` retrieves the argument matching the specifier found.

#### Why pass `va_list` by pointer?

So that the functions share and update the same reading state, keeping the current position after each call to `va_arg()`. This way, the arguments are consumed in the correct order, without restarting from the beginning.

Since the internal representation of `va_list` is platform-dependent, using a pointer also avoids relying on the details of that representation.

### Hexadecimal Conversion

**Functions:** `ft_printf_parse()`, `ft_printf_pointer()` and `ft_printf_hex()`.

Hexadecimal conversion uses two strings as **lookup tables**:

- `"0123456789abcdef"` — lowercase.
- `"0123456789ABCDEF"` — uppercase.

A value from 0 to 15 is converted directly into its hexadecimal character, using `% 16` as the table index. The table is chosen once, by the caller, and passed to `ft_printf_hex()`:

- `ft_printf_parse()` — passes the lowercase table for `%x` and the uppercase table for `%X`.
- `ft_printf_pointer()` — passes the lowercase table for `%p`.

**Example with `3054` in base 16:**
```
Recursive calls:

3054 / 16 = 190
 190 / 16 = 11

Returning from the calls:

  11 % 16 = 11 -> b
 190 % 16 = 14 -> e
3054 % 16 = 14 -> e
```

**Output:**
```
bee
```

#### Why use a lookup table?

- It converts a digit with a single index, with no `if` to separate digits from letters.
- Printing uppercase letters only requires passing the other table, with no change to the conversion algorithm, so `ft_printf_hex()` handles `%x`, `%X` and `%p`.
- Since the caller passes the table directly, the choice is made only once, instead of being repeated at every recursive call.

### String Traversal

**Functions:** `ft_printf()` and `ft_printf_str()`.

Strings are traversed in place, with an index, without copying or modifying them, so no auxiliary structures are needed:

- `ft_printf()` — walks through `format` with the index `i`. When it finds a `%`, it increments `i` to read the specifier, so the next iteration starts after it.
- `ft_printf_str()` — walks through the string with `i`, printing each character and counting the output length.

### Memory Management

**Functions:** `ft_printf()`, `ft_printf_nbr()`, `ft_printf_unsigned()` and `ft_printf_hex()`.

The implementation does not use dynamic memory allocation. All processing relies on local variables, the variable arguments and the call stack of the recursive functions, whose depth is bounded (see [Recursion Depth](#recursion-depth)).

#### Why not use `malloc()`?

Since the conversions never need to store a variable amount of data, dynamic allocation would only add unnecessary complexity. Avoiding `malloc()` and `free()` removes the need to handle allocation failures, free memory and prevent leaks.

## Instructions

### Requirements

The following tools are required to compile the project:

- `cc` — a C compiler (e.g., Clang on macOS or GCC on Linux).
- `make` — automates the build.
- `ar` — creates the static library archive.

### Compilation

From the root directory of the repository, run:

```sh
make
```

This command compiles the source files with the `-Wall -Wextra -Werror` flags and creates the static library `libftprintf.a`.

The following `Makefile` targets are also available:

| Command | Description |
| --- | --- |
| `make` or `make all` | Compiles the library. |
| `make clean` | Removes the object files (`.o`). |
| `make fclean` | Removes the object files (`.o`) and `libftprintf.a`. |
| `make re` | Removes the generated files and recompiles the library from scratch. |

### Installation

No installation is required. `libftprintf.a` is a static library that is linked directly into a C program at compile time, as shown in [Usage](#usage) below.

### Usage

Include the `ft_printf.h` header in your C program. For example, a `main.c` file:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Hi %s, you are %d years old\n", "Ana", 20);
	ft_printf("Hex: %x / %X | Unsigned: %u | Percent: %%\n", 3054, 3054, 4294967295u);
	ft_printf("Pointer: %p | NULL string: %s\n", NULL, NULL);
	ft_printf("The first line has %d characters.\n", len);
	return (0);
}
```

Assuming `main.c` is located in the root directory of the repository, compile and link it with the library:

```sh
cc -Wall -Wextra -Werror -I. main.c libftprintf.a -o example
```

Run the resulting executable:

```sh
./example
```

**Output:**
```
Hi Ana, you are 20 years old
Hex: bee / BEE | Unsigned: 4294967295 | Percent: %
Pointer: (nil) | NULL string: (null)
The first line has 29 characters.
```

**Notes:**

- `-I.` — tells the compiler where to find `ft_printf.h` (the current directory).
- `libftprintf.a` — the library linked into the executable. As a static library, it cannot be executed on its own.
- `-o example` — sets the name of the resulting executable.

## Resources

### Documentation and References

#### Official Documentation

- **Linux Manual Pages** — used to understand the behavior, return values and edge cases of the functions and features related to the project:
  - `man 3 printf` — behavior, conversion specifiers and return values of `printf()`.
  - `man 3p fprintf` — POSIX specification of the `printf()` family, which defers to the ISO C standard and defines invalid conversion specifications as undefined behavior.
  - `man 2 write` — how the `write()` system call works, its return values and error handling.
  - `man 3 stdarg` — use of variable arguments in C.
- **42 Documentation** — the project subject was used to check the requirements, allowed functions and mandatory conversions. The Norm documentation was used as a reference for code style and organization rules.

#### Articles and Online References

- [Variadic Functions in C](https://www.geeksforgeeks.org/c/variadic-functions-in-c/) — GeeksforGeeks article used to understand how variadic functions are implemented and how they work in C.
- [Variadic functions](https://cppreference.com/c/variadic) — cppreference documentation on the `<stdarg.h>` features used to access variable arguments.

### AI Usage

*(Edit this section to describe honestly how you used AI, e.g. which tasks and what you did yourself.)*
