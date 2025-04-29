#include <pivot_swapper.h>

void pivot_swapper_init(pivot_swapper_t *st, int k, int n, int pivot)
{
    st->k = k;
    st->n = n;
    st->pivot = pivot;
    st->pivot_swap_done = 0;
    st->j = k;
}
void pivot_swapper_tick(pivot_swapper_t *st) {
    if(!st->pivot_swap_done) {

        if (st->pivot == st->k) {
            st->pivot_swap_done = 1;
            return;

        }
        if (st->j <= st->n) {
            float a_kj  = read_float(get_G(st->k, st->j));
            float a_pivj = read_float(get_G(st->pivot, st->j));
            
            // perform the swap
            write_float(get_G(st->k, st->j), a_pivj);
            write_float(get_G(st->pivot, st->j), a_kj);

            st->j++;
        }
        else  {
            st->pivot_swap_done = 1;
        }
    }
}

