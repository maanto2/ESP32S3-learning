# Allocation cost

Logs free heap before and after creating a task and while it allocates memory.

Source: [07_Measure_alloc_cost.c](main/07_Measure_alloc_cost.c). The task does not free its repeated allocations, so free memory can eventually run out.
