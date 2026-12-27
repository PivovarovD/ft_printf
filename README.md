*This project has been created as part of the 42 curriculum by dpivovar.*

# ft_printf

## Description

This project recreates the core functionality of the standard C library function `printf()` as `ft_printf()`. Its main purpose is to gain a practical understanding of formatted output and **variadic functions** in C.

Variadic functions accept a variable number of arguments whose count and types are not fixed at compile time. In `ft_printf()`, the format string acts as the blueprint at runtime: each conversion specifier tells the function what type of argument to read next and how to display it.

This implementation covers the **mandatory part** of the 42 project and complies with the 42 **Norm**.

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
  - [Output and Error Handling](#output-and-error-handling)
  - [Variadic Arguments with `va_list`](#variadic-arguments-with-va_list)
  - [Hexadecimal Base Strings](#hexadecimal-base-strings)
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

- `const char *format` — a pointer to a null-terminated, read-only format string containing literal text and conversion specifiers that describe how the remaining arguments should be formatted.
- `...` — a variable list of arguments matching the conversion specifiers inside `format`.

### Return Value

- **On success** — the total number of characters written to standard output.
- **On error** — `-1`, which happens when:
  - `format` is `NULL`.
  - A trailing `%` appears right before the null terminator (`'\0'`).
  - Any underlying `write()` call fails and returns a negative value.

**Note:** Because output is written directly without buffering, if a write error occurs mid-string, any characters already sent to standard output remain printed even though the function returns `-1`.

### Supported Conversions

`ft_printf()` handles the following mandatory conversions:

| Specifier | Description |
| --- | --- |
| `%c` | Outputs a single character. |
| `%s` | Outputs a null-terminated string. |
| `%p` | Outputs a pointer address in lowercase hexadecimal, prefixed with `0x`. |
| `%d` / `%i` | Outputs a signed base-10 integer. |
| `%u` | Outputs an unsigned base-10 integer. |
| `%x` | Outputs an unsigned integer in lowercase hexadecimal. |
| `%X` | Outputs an unsigned integer in uppercase hexadecimal. |
| `%%` | Outputs a literal percent sign (`%`). |

### Special Cases

#### `NULL` String (`%s`)

If a `NULL` pointer is passed for `%s`, `ft_printf_str()` writes `(null)` directly using `write(1, "(null)", 6)`.

**Example:**
```c
#include "ft_printf.h"

int	main(void)
{
	char	*label;

	label = NULL;
	ft_printf("Status: %s\n", label);
	return (0);
}
```

**Output:**
```text
Status: (null)
```

#### `NULL` Pointer (`%p`)

If a `NULL` pointer is passed for `%p`, `ft_printf_pointer()` writes `(nil)` directly using `write(1, "(nil)", 5)`.

**Example:**
```c
#include "ft_printf.h"

int	main(void)
{
	void	*ref;

	ref = NULL;
	ft_printf("Ref: %p\n", ref);
	return (0);
}
```

**Output:**
```text
Ref: (nil)
```

**Note:** Printing `(null)` and `(nil)` matches the behavior of glibc's `printf()` on Linux, which is commonly used as the reference implementation. Other C standard libraries may format `NULL` values differently.

### Limitations

The bonus section is not implemented, so the following features are not supported:

- Conversion flags (`-`, `0`, `#`, `+`, and space).
- Minimum field width.
- Precision.

As specified by the subject, this version also does not implement the internal buffering of the standard `printf()`.

## Algorithm and Data Structures

### Algorithm Overview

`ft_printf()` performs a single-pass, left-to-right scan of the format string. To keep each function short and readable (and within the 42 Norm's 25-line limit), the core logic in `ft_printf.c` is divided into three functions, while the actual conversion routines live in separate `.c` files:

| Function | Responsibility |
| --- | --- |
| `ft_printf()` | Validates `format != NULL`, manages `va_start()` and `va_end()` in a single place, and delegates scanning to `ft_printf_checker()`. |
| `ft_printf_checker()` *(static)* | Loops through `format` using an integer index, handles regular characters and `%` sequences, checks for errors, and accumulates the character count. |
| `ft_printf_parse()` *(static)* | Dispatches a specifier character to the corresponding helper function and returns the number of characters printed (or `-1` on error, `0` if unrecognized). |
| `ft_printf_char()` | Writes a single character to file descriptor `1` via `write()`. |

During each iteration of `ft_printf_checker()`:

1. **Regular character (`format[i] != '%'`)** — passes the character to `ft_printf_char()`.
2. **Percent sign at end of string (`format[i + 1] == '\0'`)** — stops immediately and returns `-1` so `ft_printf()` can cleanly call `va_end()` and return `-1`.
3. **Conversion sequence** — advances the index (`i++`) to the specifier and calls `ft_printf_parse(format[i], args)`.
   - If the specifier matches one of `%`, `c`, `s`, `d`, `i`, `u`, `x`, `X`, or `p`, the corresponding helper is invoked and its return value is forwarded directly.
   - If the specifier is unrecognized, `ft_printf_parse()` prints nothing and returns `0` (in ISO C, unknown conversion specifiers are undefined behavior).

After each step, if the returned value is negative (`res < 0`), `ft_printf_checker()` stops and returns `-1`. Otherwise, it adds `res` to `count` and moves to the next character.

### Recursive Number Conversion

**Functions:** `ft_printf_nbr()`, `ft_printf_unsigned()`, and `ft_printf_hex()`.

Numeric conversions are implemented recursively so that digits are printed from most significant to least significant without allocating a buffer.

Each call divides the number by its base (`10` or `16`) until a single digit remains. As the call stack unwinds, each frame outputs `n % base` in the right order:

- `ft_printf_nbr()` — prints signed decimal integers. It copies the `int` argument into a `long` variable before negating negative values, safely avoiding signed overflow on `INT_MIN` (`-2147483648`).
- `ft_printf_unsigned()` — prints unsigned base-10 integers.
- `ft_printf_hex()` — prints base-16 values using the `base` string provided by the caller. Because the parameter is `unsigned long`, the same function handles both 32-bit `unsigned int` values (`%x`, `%X`) and pointer addresses (`%p`).

**Example with `4709` in base 10:**
```text
Recursive calls (dividing down):
4709 / 10 = 470
 470 / 10 = 47
  47 / 10 = 4

Unwinding (printing remainders):
   4 % 10 = 4
  47 % 10 = 7
 470 % 10 = 0
4709 % 10 = 9
```

**Output:**
```text
4709
```

#### Why recursion?

- Keeps the conversion logic concise and easy to follow.
- Requires no temporary character buffer.
- Avoids heap allocation (`malloc()` / `free()`).
- Uses very few local variables, which helps satisfy the 42 Norm.

#### Recursion Depth

Assuming 32-bit `int` / `unsigned int` and 64-bit `unsigned long` pointers, the call stack depth is strictly bounded:

| Conversion | Function | Maximum depth |
| --- | --- | --- |
| `%d` / `%i` | `ft_printf_nbr()` | 10 |
| `%u` | `ft_printf_unsigned()` | 10 |
| `%x` / `%X` | `ft_printf_hex()` | 8 |
| `%p` | `ft_printf_hex()` | 16 |

### Output and Error Handling

**Functions:** `ft_printf_char()`, `ft_printf_str()`, `ft_printf_nbr()`, `ft_printf_unsigned()`, `ft_printf_hex()`, `ft_printf_pointer()`, `ft_printf_checker()`, and `ft_printf()`.

All single-character output goes through `ft_printf_char()`, which writes to file descriptor `1` (standard output) and converts any negative return value from `write()` into `-1`:

```c
int	ft_printf_char(char c)
{
	if (write(1, &c, 1) < 0)
		return (-1);
	return (1);
}
```

For fixed literal strings, `ft_printf_str()` and `ft_printf_pointer()` call `write()` directly for `(null)`, `(nil)`, and the `0x` prefix. Every helper checks the return value of its inner calls:

- **Fixed-length calls** (`ft_printf_char()`): because a successful call always writes exactly `1` character, the caller only checks `if (ft_printf_char(...) < 0) return (-1);` and then increments `len++` (or `i++`).
- **Variable-length calls** (recursive calls, `write(1, "0x", 2)`, and `ft_printf_parse()`): the return value is stored in a local `res` variable, checked against `res < 0`, and then added to the running total (`len += res` / `count += res`).

If any write fails, `-1` propagates all the way back to `ft_printf()`, which closes the `va_list` with `va_end(args)` in one centralized place and returns `-1`.

#### Performance Note

Writing one character at a time triggers one `write()` system call per character. That is slower than the buffered output of standard `printf()`, but it keeps the implementation straightforward and guarantees immediate error propagation.

### Variadic Arguments with `va_list`

**Functions:** `ft_printf()`, `ft_printf_checker()`, and `ft_printf_parse()`.

Variable arguments are managed with the `<stdarg.h>` interface:

- `va_start(args, format)` — initializes `args` right after the last named parameter (`format`), executed only after confirming `format != NULL`.
- `va_arg(*args, type)` — retrieves the next argument with the expected type and advances the cursor. For `%c`, `int` is used because of C's default argument promotions.
- `va_end(args)` — cleans up the argument list.

`ft_printf()` owns both `va_start()` and `va_end()`. It passes the address `&args` (`va_list *`) to `ft_printf_checker()`, which forwards that same pointer `args` to `ft_printf_parse()`.

#### Why pass `va_list *` instead of `va_list`?

Passing a pointer guarantees that `va_arg(*args, ...)` always advances the **original** `va_list` inside `ft_printf()`, rather than a local copy. This avoids platform-dependent bugs across architectures where `va_list` is implemented differently.

### Hexadecimal Base Strings

**Functions:** `ft_printf_parse()`, `ft_printf_pointer()`, and `ft_printf_hex()`.

Hexadecimal formatting uses base lookup strings passed straight to `ft_printf_hex()`:

- `"0123456789abcdef"` — passed by `ft_printf_parse()` for `%x` and by `ft_printf_pointer()` for `%p`.
- `"0123456789ABCDEF"` — passed by `ft_printf_parse()` for `%X`.

Using `% 16` as an index into `base` maps every remainder (`0`–`15`) directly to its hexadecimal character, allowing one shared function to handle lowercase, uppercase, and pointer addresses without duplicating logic.

**Example with `673` in base 16:**
```text
Recursive calls:
673 / 16 = 42
 42 / 16 = 2

Unwinding:
  2 % 16 = 2  -> '2'
 42 % 16 = 10 -> 'a'
673 % 16 = 1  -> '1'
```

**Output:**
```text
2a1
```

### String Traversal

**Functions:** `ft_printf_checker()` and `ft_printf_str()`.

Strings are read in place using integer indices (`i`) without copying or modifying the input:

- `ft_printf_checker()` scans `format[i]` until `'\0'`, checking `format[i + 1]` when it encounters `'%'`.
- `ft_printf_str()` iterates through `str[i]` until `'\0'`, printing one character at a time and returning `i` as the total count.

### Memory Management

No dynamic memory allocation (`malloc()` / `free()`) is used anywhere in the project. Everything operates on local stack variables, the variadic argument list, and bounded recursion frames, eliminating heap allocation failures and memory leaks.

## Instructions

### Requirements

- `cc` — C compiler (Clang or GCC).
- `make` — build automation tool.
- `ar` — archiver used to create the static library.

### Compilation

From the root of the repository, run:

```sh
make
```

This compiles all source files with `-Wall -Wextra -Werror` and archives them into `libftprintf.a`.

Available `Makefile` targets:

| Command | Description |
| --- | --- |
| `make` or `make all` | Builds `libftprintf.a`. |
| `make clean` | Deletes object files (`.o`). |
| `make fclean` | Deletes object files (`.o`) and `libftprintf.a`. |
| `make re` | Runs `fclean` followed by `all` to rebuild from scratch. |

### Installation

No installation is needed. Link `libftprintf.a` directly when compiling your program.

### Usage

Include `ft_printf.h` in your source file. For example, `main.c`:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Player: %s | Score: %d\n", "Leo", -42);
	ft_printf("Hex: %x / %X | Max u: %u | Done: 100%%\n", 673, 673, 4294967295u);
	ft_printf("Null str: %s | Null ptr: %p\n", NULL, NULL);
	ft_printf("Line 1 length: %d\n", len);
	return (0);
}
```

Compile and link `main.c` with `libftprintf.a` (assuming all files are in the project root):

```sh
cc -Wall -Wextra -Werror -I. main.c libftprintf.a -o test_printf
```

Run the executable:

```sh
./test_printf
```

**Output:**
```text
Player: Leo | Score: -42
Hex: 2a1 / 2A1 | Max u: 4294967295 | Done: 100%
Null str: (null) | Null ptr: (nil)
Line 1 length: 25
```

## Resources

### Documentation and References

#### Official Documentation

- **Manual Pages** — consulted for specifications, return values, and edge cases:
  - `man 3 printf` — formatting behavior, conversions, and return values.
  - `man 2 write` — system call semantics and error handling.
  - `man 3 stdarg` — `va_list`, `va_start`, `va_arg`, and `va_end`.
- **42 Documentation** — the project subject (mandatory requirements) and the 42 Norm (style and structure rules).

#### Online References

- [Variadic Functions in C — GeeksforGeeks](https://www.geeksforgeeks.org/c/variadic-functions-in-c/)
- [Variadic functions — cppreference](https://cppreference.com/c/variadic)

### AI Usage

I used Gemini as a tutor to understand how variadic functions and `va_list` pointers work in C, review my implementation, plan error propagation for `write()` failures, and ensure compliance with the 42 Norm.