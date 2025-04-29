// backsub.c
#include "backsub.h"
#include "gaussian.h"   // for get_G(), get_I(), get_v(), read_float(), write_float()
#include <math.h>

void backsub_init(backsub_t *st, int n_rows,
                  fp_unit_t *sub_u, fp_unit_t *mul_u, fp_unit_t *div_u)
{
    st->n              = n_rows;
    st->i              = n_rows - 1;
    st->backsub_done   = 0;
    st->backsub_error  = 0;
    st->state          = SBS_INIT_READ_I;

    st->mul_u = mul_u;
    st->sub_u = sub_u;
    st->div_u = div_u;

    // clear FP unit flags if needed
}

void backsub_tick(backsub_t *st) {
    if (st->backsub_done) return;

    // always tick the FP pipes
    altera_fp_tick(st->mul_u);
    altera_fp_tick(st->sub_u);
    altera_fp_tick(st->div_u);

    switch (st->state) {
      // —— Stage 1: read RHS I[i] ——
      case SBS_INIT_READ_I:
        printf("init\n");
        st->mem_I = read_float(get_I(st->i));
        printf("backsub: read I[%d] = %f\n", st->i, st->mem_I);
        st->state = SBS_INIT_SETUP;
        break;

      // —— Stage 2: setup sum and j —— 
      case SBS_INIT_SETUP:
        st->sum = st->mem_I;
        st->j   = st->i + 1;
        st->state = (st->j < st->n ? SBS_READ_A : SBS_READ_DIAG);
        break;

      // —— Stage 3: Read A[i][j] ——
      case SBS_READ_A:
        st->mem_A = read_float(get_G(st->i, st->j));
        st->state = SBS_READ_V;
        break;

      // —— Stage 4: Read v[j] —— 
      case SBS_READ_V:
        st->mem_v = read_float(get_v(st->j));
        st->state = SBS_MUL_START;
        break;

      // —— Stage 5/6: Multiply —— 
      case SBS_MUL_START:
        st->mul_u->a     = st->mem_A;
        st->mul_u->b     = st->mem_v;
        st->mul_u->start = 1;
        st->state        = SBS_MUL_WAIT;
        break;

      case SBS_MUL_WAIT:
        if (!st->mul_u->result_valid) break;
        st->mul_u->start = 0;
        st->state        = SBS_SUB_START;
        break;

      // —— Stage 7/8: Subtract —— 
      case SBS_SUB_START:
        st->sub_u->a     = st->sum;
        st->sub_u->b     = st->mul_u->result;
        st->sub_u->start = 1;
        st->state        = SBS_SUB_WAIT;
        break;

      case SBS_SUB_WAIT:
        if (!st->sub_u->result_valid) break;
        st->sub_u->start = 0;
        st->sum          = st->sub_u->result;
        st->state        = SBS_NEXT_CHECK;
        break;

      // —— Stage 9: loop or proceed to divide —— 
      case SBS_NEXT_CHECK:
        st->j++;
        st->state = (st->j < st->n ? SBS_READ_A : SBS_READ_DIAG);
        break;

      // —— Stage 10: read diagonal ——
      case SBS_READ_DIAG:
        st->mem_diag = read_float(get_G(st->i, st->i));
        st->state    = SBS_DIV_START;
        break;

      // —— Stage 11/12: Divide —— 
      case SBS_DIV_START:
        if (fabsf(st->mem_diag) < EPSILON) {
          st->backsub_error = 1;
          st->state         = SBS_DONE;
        } else {
          st->div_u->a     = st->sum;
          st->div_u->b     = st->mem_diag;
          st->div_u->start = 1;
          st->state        = SBS_DIV_WAIT;
        }
        break;

      case SBS_DIV_WAIT:
        if (!st->div_u->result_valid) break;
        st->div_u->start = 0;
        st->state        = SBS_WRITE_V;
        break;

      // —— Stage 13: write v[i] ——
      case SBS_WRITE_V:
        write_float(get_v(st->i), st->div_u->result);
        st->state = SBS_ROW_DEC;
        break;

      // —— Stage 14: decrement i or finish ——
      case SBS_ROW_DEC:
        if (st->i == 0) {
          st->state = SBS_DONE;
        } else {
          st->i     -= 1;
          st->state  = SBS_INIT_READ_I;
        }
        break;

      case SBS_DONE:
        st->backsub_done = 1;
        break;
    }
}
