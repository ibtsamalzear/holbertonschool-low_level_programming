# Singly Linked Lists

## Description

This project introduces singly linked lists in the C programming language.

A singly linked list is a data structure made of nodes. Each node contains:
- A string (`str`).
- The length of the string (`len`).
- A pointer to the next node (`next`).

## Task 0: Print list

The `print_list` function prints all nodes in a linked list.

**Prototype:**
```c
size_t print_list(const list_t *h);
```

**Return:** The number of nodes in the list.

If a node's `str` is `NULL`, the function prints `[0] (nil)`.

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89
```