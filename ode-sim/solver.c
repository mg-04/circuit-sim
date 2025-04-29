// to be implemented in hardware

#include "circuit.h"

// Takes global matrix G[][], RHS vector Ivec[]
// and solves for the unknowns global in v[]

// — Zero out G and Ivec —
void clear_system(void) {
    for (int i = 0; i < MAT_SIZE; i++) {
        Ivec[i] = 0.0f;
        for (int j = 0; j < MAT_SIZE; j++)
            G[i][j] = 0.0f;
    }
}

// — Simple Gaussian elimination for G·v = Ivec —
void solve_system(int n) {
    // n is the number of unknowns (nodes)
    float A[MAT_SIZE][MAT_SIZE+1];
    for (int i = 0; i < n; i++) {
        memcpy(A[i], G[i], n * sizeof(float));
        A[i][n] = Ivec[i];
    }
    for (int k = 0; k < n; k++) {
        int piv = k;
        for (int i = k+1; i < n; i++)
            if (fabsf(A[i][k]) > fabsf(A[piv][k]))
                piv = i;
        if (fabsf(A[piv][k]) < 1e-12f) {
            fprintf(stderr, "Singular matrix at row %d\n", k);
            exit(1);
        }


        if (piv != k)
            for (int j = k; j <= n; j++)
                { float t = A[k][j]; A[k][j] = A[piv][j]; A[piv][j] = t; }
        for (int i = k+1; i < n; i++) {
            float m = A[i][k] / A[k][k];
            for (int j = k; j <= n; j++)
                /*
                This is the most expensive step
                Multiplication, and subtraction
                Need something in the memory fetching the result in the memory, and then save its result
                Nice thing: Just iterate over a bunch of js

                Memory block: A (starts at 0)
                    Make size a power of 2 (let's say 128x128)
                    Input: address (translated from i, j), WE, data
                         Address fetcher: input i and j, output: address
                         Registers for i, j, k                 
                    Output: data

                m is the result from a division, done once per row
                    Probably a register somewhere that holds the value of m

                */
                A[i][j] -= m * A[k][j];
        }
    }
    for (int i = n-1; i >= 0; i--) {
        float sum = A[i][n];
        for (int j = i+1; j < n; j++)
            sum -= A[i][j] * v[j];
        v[i] = sum / A[i][i];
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