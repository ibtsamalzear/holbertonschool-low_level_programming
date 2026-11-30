# AI Memory Visualizer - Step-by-Step Memory Maps

## 1. Objective

The objective of this analysis is to build an explicit mental model of memory behavior in C programs.

The analysis distinguishes stack memory from heap memory, tracks pointer values and aliases, explains object lifetimes, and validates the observations against actual program execution.

The four programs analyzed are:

- stack_example.c
- heap_example.c
- aliasing_example.c
- crash_example.c

All four programs were compiled using the provided Makefile and executed normally. Their behavior was also investigated using Valgrind.

---

## 2. Stack Memory vs Heap Memory

### Stack

Stack memory is used for function calls and automatic local variables.

Important properties:

- A function call creates a new stack frame.
- Local variables belong to the function invocation in which they are declared.
- A local variable's lifetime ends when its function invocation returns.
- Recursive calls create separate stack frames.
- A pointer variable stored on the stack is different from the memory it points to.

### Heap

Heap memory is dynamically allocated using functions such as malloc().

Important properties:

- Allocated memory remains allocated until it is released using free(), or until the process terminates.
- A pointer variable can refer to a heap allocation.
- Multiple pointers can refer to the same heap allocation.
- Calling free() releases the allocation but does not automatically change other pointer variables that contain its address.
- Accessing an allocation after it has been freed is undefined behavior.

The stack and heap are separate memory regions with different allocation and lifetime rules.

---

## 3. Program 1: stack_example.c

### 3.1 Execution overview

The program starts by calling:

    walk_stack(0, 3);

The function recursively calls itself until depth reaches 3.

Each invocation declares:

    int marker = depth * 10;

It also calls:

    dump_frame("enter", depth);

The dump_frame() function declares its own local variables:

    int local_int = 100 + depth;
    char local_buf[16];
    int *p_local = &local_int;

These variables belong to the dump_frame() invocation, not to walk_stack().

### 3.2 Step-by-step stack maps

Conceptual stack state during the recursive calls:

Step 1: walk_stack(0) enters.

    Active stack frames:
    +--------------------------+
    | walk_stack(0)            |
    | depth = 0                |
    | marker = 0               |
    +--------------------------+

    Heap: No explicit heap allocation.

Step 2: walk_stack(1) enters.

    +--------------------------+
    | walk_stack(1)            |
    | depth = 1                |
    | marker = 10              |
    +--------------------------+
    | walk_stack(0)            |
    | depth = 0                |
    | marker = 0               |
    +--------------------------+

    Both marker variables exist simultaneously.
    They belong to different function invocations.

Step 3: walk_stack(2) enters.

    +--------------------------+
    | walk_stack(2)            |
    | depth = 2                |
    | marker = 20              |
    +--------------------------+
    | walk_stack(1)            |
    | depth = 1                |
    | marker = 10              |
    +--------------------------+
    | walk_stack(0)            |
    | depth = 0                |
    | marker = 0               |
    +--------------------------+

Step 4: walk_stack(3) enters.

    +--------------------------+
    | walk_stack(3)            |
    | depth = 3                |
    | marker = 30              |
    +--------------------------+
    | walk_stack(2)            |
    | depth = 2                |
    | marker = 20              |
    +--------------------------+
    | walk_stack(1)            |
    | depth = 1                |
    | marker = 10              |
    +--------------------------+
    | walk_stack(0)            |
    | depth = 0                |
    | marker = 0               |
    +--------------------------+

At this point, four walk_stack() invocations are active.

### 3.3 dump_frame() local variables

Whenever dump_frame() is called, it creates another temporary stack frame.

For example, during dump_frame("enter", 2):

    dump_frame(2) frame:
    +--------------------------+
    | local_int = 102          |
    | local_buf[16]            |
    | p_local                  |
    +--------------------------+

    p_local = address of local_int

The pointer p_local refers to local_int within the same dump_frame() invocation.

When dump_frame() returns:

- local_int ceases to exist.
- local_buf ceases to exist.
- p_local ceases to exist.
- The walk_stack() frame that called it remains active.

The program does not retain p_local after dump_frame() returns.

### 3.4 Function return order

After reaching depth 3, the recursive calls return in reverse order:

    walk_stack(3) returns
    walk_stack(2) returns
    walk_stack(1) returns
    walk_stack(0) returns

This is Last In, First Out (LIFO) behavior.

Each walk_stack() invocation keeps its own marker variable alive until that invocation returns.

### 3.5 Observed results

Normal execution showed:

- Entry depths: 0, 1, 2, 3.
- Exit depths: 3, 2, 1, 0.
- Different local variable addresses across recursive invocations.
- The marker address remained associated with its own invocation during entry and exit.

Valgrind reported:

    in use at exit: 0 bytes in 0 blocks
    All heap blocks were freed -- no leaks are possible
    ERROR SUMMARY: 0 errors

Conclusion:

The program demonstrates separate stack frames and automatic variable lifetimes. No explicit heap allocation or memory error was detected.

---

## 4. Program 2: heap_example.c

### 4.1 Structure and allocation

The program defines:

    typedef struct Person
    {
        char *name;
        int age;
    } Person;

The person_new() function allocates:

1. A Person structure.
2. A separate character array for the person's name.

For Alice:

    p = malloc(sizeof(Person));
    p->name = malloc(len + 1);

For the name "Alice":

    A l i c e \0

There are six allocated bytes because the string needs five characters plus the terminating null byte.

For Bob:

    B o b \0

There are four allocated bytes.

### 4.2 Memory map after both allocations

Conceptual memory map:

    STACK
    +--------------------------+
    | alice                    | --------+
    | bob                      | -----+  |
    +--------------------------+     |  |
                                     |  |
    HEAP                             |  |
    +--------------------------+     |  |
    | Person: Alice            | <---+  |
    | name pointer ------------|--------+
    | age = 30                 |
    +--------------------------+
    | "Alice\0"                |
    +--------------------------+

    +--------------------------+
    | Person: Bob              | <---+
    | name pointer ------------|-----+
    | age = 41                 |
    +--------------------------+
    | "Bob\0"                  |
    +--------------------------+

The actual structure size and addresses depend on the platform and compiler.

The important detail is that each Person structure and each name allocation are separate heap objects.

### 4.3 Freeing Bob

The program executes:

    free(bob->name);
    free(bob);

Memory changes:

- Bob's name allocation is released.
- Bob's Person allocation is released.
- Alice's allocations remain allocated.

The bob pointer variable still exists in main(), but its previous target has been freed. The program does not use it again.

### 4.4 Freeing Alice

The program calls:

    person_free_partial(alice);

The function contains:

    free(p);

This releases Alice's Person structure.

However, it does not execute:

    free(p->name);

Before the Person structure is released, its name pointer is the only program pointer to Alice's separately allocated name.

After free(p), that pointer field no longer exists because the structure's lifetime has ended.

The six-byte name allocation remains allocated, but the program has lost the pointer needed to reach it.

### 4.5 Memory map after Alice's partial cleanup

    STACK
    +--------------------------+
    | alice variable           |
    +--------------------------+

    HEAP
    +--------------------------+
    | Alice Person structure   |
    | FREED                    |
    +--------------------------+

    +--------------------------+
    | Alice name: "Alice\0"    |
    | STILL ALLOCATED          |
    | NO ACCESSIBLE OWNER      |
    +--------------------------+

This is a memory leak.

### 4.6 Observed Valgrind results

    in use at exit: 6 bytes in 1 blocks

    6 bytes in 1 blocks are definitely lost

    LEAK SUMMARY:
        definitely lost: 6 bytes in 1 blocks
        indirectly lost: 0 bytes in 0 blocks
        possibly lost: 0 bytes in 0 blocks
        still reachable: 0 bytes in 0 blocks

The allocation trace identified:

    person_new (heap_example.c:21)
    main (heap_example.c:51)

The leaked allocation is Alice's name buffer.

### 4.7 Correct cleanup logic

A correct cleanup function would release the name before releasing the structure:

    static void person_free_partial(Person *p)
    {
        if (!p)
            return;

        free(p->name);
        free(p);
    }

The order matters because p->name must be accessed while the Person structure is still alive.

Conclusion:

The program demonstrates that freeing a structure does not automatically free other heap allocations referenced by its pointer fields.

---

## 5. Program 3: aliasing_example.c

### 5.1 Heap allocation

The function make_numbers(5) allocates:

    arr = malloc(5 * sizeof(int));

The array contains five integers:

    Index:   0   1   2   3   4
    Value:   0  11  22  33  44

The array occupies 20 bytes on the observed platform.

The function returns the address of the allocated array.

### 5.2 Pointer assignment and aliasing

In main():

    a = make_numbers(n);
    b = a;

The assignment:

    b = a;

copies the pointer value, not the array itself.

Memory map:

    STACK                         HEAP

    +-------------------+         +----------------------+
    | a = 0xADDRESS     | ------> | arr[0] = 0            |
    +-------------------+    +--> | arr[1] = 11           |
    | b = 0xADDRESS     | ---+     | arr[2] = 22           |
    +-------------------+         | arr[3] = 33           |
                                  | arr[4] = 44           |
                                  +----------------------+

Both pointers contain the same address.

This relationship is called pointer aliasing.

Changing an array element through either pointer changes the same allocation.

### 5.3 Before free(a)

The program reads:

    a[2]
    b[2]

Both expressions access the same third array element and return 22.

### 5.4 After free(a)

The program executes:

    free(a);

The 20-byte allocation is released.

Important distinction:

- The heap allocation no longer has a valid lifetime.
- The local pointer variable a still exists.
- The local pointer variable b still exists.
- The stored numeric address in b is not automatically changed.
- Both pointer values are now dangling.

Memory map:

    STACK                         HEAP

    +-------------------+         +----------------------+
    | a = old address   | ------> | Allocation released  |
    +-------------------+         | 20-byte block        |
    | b = old address   | ------> | NO LONGER VALID      |
    +-------------------+         +----------------------+

The arrows represent the stored address values only. They do not indicate valid access to allocated memory.

### 5.5 Invalid read

The program executes:

    printf("  reading b[2]=%d\n", b[2]);

This attempts to read an integer from an allocation that has already been freed.

Valgrind reported:

    Invalid read of size 4
    main (aliasing_example.c:42)

The address was 8 bytes inside the previously freed 20-byte allocation.

The offset is:

    index 2 * sizeof(int) = 2 * 4 = 8 bytes

### 5.6 Invalid write

The program executes:

    b[3] = 1234;

This attempts to modify the fourth element of the freed allocation.

Valgrind reported:

    Invalid write of size 4
    main (aliasing_example.c:44)

The address was 12 bytes inside the freed allocation.

The offset is:

    index 3 * sizeof(int) = 3 * 4 = 12 bytes

The following statement:

    printf("  wrote b[3]=%d\n", b[3]);

also reads the freed memory.

Valgrind reported a second invalid read at line 45.

### 5.7 Observed results

    ERROR SUMMARY: 3 errors from 3 contexts

    in use at exit: 0 bytes in 0 blocks
    All heap blocks were freed -- no leaks are possible

The absence of memory leaks does not mean the program is safe.

The allocation was released, but the program continued to access it through a dangling pointer.

Conclusion:

Pointer aliasing means multiple pointer variables can refer to the same object. Releasing the object through one pointer makes access through every alias invalid.

---

## 6. Program 4: crash_example.c

### 6.1 Initial state

In main():

    int *nums = NULL;
    int n = 0;

Stack map:

    +--------------------------+
    | nums = NULL              |
    | n = 0                    |
    +--------------------------+

No integer array has been allocated.

### 6.2 Calling allocate_numbers(0)

The program executes:

    nums = allocate_numbers(n);

Inside the function:

    if (n <= 0)
        return NULL;

Since n equals zero, the function returns immediately.

The malloc() statement is never reached.

After the function returns:

    nums = NULL;

The local variables inside allocate_numbers() cease to exist when that function returns.

### 6.3 Invalid write

The next statement in main() is:

    nums[0] = 42;

This attempts to write an integer through a NULL pointer.

The effective address is:

    NULL + 0 * sizeof(int) = address 0x0

Memory map:

    STACK                         HEAP

    +-------------------+         +----------------------+
    | nums = NULL       |         | No integer array     |
    +-------------------+         | was allocated        |
    | n = 0             |         +----------------------+
    +-------------------+

The attempted write does not refer to a valid allocated object.

### 6.4 Observed Valgrind results

    Invalid write of size 4
    main (crash_example.c:32)

    Address 0x0 is not stack'd, malloc'd or (recently) free'd

The process then terminated with:

    SIGSEGV (signal 11)

    Access not within mapped region at address 0x0

This confirms a NULL pointer dereference.

### 6.5 Still reachable memory

Valgrind also reported:

    in use at exit: 1,024 bytes in 1 blocks

    still reachable: 1,024 bytes in 1 blocks

The allocation trace included:

    _IO_file_doallocate
    _IO_doallocbuf
    puts
    main (crash_example.c:27)

This allocation is associated with the C library's output buffering, not the integer array requested by allocate_numbers().

It is classified as still reachable, not definitely lost.

Conclusion:

The crash is caused by dereferencing NULL. The 1,024-byte still-reachable allocation is separate from the invalid write.

---

## 7. Explicit Object Lifetimes

| Object | Storage | Lifetime |
|---|---|---|
| walk_stack local marker | Stack | Until its invocation returns |
| dump_frame local_int | Stack | Until dump_frame returns |
| dump_frame local_buf | Stack | Until dump_frame returns |
| dump_frame p_local | Stack | Until dump_frame returns |
| alice pointer variable | Stack | Until main returns |
| Alice Person structure | Heap | From malloc until free |
| Alice name buffer | Heap | From malloc until program termination in this example |
| Bob Person structure | Heap | From malloc until free |
| Bob name buffer | Heap | From malloc until free |
| Array returned by make_numbers | Heap | From malloc until free(a) |
| a and b pointer variables | Stack | Until main returns |
| nums pointer variable | Stack | Until main returns |

A pointer's lifetime and the lifetime of the object it points to are separate concepts.

A pointer variable can remain alive after its target object has been released.

---

## 8. Critical Review of AI-Generated Explanations

AI was used to help create memory explanations and conceptual memory maps. The explanations were reviewed against the source code and actual terminal results.

### Example: Incomplete explanation of pointer aliasing

An initial AI explanation described b as a dangling pointer after free(a), but did not fully explain the exact state of both pointer variables or the memory offsets involved.

Why this was incomplete:

It did not explicitly show that:

- a and b contain the same original address.
- free(a) releases the shared 20-byte allocation.
- free(a) does not automatically assign NULL to b.
- b still contains the old address but cannot safely access the released allocation.
- b[2] accesses offset 8.
- b[3] accesses offset 12.

Correction:

The source code and Valgrind output were examined together.

Valgrind confirmed an invalid read at line 42, an invalid write at line 44, and another invalid read at line 45.

The corrected memory map therefore represents both a and b as dangling pointers after the shared allocation is freed.

### Example: Interpreting the crash_example heap summary

A heap summary showing 1,024 bytes still reachable could be misleading if interpreted as an allocation made by the program's integer-array logic.

The allocation trace showed calls through puts() and the C library's output-buffer functions.

Correction:

The 1,024-byte block was classified as still reachable and associated with library output buffering. It was not identified as the missing integer array.

These examples demonstrate why AI explanations must be checked against actual source code and runtime evidence.

---

## 9. Final Comparison

| Program | Main concept | Actual observed result |
|---|---|---|
| stack_example.c | Stack frames and recursion | 0 Valgrind errors |
| heap_example.c | Heap ownership and memory leak | 6 bytes definitely lost |
| aliasing_example.c | Aliasing and use after free | 3 memory errors |
| crash_example.c | NULL pointer dereference | 1 invalid write and SIGSEGV |

## 10. Conclusion

The experiments demonstrate that memory reasoning in C requires tracking both pointer variables and the objects they reference.

Stack variables have automatic lifetimes tied to function invocations. Heap allocations have explicit lifetimes controlled by allocation and deallocation operations.

Pointer assignment does not copy the pointed-to object. It copies the address, which can create aliases.

Freeing an allocation does not automatically update other pointers that contain its address. Those pointers must no longer be used to access the released object.

Valgrind provided evidence for the memory leaks, invalid reads, invalid writes, and invalid address access observed in the four programs.

The final memory maps were reviewed and corrected using the actual source code and runtime output rather than relying on AI-generated explanations alone.

---

## 11. AI Assistance Disclosure

AI assistance was used to:

- Generate initial conceptual memory maps.
- Explain stack frames, heap allocations, and pointer aliasing.
- Interpret Valgrind diagnostics.
- Help organize the analysis.

The generated explanations were critically reviewed against the C source code, normal program output, and actual Valgrind reports.

Incomplete explanations were corrected, including the exact state of aliased pointers after free() and the origin of the still-reachable output-buffer allocation.

The student reviewed the corrections and is responsible for understanding the final analysis.
