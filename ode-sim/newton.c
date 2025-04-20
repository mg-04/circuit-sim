#include "circuit.h"

// main loop to do time and nonlinear simulation
// — Single update call —
// — the single update_all(t) call —
void update_all(float t) {
    // 1) stamp all linear parts once
    clear_system();
    for (int i = 0; i < ncomps; i++) {
        if (comps[i].stamp_lin) {
            comps[i].stamp_lin(&comps[i], G, Ivec);
        }
    }
    //printf("Linear components stamped\n");
    //print_matrix(G, Ivec, nnodes);

    // 2) Snapshot G, I with only linear components, and previous v
    float G_lin[MAT_SIZE][MAT_SIZE];
    float I_lin[MAT_SIZE];
    float prev_v[MAT_SIZE];
    memcpy(G_lin, G, sizeof G);
    memcpy(I_lin, Ivec, sizeof Ivec);
    memcpy(v_prev, v, sizeof v);

    // 3) Newton-Raphson loop for all nonlinear devices
    for (int iter = 0; iter < MAX_NR_ITER; iter++) {
        // 3.1 restore the linear stamps
        memcpy(G,    G_lin, sizeof G);
        memcpy(Ivec, I_lin, sizeof Ivec);

        // 3.2 stamp *only* nonlinear models
        for (int i = 0; i < ncomps; i++) {
            if (comps[i].stamp_nl)
                comps[i].stamp_nl(&comps[i], G, Ivec);
        }

        // 3.3 solve the system
        if (PRINT_MAT)
            print_matrix(G, Ivec, nnodes);
        solve_system(nnodes);
        if (PRINT_MAT)
            print_vector(v, nnodes);

        /* solve_system() solves in v, for Gv = I
        G, v, Ivec are all declared globally*/

        // 3.4 compute dv, check for convergence
        float maxdv = 0.0f;
        for (int n = 0; n < nnodes; n++) {
            float dv = fabsf(v[n] - prev_v[n]);
            if (dv > maxdv) maxdv = dv;
        }
        if (PRINT_MAT)
            printf("iter %d: max_res=%.6g\n", iter, maxdv);
        if (maxdv < 1e-4f) {    // TODO: make this a global constant
            // converged!
            break;
        }

        // 3.5 Update every device's internal operating point
        for (int i = 0; i < ncomps; i++) {
            if (comps[i].update && comps[i].type == NL_T) {
                comps[i].update(&comps[i]); // update diode only
            }
        }

        // 3.6 prepare for next iteration
        memcpy(prev_v, v, sizeof prev_v);
    }

    // 4) final update so device states match the converged voltages
    for (int i = 0; i < ncomps; i++) {
        if (comps[i].update) {
            comps[i].update(&comps[i]);
        }
    }
    
}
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