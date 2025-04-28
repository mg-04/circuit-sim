typedef struct {
    // inputs
    int start; // number of rows

    // outputs / state regs
    int backsub;
    int backsub_done;
    int backsub_error;

    //internal regs
    int i;
    int j;
    int k;
    float sum;
} backsub_t;

void backsub_init(backsub_t *st, int start);
void backsub_tick(backsub_t *st);