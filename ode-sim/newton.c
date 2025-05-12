// newton.c
#include "circuit.h"

float G_sta[MAT_SIZE][MAT_SIZE];
float I_sta[MAT_SIZE];
float G_lin[MAT_SIZE][MAT_SIZE];
float I_lin[MAT_SIZE];

// main loop to do time and nonlinear simulation

/* zero G and Ivec */
void clear_system(void) {
    for (int i = 0; i < MAT_SIZE; i++) {
        Ivec[i] = 0.0f;
        for (int j = 0; j < MAT_SIZE; j++)
            G[i][j] = 0.0f;
    }
}

/* clear everything EXCEPT static components */
void clear_system_sta(void) {
    memcpy(G_lin, G_sta, sizeof G_sta);
    memcpy(G, G_sta, sizeof G_sta);
    memcpy(I_lin, I_sta, sizeof I_sta);
    memcpy(Ivec, I_sta, sizeof I_sta);
}

/* stamp all static components */
void stamp_static(void) {
    for (int i = 0; i < ncomps; i++) {
        if (comps[i].type == STA_T && comps[i].stamp_lin) {
            comps[i].stamp_lin(&comps[i], G_sta, I_sta);
        }
    }
}

/* Main loop: linear and nonlinear */
void update_all(float t) {
    (void)t;
    // 0. retrieve static component matrix
    clear_system_sta();

    // 1. stamp all linear components
    for (int i = 0; i < ncomps; i++) {
        if (comps[i].type == LIN_T && comps[i].stamp_lin) {
            comps[i].stamp_lin(&comps[i], G, Ivec);
        }
    }

    // 2. Snapshot G, I with only linear components, and previous v
    float prev_v[MAT_SIZE];
    memcpy(G_lin, G, sizeof G);
    memcpy(I_lin, Ivec, sizeof Ivec);
    memcpy(v_prev, v, sizeof v);

    // 3. Newton-Raphson loop for all nonlinear components
    for (int iter = 0; iter < MAX_NR_ITER; iter++) {
        // 3.1 restore the linear stamps
        memcpy(G, G_lin, sizeof G);
        memcpy(Ivec, I_lin, sizeof Ivec);

        // 3.2 stamp all nonlinear components
        for (int i = 0; i < ncomps; i++) {
            if (comps[i].type == NL_T && comps[i].stamp_nl)
                comps[i].stamp_nl(&comps[i], G, Ivec);
        }

        // 3.3 solve the system
        if (PRINT_MAT)
            print_matrix(G, Ivec, nnodes);

        /* solve_system() solves in v, for Gv = I
        G, v, Ivec are all declared globally*/
        solve_system(nnodes);

        if (PRINT_MAT)
            print_vector(v, nnodes);

        // 3.4 compute dv, check for convergence
        float maxdv = 0.0f;
        for (int n = 0; n < nnodes; n++) {
            float dv = fabsf(v[n] - prev_v[n]);
            if (dv > maxdv) maxdv = dv;
        }
        if (PRINT_MAT)
            printf("iter %d: max_res=%.6g\n", iter, maxdv);

        if (maxdv < NR_TOL) {   // converged!
            break;
        }

        // 3.5 Update every device's internal operating point
        for (int i = 0; i < ncomps; i++) {
            if (comps[i].type == NL_T && comps[i].update) {
                comps[i].update(&comps[i]); // update diode only
            }
        }

        // 3.6 prepare for next iteration
        memcpy(prev_v, v, sizeof prev_v);
    }

    // 4) final update so device states match the converged voltages
    for (int i = 0; i < ncomps; i++) {
        if (comps[i].type == LIN_T && comps[i].update) {
            comps[i].update(&comps[i]);
        }
    }
}

/* prints the type of every component*/
void print_components(void) {
    for (int i = 0; i < ncomps; i++) {
        printf("Component %d: ", i);
        switch (comps[i].type) {
            case LIN_T: printf("LIN_T "); break;
            case STA_T: printf("STA_T "); break;
            case NL_T:  printf("NL_T ");  break;
            default:    printf("??? ");   break;
        }
        printf("\n");
    }
}