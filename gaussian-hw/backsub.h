//backsub.h
#pragma once
#include "fp.h"
#include "gaussian.h"



typedef enum {
    SBS_INIT_READ_I,    // 1) read I[i]
    SBS_INIT_SETUP,     // 2) load sum, j ← i+1
    SBS_READ_A,         // 3) read G[i][j]
    SBS_READ_V,         // 4) read v[j]
    SBS_MUL_START,      // 5) start mul(sum, v)
    SBS_MUL_WAIT,       // 6) wait mul_done
    SBS_SUB_START,      // 7) start sub(sum, prod)
    SBS_SUB_WAIT,       // 8) wait sub_done
    SBS_NEXT_CHECK,     // 9) bump j or go to DIV
    SBS_READ_DIAG,      // 10) read G[i][i]
    SBS_DIV_START,      // 11) start div(sum, diag)
    SBS_DIV_WAIT,       // 12) wait div_done
    SBS_WRITE_V,        // 13) write v[i]
    SBS_ROW_DEC,        // 14) i--, loop or DONE
    SBS_DONE
} backsub_state_t;

typedef struct {
    int               n;              // number of rows
    int               i, j;           // row & col indices
    float             sum;            // accumulator
    int               backsub_done;
    int               backsub_error;
    backsub_state_t   state;

    // FP units
    fp_unit_t        *mul_u;
    fp_unit_t        *sub_u;
    fp_unit_t        *div_u;

    // staging regs for memory data
    float             mem_I;
    float             mem_A;
    float             mem_v;
    float             mem_diag;
} backsub_t;

void backsub_init(backsub_t *st, int n_rows,
                  fp_unit_t *sub_u, fp_unit_t *mul_u, fp_unit_t *div_u);
void backsub_tick(backsub_t *st);