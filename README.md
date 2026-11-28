# Arbitrary Precision Calculator (APC)

## Overview
An Arbitrary Precision Calculator implemented in C using doubly linked lists. The project performs arithmetic operations on large numbers beyond the range of standard C integer data types.

## Features
- Addition (`+`)
- Subtraction (`-`)
- Multiplication (`*`, `x`, `X`)
- Division (`/`)
- Modulus (`%`)
- Exponentiation (`^`)
- Handles positive and negative operands.
- Supports decimal values.
- Uses linked-list-based arithmetic to process large numbers.
- Division results are calculated up to 6 decimal places.

## Data Structure
The project uses a **doubly linked list** to store numbers in chunks.

Each node stores a portion of the number, using base 10000 representation. This allows the calculator to process numbers much larger than the standard integer limits.

## Project Structure

| File | Description |
|---|---|
| `main.c` | Main function and operation selection |
| `apc.c` | Input validation and linked-list utility functions |
| `apc.h` | Header file containing structures, macros and function declarations |
| `add.c` | Addition implementation |
| `sub.c` | Subtraction implementation |
| `mult.c` | Multiplication and exponentiation implementation |
| `divi.c` | Division and modulus implementation |

## Compilation

Compile the project using GCC:

```bash
gcc -Wall -Wextra main.c apc.c add.c sub.c mult.c divi.c -o apc
```

## Usage

```bash
./apc <operand1> <operator> <operand2>
```

### Examples

```bash
./apc 12345678901234567890 + 98765432109876543210
./apc 10000000000000000000 - 1
./apc 25 '*' 4
./apc 100 / 3
./apc 17 % 5
./apc 2 ^ 10
```

## Concepts Used
- C Programming
- Doubly Linked Lists
- Dynamic Memory Allocation
- Pointers
- Command-Line Arguments
- Arithmetic Algorithms
- Modular Programming
- File Organisation and Header Files

## Author
Navya P
