
# AI Memory Visualizer

## 1. Stack Example

### Purpose

This program demonstrates recursion, stack frames, local
variables, pointer addresses, and object lifetimes.

### Execution

The program was compiled using the provided Makefile
and executed normally without Valgrind.

main() calls walk_stack(0, 3). The function recursively
calls itself until depth reaches 3.

### Memory Map

At maximum recursion depth, between dump_frame calls:

STACK
+---------------------------+
| walk_stack: depth = 3     |
| marker = 30               |
+---------------------------+
| walk_stack: depth = 2     |
| marker = 20               |
+---------------------------+
| walk_stack: depth = 1     |
| marker = 10               |
+---------------------------+
| walk_stack: depth = 0     |
| marker = 0                |
+---------------------------+
| main()                    |
+---------------------------+

HEAP
No explicit dynamic allocation.

Each walk_stack call temporarily calls dump_frame(),
which creates its own local variables.

Example at depth 0:

dump_frame:
    local_int = 100
    local_buf[0] = 'A'
    local_buf[1] = '\0'
    p_local ----> local_int

The remaining buffer elements are uninitialized.

### Observed Results

| Depth | local_int | local_buf[0] | marker |
|-------|-----------|--------------|--------|
| 0     | 100       | A            | 0      |
| 1     | 101       | B            | 10     |
| 2     | 102       | C            | 20     |
| 3     | 103       | D            | 30     |

At depth 0, the observed addresses were:

- &local_int: 0x7ffd8ab701e4
- p_local: 0x7ffd8ab701e4
- &marker: 0x7ffd8ab70234

The pointer p_local stores the address of local_int.
It does not contain a separate copy of the integer.

### Object Lifetimes

- marker remains alive until its walk_stack call returns.
- local_int, local_buf and p_local exist only during
  their respective dump_frame call.
- Each recursive call has its own marker and parameters.
- Stack frames are released in reverse call order.
- Reusing an address does not extend an object's lifetime.

## 2. Aliasing Example

### Purpose

This program demonstrates heap allocation, pointer
aliasing, memory ownership and use-after-free.

### Stage 1: Initialization (lines 24-26)

STACK
    a = NULL
    b = NULL
    n = 5

HEAP
    No array allocated.

### Stage 2: Allocation (lines 12-30)

make_numbers() allocates memory for five integers.

During make_numbers():

STACK
    arr ----+
    i       |
    n = 5   |
            v
HEAP H: [0, 11, 22, 33, 44]

When make_numbers() returns, arr and i expire.
The allocated array remains alive.

main():
    a ----> H
    b = NULL
    n = 5

### Stage 3: Aliasing (line 34)

STACK
    a ----+
          |
    b ----+----> HEAP H: [0, 11, 22, 33, 44]

Both pointers refer to the same allocation.
No second array is created.

Observed output:

    a = 0x55ed8184b6b0
    b = 0x55ed8184b6b0
    a[2] = 22
    b[2] = 22

### Stage 4: Deallocation (line 38)

free(a) ends the lifetime of the heap allocation.

STACK
    a = dangling pointer
    b = dangling pointer
    n = 5

HEAP
    H: allocation released

The pointer variables still exist, but neither can
safely access the former array.

### Stage 5: Invalid Access (lines 40-45)

- Line 40: evaluates a dangling pointer value.
- Line 42: reads released memory through b[2].
- Line 44: writes to released memory through b[3].
- Line 45: reads released memory through b[3].

Observed output:

    reading b[2]=-1095941231
    wrote b[3]=1234

These results are not guaranteed. Accessing released
memory causes undefined behavior.

The absence of a segmentation fault does not mean
that the memory accesses were valid.

### Memory Ownership

make_numbers() creates the heap allocation and returns
its address to main().

main() becomes responsible for releasing the allocation.
The pointer b is an alias, not a separate allocation.

Calling free(a) releases the shared allocation once.
Calling free(b) afterward would be a double free.

## 3. Critical Review of AI Explanations

### Correction 1: Stack Variable Lifetime

Initial AI explanation:
Stack memory was described simply as temporary local
memory without distinguishing individual function calls.

Problem:
This explanation does not distinguish the lifetime of
marker from the lifetime of variables in dump_frame().

Correction:
Lines 22 and 28 invoke dump_frame() separately.
The local variables from the first call expire when
that call returns. The second call creates new objects,
even when the same addresses are reused.

The marker variable remains alive throughout its
corresponding walk_stack call.

Evidence:
Source code lines 3-17 and 19-30, together with the
observed entry and exit addresses.

### Correction 2: Dangling Pointer Visualization

Initial AI visualization:
Pointers were shown pointing toward a released heap
block after free().

Problem:
This representation could incorrectly suggest that
the pointers still provide valid access to the array.

Correction:
The allocation's lifetime ends at free(a).
Both a and b become dangling pointers. Their values
must not be used to access the released object.

Even evaluating a dangling pointer value is not
guaranteed to be safe in portable C.

Evidence:
Source code lines 34-45 and the unexpected value
observed when reading b[2] after free(a).

## 4. AI Usage

Tool: ChatGPT

AI was used to assist with:

- Generating conceptual memory maps.
- Explaining stack frames and recursion.
- Tracking pointer aliases and object lifetimes.
- Identifying misleading memory representations.

The explanations were compared with the supplied
source code and actual program output.

The diagrams represent conceptual memory states,
not guaranteed physical memory layouts.

## 5. References

- https://valgrind.org/docs/manual/manual.html
- CERT C Coding Standard: MEM30-C
- Provided C source files and observed execution output.

