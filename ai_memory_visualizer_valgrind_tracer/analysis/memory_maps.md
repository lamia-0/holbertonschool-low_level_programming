Memory Analysis
1. Stack Memory vs. Heap Memory
Stack memory holds automatic local variables and function-call state. Each recursive call in stack_example.c has its own walk_stack() frame and marker. The helper dump_frame() creates separate local variables (local_int, local_buf, and p_local) during each invocation. No heap memory is allocated in this program.

Heap memory is dynamically allocated using malloc() and remains allocated until released using free(), even after the allocating function returns. In heap_example.c, person_new() makes two separate heap allocations per person: one for the Person structure and another for the name string. Thus, Alice and Bob together require four heap allocations. The local variables alice and bob in main() are stack-based pointers to those heap objects.

In aliasing_example.c, make_numbers(5) allocates one heap array containing 0, 11, 22, 33, 44; the local pointers a and b refer to that single allocation. In the observed run of crash_example.c, allocate_numbers(0) returns NULL before calling malloc(), so no heap block is allocated.
2. Variable Lifetimes
- stack_example.c: Each walk_stack() invocation remains active until its recursive call and its own exit operations finish. Its marker exists throughout that invocation. By contrast, each dump_frame() call has a shorter lifetime: local_int, local_buf, and p_local cease to exist when that particular call returns. The recursion unwinds from depth 3 to depth 0. The output shows decreasing stack addresses for deeper calls in this run, but this layout is not guaranteed by the C language.
- heap_example.c: The local pointers alice and bob exist until main() returns. Each allocated Person structure and name string remains alive until individually freed. free(bob->name) and free(bob) end both Bob allocations. person_free_partial(alice) frees only Alice's structure; Alice's separately allocated name remains allocated but becomes unreachable, creating a memory leak.
- aliasing_example.c: The local variables a, b, and n exist within main(). The array returned by make_numbers(5) remains alive until free(a). After that call, neither a nor b can validly access the released array. Reading b[2] and writing b[3] are use-after-free, even if the program appears to continue running.
- crash_example.c: The local variables n and nums exist within main(), with n = 0. The call allocate_numbers(0) returns NULL, and its own local variables cease to exist upon return. nums remains null. Executing nums[0] = 42 dereferences that null pointer, causing undefined behavior; in the observed execution, it caused a segmentation fault.
3. Pointer Aliasing
Stack example: p_local = &local_int, so p_local points to the local_int of the current dump_frame() call. The matching address values printed for p_local and &local_int confirm that relationship. This is valid while the corresponding call is active; the pointer does not escape the function.

Heap example: alice and bob refer to different Person allocations. Each person's name field points to a separate character allocation. For example, the observed run printed:
alice = 0x55f49fbfe6b0  alice->name = 0x55f49fbfe6d0
bob   = 0x55f49fbfe6f0  bob->name   = 0x55f49fbfe710
These addresses show relationships between pointers and allocations, not interchangeable objects. Freeing a Person does not automatically free the allocation referenced by its name field.

Aliasing example: The assignment b = a copies an address; it does not allocate or copy an array.
Before free(a):

a -----+
       +----> heap array [0, 11, 22, 33, 44]
b -----+       address observed: 0x562b1e3586b0

After free(a):

a -----+
       +----> released allocation (NOT valid to access)
b -----+
The observed output showed identical pointer values for a and b, then an unexpected value when reading b[2] after free(a). That value is not predictable: use-after-free has undefined behavior. b[3] = 1234 is also an invalid write.

Crash example: nums is a null pointer, not an alias to an allocated array. nums[0] attempts to access memory through NULL.
4. Documented AI Explanation Error and Correction
Misleading AI explanation: “In stack_example.c, the same local_int address appears at [enter] and [exit] for each depth, so the local variable stayed alive throughout the recursive call.”

Why it is wrong: local_int belongs to dump_frame(), not walk_stack(). The program calls dump_frame("enter", depth), which returns before the deeper recursion begins. After that recursion finishes, it calls dump_frame("exit", depth) again. These are two different invocations, with different automatic local-variable lifetimes. The implementation reused the same stack addresses, which made the output look as though the variables persisted.

Corrected explanation: Only the relevant walk_stack() frame—including its marker—remains active across deeper recursive calls. Each dump_frame() call creates new local variables that cease to exist when it returns. Identical addresses in two printed snapshots do not prove continuous object lifetime.

Additional aliasing clarification: Another misleading claim would be that free(a) automatically sets b to NULL. It does not. a and b were aliases of one allocation; free(a) ends the allocation's lifetime, leaving b dangling. Neither b[2] nor b[3] can safely be accessed afterward.
