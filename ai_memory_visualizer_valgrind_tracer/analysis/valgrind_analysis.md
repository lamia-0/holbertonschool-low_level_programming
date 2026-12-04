Valgrind Analysis
1. Execution
Run each program from programs/ with valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./PROGRAM (replace PROGRAM with stack_example, heap_example, aliasing_example, or crash_example). Compare warnings with the C source and analysis/memory_maps.md.

Evidence: The heap_example results below come from an actual Valgrind 3.18.1 run. Other findings are based on the code and normal execution and still require Valgrind confirmation.
2. Findings by program
stack_example.c — Stack lifetimes
Expected: No memory errors or leaks; Valgrind result not yet provided. Each recursive walk_stack() call owns its own marker. Each dump_frame() invocation has shorter-lived local variables (local_int, local_buf, p_local). Repeated addresses on entry and exit reflect reuse of stack space, not a persistent local variable.
heap_example.c — Confirmed memory leak
Valgrind: 6 bytes in 1 blocks are definitely lost; 5 allocs, 4 frees; ERROR SUMMARY: 1 errors from 1 contexts. Allocation trace: person_new() at heap_example.c:21, called by main() at line 51.

Object and cause: Alice's six-byte name string ("Alice\0") was allocated separately from her Person structure. person_free_partial(alice) frees the structure but not the name, losing the last reference to that live heap allocation. This is a definitely lost leak due to lost ownership, not use-after-free. No other leak categories were reported. The five total allocations also include library activity, not five Person objects.
aliasing_example.c — Use-after-free
Expected; not yet Valgrind-verified: An invalid read at b[2] and an invalid write at b[3] = 1234. a and b point to the same heap array. After free(a), the array's lifetime has ended and b is dangling. The program printing a value afterward does not make the access valid.
crash_example.c — NULL-pointer write
Expected; not yet Valgrind-verified: An invalid write at nums[0] = 42. allocate_numbers(0) returns NULL without allocating an array. Writing through nums therefore accesses no live memory object; normal execution produced a segmentation fault. This is not a memory leak.

Uninitialized memory: No such warning appears in the supplied heap_example report. Check the remaining Valgrind logs before concluding that none occurs elsewhere.
3. Incorrect AI explanation and correction
Incorrect explanation: “Five allocations and four frees means one entire Person object was leaked.”

Why incorrect: The source allocates two structures and two name strings. Valgrind traces the six-byte lost block to the name allocation in person_new(); its total allocation count also includes library-managed memory.

Correction: Both structures and Bob's string are freed, but Alice's separately allocated name is not. Freeing Alice's structure loses access to her name allocation, so Valgrind correctly reports 6 bytes definitely lost. This matches the ownership relationships in Task 1.
