// debug.h

#include <stdio.h>
#include "fsm.h"      // for gaussian_flat_t, state_t
#include "fp.h"           // for fp_unit_t


void print_matrix_mem(int n);
void print_matrix(float m[][MAT_SIZE], float I[MAT_SIZE], int n);
void print_vector(float v[MAT_SIZE], int n);


void gaussian_flat_print_header(FILE *fp);
void gaussian_flat_print_csv(FILE *fp, const gaussian_flat_t *f);
