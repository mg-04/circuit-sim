typedef struct {
    // inputs
    int   k;          // pivot column
    int   n;          // number of rows

    // outputs / state regs
    int   pivot;      
    int  pivot_done; 
    int  pivot_error;

    // internal regs
    int   i;          
    float max_val;    
} pivot_finder_t;

void pivot_finder_init(pivot_finder_t *st, int k);
void pivot_finder_tick(pivot_finder_t *st);