#include "pivot.h"
#include "pivot_swapper.h"
#include "inner.h"
#include "backsub.h"
#include "gaussian.h"
#include <stdlib.h>
#include <math.h>
#include <time.h>

/* test program for */
void print_matrix(float m[][MAT_SIZE], float I[MAT_SIZE], int n);
void print_vector(float v[MAT_SIZE], int n);
char *memory;
/* 128 by 128 for G, then stores 128 I and 128 v*/

// reference program for the hardware pivot finder
int ref_pivot(int n, int k, float G[][MAT_SIZE]) {
    int piv = k;
    for (int i = k+1; i < n; i++)
        if (fabsf(G[i][k]) > fabsf(G[piv][k]))
            piv = i;
    if (fabsf(G[piv][k]) < 1e-12f) {
        fprintf(stderr, "Singular matrix at row %d\n", k);
        exit(1);
    }
    return piv;
}

// Software reference swap rows k and p
void ref_swap(int n, int k, int p, float M[][MAT_SIZE], float I[MAT_SIZE]) {
    for (int j = k; j < n; j++) {
        float t = M[k][j];
        M[k][j] = M[p][j];
        M[p][j] = t;
    }
    float t = I[k];
    I[k] = I[p];
    I[p] = t;
}

void ref_inner(int k, float G[][MAT_SIZE], float I[MAT_SIZE], float v_ref[MAT_SIZE]) {
    for (int i = k+1; i < MAT_SIZE; i++) {
        float m = G[i][k] / G[k][k];
        for (int j = k; j <= MAT_SIZE; j++)
            G[i][j] -= m * G[k][j];
        I[i] -= m * I[k];
    }
}

void ref_backsub(float G[][MAT_SIZE], float I[MAT_SIZE], float v_ref[MAT_SIZE]) {
    for (int i = MAT_SIZE-1; i >= 0; i--) {
        float sum = I[i];  // RHS
        for (int j = i+1; j < MAT_SIZE; j++){
            sum -= G[i][j] * v_ref[j];
            }
        v_ref[i] = sum / G[i][i];
    }
}


void random_mat_gen(void) {

    for (int i = 0; i < MAT_SIZE; i++) {
        for (int j = 0; j < MAT_SIZE; j++) {
            float r = ((float)rand() / RAND_MAX) * 200.0f - 100.0f;
            size_t idx = (size_t)i * MAT_SIZE + j;
            memcpy(memory + idx * sizeof(float), &r, sizeof(float));
        }
    }
    
    // 2) fill I (RHS) with random floats in [-100,100]
    size_t I_base_bytes = (size_t)MAT_SIZE * MAT_SIZE * sizeof(float);
    for (int i = 0; i < MAT_SIZE; i++) {
        float r = ((float)rand() / RAND_MAX) * 200.0f - 100.0f;
        memcpy(memory + I_base_bytes + i * sizeof(float), &r, sizeof(float));
    }
    print_matrix((float **)memory, (float *)(memory+I_base_bytes), MAT_SIZE);
}

// --- random upper‐triangular generator ---
void random_upper_triangular() {
    for (int i = 0; i < MAT_SIZE; i++) {
        for (int j = 0; j < MAT_SIZE; j++) {
            float r;
            if (j < i) {
                r = 0.0f;
            } else if (j==i) {
                // diagonal: avoid too-small pivots
                r = ((float)rand()/RAND_MAX)*100.0f + 1.0f;
            } else {
                r = ((float)rand() / RAND_MAX) * 200.0f - 100.0f;
            }
            size_t idx = (size_t)i * MAT_SIZE + j;
            memcpy(memory + idx * sizeof(float), &r, sizeof(float));
        }
    }
    
    // 2) fill I (RHS) with random floats in [-100,100]
    size_t I_base_bytes = (size_t)MAT_SIZE * MAT_SIZE * sizeof(float);
    for (int i = 0; i < MAT_SIZE; i++) {
        float r = ((float)rand() / RAND_MAX) * 200.0f - 100.0f;
        memcpy(memory + I_base_bytes + i * sizeof(float), &r, sizeof(float));
    }
    print_matrix((float **)memory, (float *)(memory+I_base_bytes), MAT_SIZE);
}

// Loop Gaussian.c
int main(void) {
    // allocate memory and fill it with random floats
    srand((unsigned)time(NULL));
    memory = malloc(MAT_SIZE * (MAT_SIZE+2) * sizeof(float));
    random_mat_gen();

    // copy G to our local solver for validation
    float G[MAT_SIZE][MAT_SIZE];
    float I[MAT_SIZE];
    float v_ref[MAT_SIZE];
    memcpy(G, memory, MAT_SIZE * MAT_SIZE * sizeof(float));
    memcpy(I, memory + (size_t)MAT_SIZE * MAT_SIZE * sizeof(float), MAT_SIZE * sizeof(float));
    int all_ok = 1;

    // fp unit dummy models
    fp_unit_t fp_sub = {.type= 1, .latency = 3};
    fp_unit_t fp_mul = {.type=2, .latency = 3};
    fp_unit_t fp_div = {.type=3, .latency = 6};
    
    // for each pivot column k, run the hardware finder and swapper
    for (int k = 0; k < MAT_SIZE; k++) {
        printf("-----Pivot finder check for k=%d-----\n", k);
        pivot_finder_t pf;
        pivot_finder_init(&pf, MAT_SIZE, k);

        // find pivot from hw
        while (!pf.pivot_done) {
            pivot_finder_tick(&pf);
        }

        // find pivot from software
        int sw = ref_pivot(MAT_SIZE, k, G);

        // compare results
        printf("k=%d, hw_pivot=%2d, sw_pivot=%2d%s\n",
               k, pf.pivot, sw,
               (pf.pivot==sw ? "" : "  <<< MISMATCH!"));
        if (pf.pivot != sw) all_ok = 0;

        printf("-----Pivot swapper check for k=%d-----\n", k);
        pivot_swapper_t ps;
        pivot_swapper_init(&ps, k, MAT_SIZE, pf.pivot);
        while (!ps.pivot_swap_done) {
            pivot_swapper_tick(&ps);
        }
        // Software swap reference
        ref_swap(MAT_SIZE, k, sw, G, I);
        /*
        printf("ref:\n");
        print_matrix(G, I, MAT_SIZE);
        printf("hw:\n");
        print_matrix((float **)memory, (float *)(memory + (size_t)MAT_SIZE * MAT_SIZE * sizeof(float)), MAT_SIZE);
        */

        // Compare rows after swap
        for (int j = 0; j < MAT_SIZE; j++) {
            float v1 = read_float(get_G(k, j));
            float v2 = G[k][j];
            if (fabsf(v1 - v2) > EPSILON) {
                printf("Row swap mismatch at k=%d, j=%d: hw=%.6f ref=%.6f\n", k, j, v1, v2);
                all_ok = 0;
            }
            // check swapped pivot row too
            float u1 = read_float(get_G(pf.pivot, j));
            float u2 = G[pf.pivot][j];
            if (fabsf(u1 - u2) > EPSILON) {
                printf("Row swap mismatch at pivot=%d, j=%d: hw=%.6f ref=%.6f\n", pf.pivot, j, u1, u2);
                all_ok = 0;
            }
        }

        // do an inner loop iteration
        printf("-----Inner loop check for k=%d-----\n", k);
        elimination_t el;
        elim_init(&el, MAT_SIZE, k, &fp_div, &fp_mul, &fp_sub);
        while(!el.done) {
            elim_tick(&el);
        }
        // run software inner loop
        ref_inner(k, G, I, v_ref);
        // compare rows and rhs
        for (int i = 0; i < MAT_SIZE; i++){
            for (int j = 0; j < MAT_SIZE; j++){
                float v1 = read_float(get_G(i, j));
                float v2 = G[i][j];
                if (fabsf(v1 - v2) > EPSILON) {
                    printf("Inner loop mismatch at i=%d, j=%d: hw=%.6f ref=%.6f\n", i, j, v1, v2);
                    all_ok = 0;
                }
            }
            float i1 = read_float(get_I(i));
            float i2 = I[i];
            if (fabsf(i1 - i2) > EPSILON) {
                printf("Inner loop mismatch at I[%d]: hw=%.6f ref=%.6f\n", i, i1, i2);
                all_ok = 0;
            }
        }
    }

    if (all_ok)
        printf("\nAll pivots match!\n");
    else
        printf("\nSome pivots disagreed.\n");


    // back sub tester
    // reset memory to a random upper-triangular matrix
    random_upper_triangular();
    size_t I_base_bytes = (size_t)MAT_SIZE * (MAT_SIZE) * sizeof(float);
    size_t v_base_bytes = (size_t)MAT_SIZE * (MAT_SIZE+1) * sizeof(float);
    memcpy(G, memory, MAT_SIZE * MAT_SIZE * sizeof(float));
    memcpy(I, memory + I_base_bytes, MAT_SIZE * sizeof(float));
    memset(memory + v_base_bytes, 0, MAT_SIZE * sizeof(float));

    // run hardware back-sub simulator
    backsub_t bs;
    backsub_init(&bs, MAT_SIZE, &fp_sub, &fp_mul, &fp_div);
    while (!bs.backsub_done) {
        //printf("tick\n");
        backsub_tick(&bs);
    }

    // run software back-sub
    ref_backsub(G, I, v_ref);

    // compare results
    for (int i = 0; i < MAT_SIZE; i++) {
        float diff = fabsf(v_ref[i] - read_float(get_v(i)));
        if (diff > EPSILON) {
            printf("Mismatch at i=%d: ref=%.6f hw=%.6f (delta=%.6f)\n",
                   i, v_ref[i], read_float(get_v(i)), diff);
            all_ok = 0;
        }
    }
    if (all_ok) {
        printf("Back-substitution passed on random upper-triangular test.\n");
        return EXIT_SUCCESS;
    } else {
        printf("Some tests FAILED.\n");
        return EXIT_FAILURE;
    }
}

void print_matrix(float m[][MAT_SIZE], float I[MAT_SIZE], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%8.4g ", m[i][j]);
        printf(" | %8.4g\n", I[i]);
    }
    printf("\n");
}

void print_vector(float v[MAT_SIZE], int n) {
    for (int i = 0; i < n; i++)
        printf("%8.4g ", v[i]);
    printf("\n");
}

void *get_G(int i, int j) {
    return (void *)(memory + (i << (MAT_SHIFT+FLOAT_SHIFT)) + (j << FLOAT_SHIFT));
}

void *get_I(int i) {
    return (void *)(memory + (MAT_SIZE << (MAT_SHIFT+FLOAT_SHIFT)) + (i << FLOAT_SHIFT));
}

void *get_v(int i) {
    return (void *)(memory + ((MAT_SIZE+1) << (MAT_SHIFT+FLOAT_SHIFT)) + (i << FLOAT_SHIFT));
}

float read_float(void *addr) {
    return *(float *)addr;
}
void write_float(void *addr, float val) {
    memcpy(addr, &val, sizeof(float));
}

