*This project has been created as part of the 42 curriculum by dpivovar.*

# ft_printf

## Description

In this project, I implement my own version of `printf()` from the C standard library, `ft_printf()`, to understand how the original function works under the hood.

One of the main concepts explored is **variadic functions**, which accept a variable number of arguments. Each variadic function defines its own way of knowing how many arguments it received and of which types: in `ft_printf()`, this is determined at runtime from the conversion specifiers in the format string.

The implementation reproduces the main behaviors of the original function, following the requirements of the **mandatory part** of the 42 project and complying with the 42 **Norm**.

## Table of Contents

* [Function Overview](#function-overview)

  * [Prototype](#prototype)

  * [Parameters](#parameters)

  * [Return Value](#return-value)

  * [Supported Conversions](#supported-conversions)

  * [Special Cases](#special-cases)

  * [Limitations](#limitations)

* [Algorithm and Data Structures](#algorithm-and-data-structures)

  * [Algorithm Overview](#algorithm-overview)

  * [Recursive Number Conversion](#recursive-number-conversion)

  * [Output and Error Handling](#output-and-error-handling)

  * [Variadic Arguments with va_list](#variadic-arguments-with-va_list)

  * [Base Strings for Hexadecimal Conversion](#base-strings-for-hexadecimal-conversion)

  * [String Traversal](#string-traversal)

  * [Memory Management](#memory-management)

* [Instructions](#instructions)

  * [Requirements](#requirements)

  * [Compilation](#compilation)

  * [Installation](#installation)

  * [Usage](#usage)

* [Resources](#resources)

  * [Documentation and References](#documentation-and-references)

  * [AI Usage](#ai-usage)

## Function Overview

### Prototype

```
int	ft_printf(const char *format, ...);

```

### Parameters

The function takes two kinds of parameters:

* `const char *format` — a pointer to a format string whose characters cannot be modified through this pointer. It contains literal text to print and conversion specifiers that determine how the additional arguments are interpreted.

* `...` — the variable arguments, whose number and types depend on the specifiers in `format`.

### Return Value

* **On success** — the total number of characters printed.

* **On error** — `-1`, in the following cases:

  * `format` is `NULL`.

  * A trailing lone `%` appears at the end of `format` (`format[i + 1] == '\0'`).

  * A call to `write()` fails (returns `< 0`).

**Note:** Because output is not buffered, a write error or a trailing `%` can occur after part of the output has already been printed. Those characters remain in standard output even though the function returns `-1`.

### Supported Conversions

`ft_printf()` supports the following conversion specifiers:

| Specifier | Description | 
| ----- | ----- | 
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

When a `NULL` pointer is passed to `%s`, the implementation prints `(null)` using `write(1, "(null)", 6)`.

**Example:**

```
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

When a `NULL` pointer is passed to `%p`, the implementation prints `(nil)` using `write(1, "(nil)", 5)`.

**Example:**

```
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

**Note:** These behaviors for `NULL` strings and pointers follow the conventions of the glibc `printf()` used as the reference on the 42 campus. They may differ in other C standard library implementations.

### Limitations

The bonus part was not implemented, so the following features are not supported:

* Formatting flags (`-`, `0`, `#`, `+`, and space).

* Minimum field width.

* Precision.

In addition, as required by the subject, the buffer management of the original `printf()` is not implemented.

## Algorithm and Data Structures

### Algorithm Overview

`ft_printf()` uses a **sequential traversal**: it reads the format string character by character in a single pass.

The work is split across focused functions to keep the code modular, readable, and compliant with the 42 Norm (25-line function limit):

| Function | File | Responsibility | 
| ----- | ----- | ----- | 
| `ft_printf()` | `ft_printf.c` | Validates `format != NULL`, manages `va_start()` / `va_end()`, and returns the final count or `-1`. | 
| `ft_printf_checker()` | `ft_printf.c` (static) | Loops through `format`, dispatches regular characters and `%` specifiers, checks for errors, and accumulates `count`. | 
| `ft_printf_parse()` | `ft_printf.c` (static) | Matches a conversion specifier, reads the next argument via `va_arg()`, and calls the corresponding helper. | 
| `ft_printf_char()` | `ft_printf_char.c` | Writes a single character to stdout with `write()`. | 
| `ft_printf_str()` | `ft_printf_str.c` | Writes a string (or `(null)` if `NULL`). | 
| `ft_printf_nbr()` | `ft_printf_nbr.c` | Prints a signed decimal integer recursively. | 
| `ft_printf_unsigned()` | `ft_printf_unsigned.c` | Prints an unsigned decimal integer recursively. | 
| `ft_printf_hex()` | `ft_printf_hex.c` | Prints an unsigned integer in hexadecimal using a provided base string. | 
| `ft_printf_pointer()` | `ft_printf_pointer.c` | Prints a pointer address as `0x` + lowercase hex (or `(nil)` if `NULL`). | 

Inside `ft_printf_checker()`, the string is scanned using an index `i`:

1. **Regular character** (`format[i] != '%'`) — calls `ft_printf_char(format[i])`.

2. **Conversion specifier** (`format[i] == '%'`):

   * If the next character is `'\0'` (trailing `%`), returns `-1` immediately so `ft_printf()` can call `va_end()` and return `-1`.

   * Otherwise advances `i` and calls `ft_printf_parse(format[i], args)`.

3. **Unknown specifier** — if `specifier` does not match any supported conversion in `ft_printf_parse()`, the function returns `0` without printing anything or consuming an argument. (The ISO C standard classifies invalid conversion specifications as undefined behavior.)

After each iteration, if `res < 0`, `ft_printf_checker()` returns `-1` immediately; otherwise it adds `res` to `count` and advances `i`.

### Recursive Number Conversion

**Functions:** `ft_printf_nbr()`, `ft_printf_unsigned()`, and `ft_printf_hex()`.

To print integers in decimal or hexadecimal from left to right (starting with the most significant digit), the implementation uses **recursion**:

* `ft_printf_nbr()` — converts signed integers to base 10. It copies `int n` into a `long nbr` before negating negative values so that `INT_MIN` (`-2147483648`) does not overflow.

* `ft_printf_unsigned()` — converts `unsigned int` values to base 10.

* `ft_printf_hex()` — converts `unsigned long` values to base 16 using a base lookup string passed by the caller. Using `unsigned long` lets the same function handle both 32-bit `unsigned int` (`%x`, `%X`) and 64-bit pointer addresses (`%p`).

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

* Keeps the code concise and easy to read.

* Avoids allocating temporary buffers or using `malloc()` / `free()`.

* Uses very few local variables, helping each function stay within the 42 Norm.

#### Recursion Depth

Assuming 32-bit `int` / `unsigned int` and 64-bit pointers:

| Conversion | Function | Maximum calls | 
| ----- | ----- | ----- | 
| `%d` / `%i` | `ft_printf_nbr()` | 10 | 
| `%u` | `ft_printf_unsigned()` | 10 | 
| `%x` / `%X` | `ft_printf_hex()` | 8 | 
| `%p` | `ft_printf_hex()` | 16 | 

The recursion depth is small and strictly bounded by the size of the numeric types.

### Output and Error Handling

Every `write()` call in the project is checked for failure (`< 0`):

* **`ft_printf_char()`** writes a single character with `write(1, &c, 1)` and returns `-1` on error or `1` on success.

* **`ft_printf_str()`** checks each `ft_printf_char()` call inside its loop and returns `-1` immediately if any write fails. For `NULL`, it returns the result of `write(1, "(null)", 6)`.

* **`ft_printf_pointer()`** returns `write(1, "(nil)", 5)` for `NULL`. Otherwise it checks both `write(1, "0x", 2)` and `ft_printf_hex()` for `< 0`.

* **Recursive functions (`ft_printf_nbr`, `ft_printf_unsigned`, `ft_printf_hex`)** save the return value of recursive calls in `res` so they can detect `-1` and propagate it up the call stack. For single-character outputs via `ft_printf_char()`, the return value is known to be `1` on success, so they check `< 0` directly and increment `len++`.

* **`ft_printf()`** centralizes `va_start()` and `va_end()`. Whenever `ft_printf_checker()` returns `-1`, `ft_printf()` always calls `va_end(args)` before returning `-1`.

### Variadic Arguments with `va_list`

**Functions:** `ft_printf()`, `ft_printf_checker()`, and `ft_printf_parse()`.

Variable arguments are managed with `<stdarg.h>`:

* `va_start(args, format)` — initializes `args` right after the last fixed parameter (`format`).

* `va_arg(*args, type)` — retrieves the next argument with the expected type (including `int` for `%c`, due to default argument promotions in C) and advances the reading position.

* `va_end(args)` — cleans up `args` before returning.

`ft_printf()` validates `if (format == NULL)` **before** calling `va_start()`, ensuring `va_start()` is never called without a matching `va_end()`. The address `&args` (`va_list *`) is passed to `ft_printf_checker()` and forwarded to `ft_printf_parse()` so all functions share and advance the exact same argument state across all platforms.

### Base Strings for Hexadecimal Conversion

**Functions:** `ft_printf_parse()`, `ft_printf_pointer()`, and `ft_printf_hex()`.

Hexadecimal conversion uses base strings as **lookup tables**, indexing them with `n % 16`:

* Lowercase (`%x` and `%p`): `"0123456789abcdef"`

* Uppercase (`%X`): `"0123456789ABCDEF"`

This allows a single `ft_printf_hex()` function to handle `%x`, `%X`, and `%p` without duplicating conversion logic.

**Example with `3054` in base 16:**

```
Recursive calls:

3054 / 16 = 190
 190 / 16 = 11

Returning from the calls:

  11 % 16 = 11 -> 'b'
 190 % 16 = 14 -> 'e'
3054 % 16 = 14 -> 'e'

```

**Output:**

```
bee

```

### String Traversal

Strings are traversed in place using an index `i`, without copying or modifying them:

* `ft_printf_checker()` iterates over `format` with `i`, incrementing an extra time when reading a specifier after `%`.

* `ft_printf_str()` iterates over `str` with `i`, counting printed characters as it goes.

### Memory Management

The project uses **no dynamic memory allocation** (`malloc` / `free`). All operations rely on local stack variables, `va_list`, and bounded recursion, preventing memory leaks and allocation failures.

## Instructions

### Requirements

* `cc` — a C compiler (Clang or GCC).

* `make` — build automation tool.

* `ar` — archiver used to create the static library `libftprintf.a`.

### Compilation

From the root directory of the repository, run:

```
make

```

This compiles all source files with `-Wall -Wextra -Werror` and creates the static library `libftprintf.a`.

Available `Makefile` targets:

| Command | Description | 
| ----- | ----- | 
| `make` or `make all` | Compiles the library (`libftprintf.a`). | 
| `make clean` | Removes object files (`.o`). | 
| `make fclean` | Removes object files (`.o`) and `libftprintf.a`. | 
| `make re` | Rebuilds the library from scratch. | 

### Installation

No installation is required. `libftprintf.a` is a static library linked directly into your C program at compile time.

### Usage

Include `ft_printf.h` in your source file (for example, `main.c`):

```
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

Compile and link with `libftprintf.a` from the repository root:

```
cc -Wall -Wextra -Werror -I. main.c libftprintf.a -o example

```

Run the executable:

```
./example

```

**Output:**

```
Hi Ana, you are 20 years old
Hex: bee / BEE | Unsigned: 4294967295 | Percent: %
Pointer: (nil) | NULL string: (null)
The first line has 29 characters.

```

## Resources

### Documentation and References

#### Official Documentation

* **Linux Manual Pages**:

  * `man 3 printf` — behavior, conversion specifiers, and return values of `printf()`.

  * `man 3p fprintf` — POSIX specification of the `printf()` family.

  * `man 2 write` — behavior, return values, and error handling of `write()`.

  * `man 3 stdarg` — usage of `va_list`, `va_start`, `va_arg`, and `va_end`.

* **42 Documentation** — project subject requirements and the 42 Norm.

#### Articles and Online References

* [Variadic Functions in C — GeeksforGeeks](https://www.geeksforgeeks.org/c/variadic-functions-in-c/)

* [Variadic functions — cppreference](https://cppreference.com/c/variadic)

### AI Usage

I used Gemini as a tutor to better understand variadic functions (`va_list`, passing by pointer), error propagation for `write()`, recursion, and Norminette refactoring.