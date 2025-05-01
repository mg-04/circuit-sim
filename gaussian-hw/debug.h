// debug.h

#include <stdio.h>
#include "fsm.h"      // for gaussian_flat_t, state_t
#include "fp.h"           // for fp_unit_t


void print_matrix_mem(int n);
void print_matrix(float m[][MAT_SIZE], float I[MAT_SIZE], int n);
void print_vector(float v[MAT_SIZE], int n);


// CSV‐friendly names for top‐level FSM states 
static const char* gs_state_names[] = {
    "PF_INIT","PF_READ_DIAG","PF_SCAN_CHECK","PF_READ_VAL","PF_EVALUATE",
    "PS_SWAP_G_A","PS_SWAP_G_B","PS_SWAP_G_WA","PS_SWAP_G_WB",
    "PS_SWAP_I_A","PS_SWAP_I_B","PS_SWAP_I_WA","PS_SWAP_I_WB",
    "EL_INIT_READ_PIVOT","EL_INIT_SETUP","EL_READ_AIK","EL_DIV_START","EL_DIV_WAIT",
    "EL_COL_SETUP","EL_READ_COL","EL_READ_ROW","EL_MUL_START","EL_MUL_WAIT",
    "EL_SUB_START","EL_SUB_WAIT","EL_WRITE_COL","EL_COL_INCREMENT","EL_ROW_INCREMENT",
    "BS_READ_I","BS_SETUP","BS_READ_A","BS_READ_V","BS_MUL_START","BS_MUL_WAIT",
    "BS_NEXT_CHECK","BS_READ_DIAG","BS_DIV_START","BS_DIV_WAIT","BS_ROW_DEC",
    "GS_CHECK_K","GS_DONE"
};

void gaussian_flat_print_header(FILE *fp);
void gaussian_flat_print_csv(FILE *fp, const gaussian_flat_t *f);
