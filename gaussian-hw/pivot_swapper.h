typedef struct {
    // inputs
    int k;          // pivot column
    int n;          // number of rows

    // outputs / state regs
    int  pivot;      
    int  pivot_swap_done; 

    // internal regs
    int  j;
} pivot_swapper_t;

void pivot_swapper_init(pivot_swapper_t *st, int k, int n, int pivot);
void pivot_swapper_tick(pivot_swapper_t *st);