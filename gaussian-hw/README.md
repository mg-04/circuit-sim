# File List
- `main.c`: test program for each block
    - `gaussian.h`: define a few constants (mat size) and address decoder
- Blocks: `pivot.c`, `pivot_swapper.c`, `backsub.c`
- FP unit: `fp.c`, a dummy Altera FP emulator that returns the results after a predefined number of cycles

# Test: `main.c`
Simulates hardware blocks cycle-by-cycle, until it's `done`. Check the results
## compilation
Just run `make` and `./main` will go through all current test cases
## Test workflow
1. Prepare the data structures:
    - `char *memory` is allocated by `malloc()`, with the same data structure on the FPGA. They will store the results from/to the hardware
        - first 128*128*4 bytes: $G$ (input)
        - Next 128*4 bytes: $I$ (input)
        - Next 128*4 byres: $v$ (output)
    - `memory` is filled by randomly generated floats
    - `float G[][]`, `float I[]`, `float v[]` are declared on the stack. They will store the reference software program's results. Initially, `G` and `I` are `memcpy()`ed from `memory`'
2. For each `k` (row), check pivot finder and swapper
    - This will be combined with the inner loop into a huge (or multi-level) state machine that controls `k`
    - The software results are computed from `ref_pivot()` and `ref_swap()`
3. For each `k`, run the inner loop
    - TODO
4. Do back substitution
    - For now, the memories are reset. The program generates an upper-triangular matrix

# 1. Pivot finder `pivot.c`
Currently no state machine. Each cycle examines a matrix entry
- Currently memory R/W to register are instant; TODO: fix that

# 2. Pivot swapper `pivot_swapper.c`
State machine controls memory read write
- Each R/W takes a cycle
- RHS Ivec also swapped

# 3. Inner loop
TODO
- Probably need FP units from block 4

# 4. Back substitution `backsub.c`
State machine to control nested loops and FP units
- Dummy FP units declared in `fp.c`. Spits out the result after a predefined cycles
- Memory R/W assumed to be instant. TODO: fix it
- Floating point exceptions not perfectly handled. TODO: fix it