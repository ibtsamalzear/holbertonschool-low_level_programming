# C - Simple Calculator

## Description

A terminal-based interactive calculator written in C.

The program displays a menu, accepts user choices, performs arithmetic operations, and continues running until the user chooses to quit.

## Compilation

Compile the program using:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 calculator.c -o calculator
```

## Run Instructions

Run the program using:

```bash
./calculator
```

## Supported Operations

- Addition
- Subtraction
- Multiplication
- Division
- Quit using option 0

## Numeric Behavior

- The program uses integer input.
- Addition, subtraction, and multiplication return integer results.
- Division returns a decimal result when needed.
- Division by zero displays an error message.

## Input Validation

- Menu choices must be integers between 0 and 4.
- Invalid menu options display an error message.
- Non-numeric input displays an error message and prompts the user again.

## Known Limitations

- Decimal numbers are not supported as input.
- Addition, subtraction, and multiplication use integer values.
