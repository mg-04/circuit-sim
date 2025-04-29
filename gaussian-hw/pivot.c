#include "pivot.h"
#include "gaussian.h"

// call once per “clock cycle”
void pivot_finder_init(pivot_finder_t *st, int n_rows, int k_col) {
    st->n           = n_rows;
    st->k           = k_col;
    st->pivot       = k_col;
    st->pivot_done  = 0;
    st->pivot_error = 0;
    st->state       = PF_INIT;
    st->row         = k_col;   // we'll ++ before first scan
}

void pivot_finder_tick(pivot_finder_t *st) {
    if (st->state == PF_DONE) return;

    switch (st->state) {
      case PF_INIT:
        // kick off the first read of A[k][k]
        st->state = PF_READ_DIAG;
        break;

      case PF_READ_DIAG:
        // one‐cycle‐latency read of diagonal
        st->max_val = fabsf(read_float(get_G(st->k, st->k)));
        // fabsf implemented by bit mask
        st->state   = PF_SCAN_CHECK;
        break;

      case PF_SCAN_CHECK:
        // advance to next row
        st->row++;
        if (st->row < st->n) {
          // start reading A[row][k]
          st->state = PF_READ_VAL;
        } else {
          // done scanning all rows
          st->pivot_done  = 1;
          st->pivot_error = (st->max_val < EPSILON);
          st->state       = PF_DONE;
        }
        break;

      case PF_READ_VAL:
        // one‐cycle‐latency read of candidate value
        st->val_buf = fabsf(read_float(get_G(st->row, st->k)));
        st->state   = PF_EVALUATE;
        break;

      case PF_EVALUATE:
        // compare & possibly update pivot
        if (st->val_buf > st->max_val) {
          st->max_val = st->val_buf;
          st->pivot   = st->row;
        }
        // loop back to check for more rows
        st->state = PF_SCAN_CHECK;
        break;

      default:
        // PF_DONE or illegal: do nothing
        break;
    }
}
