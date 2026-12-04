# Valgrind and AI Memory Tracer

## 1. Method

Both programs were compiled using the provided Makefile
and analyzed using Valgrind 3.18.1.

Command:

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./program

## 2. Heap Example

### Observed Results

- Total allocations: 5
- Total frees: 4
- Total allocated memory: 1066 bytes
- Definitely lost: 6 bytes in 1 block
- Error summary: 1 error from 1 context
- No invalid reads or writes reported.
- No uninitialized memory errors reported.

### Memory Ownership

person_new() creates two separate heap allocations:

1. A Person structure at line 14.
2. A character array for the name at line 21.

The caller becomes responsible for releasing both.

Observed memory relationships:

    alice -> Person -> "Alice\0"
    bob   -> Person -> "Bob\0"

The local pointer variables in main have automatic
storage duration. The allocated objects exist on
the heap independently of those pointer variables.

### Root Cause of the Leak

Valgrind reports:

    6 bytes in 1 blocks are definitely lost

The allocation originated at person_new(), line 21,
called by main() at line 51.

Bob's name and structure are correctly released
at lines 66 and 67.

However, line 69 calls person_free_partial(alice).

This function releases only the Person structure
at line 41. It does not release p->name.

After the structure is freed, the program loses
its only usable reference to Alice's name.

The name allocation remains allocated but unreachable.

Alice contains five characters plus the terminating
null character, explaining the six leaked bytes.

Classification: definite memory leak due to lost
ownership of a nested heap allocation.

### Memory State After Cleanup

    Bob's name: freed
    Bob's structure: freed
    Alice's structure: freed
    Alice's name: allocated but unreachable

Freeing a structure does not automatically free
separate allocations referenced by its members.

## 3. Aliasing Example

### Observed Results

- Total allocations: 2
- Total frees: 2
- Total allocated memory: 1044 bytes
- Memory remaining at exit: 0 bytes
- Error summary: 3 errors from 3 contexts
- No memory leaks reported.
- No uninitialized memory errors reported.

### Memory State

Line 12 allocates memory for five integers.
In this execution, each integer occupies four bytes.

The allocation therefore occupies 20 bytes.

Line 34 assigns b = a, creating two pointers to
the same heap allocation.

Before free(a):

    a ----+
          +----> [0, 11, 22, 33, 44]
    b ----+

After free(a) at line 38:

    a = dangling pointer
    b = dangling pointer
    Heap allocation = released

Both pointer variables remain alive, but the
allocated array's lifetime has ended.

### Error 1: Invalid Read

Location: aliasing_example.c, line 42.

    printf("  reading b[2]=%d\n", b[2]);

Valgrind reports an invalid read of size 4,
eight bytes inside a freed block of size 20.

The offset is 2 * 4 = 8 bytes.

The index was within the original array bounds,
but the array had already been freed.

Classification: heap use-after-free (read).

### Error 2: Invalid Write

Location: aliasing_example.c, line 44.

    b[3] = 1234;

Valgrind reports an invalid write of size 4,
12 bytes inside the same freed block.

The offset is 3 * 4 = 12 bytes.

The program attempts to modify an object whose
lifetime has already ended.

Classification: heap use-after-free (write).

### Error 3: Invalid Read

Location: aliasing_example.c, line 45.

    printf("  wrote b[3]=%d\n", b[3]);

Valgrind reports another invalid read of size 4,
12 bytes inside the freed block.

The previous invalid write does not restore the
allocation or make subsequent reads valid.

Classification: heap use-after-free (read).

### Additional Source-Level Issue

Line 40 evaluates the dangling pointer b after free(a).

Valgrind did not report a separate error for this
operation in the observed execution. However,
evaluating an indeterminate pointer value is not
guaranteed to be valid in portable C.

## 4. Critical Review of AI Explanations

### AI Limitation: Memory Leak Definition

The initial AI explanation described a memory leak
simply as allocated memory that was not released.

This is incomplete when interpreting Valgrind's
specific leak classifications.

Memory that remains allocated may still be reachable.
A definitely lost allocation has no discoverable
pointer through which it can be recovered.

In heap_example.c, freeing Alice's structure removes
the only usable reference to her name allocation.

This explains why Valgrind reports definitely lost,
rather than merely still reachable.

### AI Limitation: Reading Freed Memory

The earlier AI explanation focused on the unexpected
negative value returned by b[2] during normal execution.

That value alone is not reliable evidence of the
specific memory error.

Under Valgrind, b[2] returned its original value, 22.

Both executions contain the same lifetime violation.

The correct evidence is the free at line 38 followed
by the invalid access at line 42, regardless of the
value returned.

Valgrind confirms this by identifying the original
allocation, deallocation and subsequent access.

## 5. Conclusion

A program can have no memory leaks and still contain
serious memory access errors.

Memory safety requires both correct ownership and
access only during an object's valid lifetime.

## 6. AI Usage and References

ChatGPT assisted with interpreting diagnostic output
and constructing memory explanations.

The explanations were compared with the source code,
observed Valgrind output and Task 0 memory maps.

References:

- https://valgrind.org/docs/manual/manual.html
- CERT C Coding Standard, MEM30-C
- heap_example.c
- aliasing_example.c
