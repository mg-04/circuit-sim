#include "pivot.h"

// call once at reset
void pivot_finder_init(pivot_finder_t *st, int k) {
    st->k          = k;
    st->pivot_done   = 0;
    st->pivot_error  = 0;
    st->i            = 0;
    st->max_val      = 0.0f;
}

// call once per “clock cycle”
void pivot_finder_tick(pivot_finder_t *st) {
    if (!st->pivot_done) {
        if (st->i == 0) {
            // at start of a new pivot search:
            //st->k        = k_col;
            st->max_val  = fabsf(read_float(get_G(st->k, st->k)));
            st->pivot    = st->k;   // piv = k
            st->i = st->k + 1; // start scanning from row k+1
        }

        // examine row = k + i
        if (st->i < 128) {
            float v = fabsf(read_float(get_G(st->i, st->k)));
            if (v > st->max_val) {
                st->max_val = v;
                st->pivot   = st->i;
            }
            st->i++;
        }
        else{
             // finished scanning all rows
             st->pivot_done  = 1;
             st->pivot_error = (st->max_val < 1e-12f); 
             // you can tune ε to your numerical needs
        }

    }
}