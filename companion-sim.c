#include <stdio.h>
#include <stdlib.h>

// Function to solve a 2x2 linear system:
// G00*v0 + G01*v1 = I0
// G10*v0 + G11*v1 = I1
void solve2x2(double G00, double G01, double G10, double G11,
              double I0, double I1, double *v0, double *v1) {
    double det = G00 * G11 - G01 * G10;
    if (det == 0) {
        printf("Singular matrix!\n");
        exit(1);
    }
    *v0 = (I0 * G11 - I1 * G01) / det;
    *v1 = (I1 * G00 - I0 * G10) / det;
}

int main(void) {
    // Circuit parameters
    double R = 10.0;        // Resistance (Ohm)
    double L = 0.001;       // Inductance (H)
    double C = 10e-6;       // Capacitance (F)
    double dt = 1e-6;       // Time step (s)
    int steps = 1000;       // simulate for 1000 steps (i.e. 1e-3 s)

    // For V(t) = 5u(t-1), before t = 1 s, V = 0.
    // (At t=0, t < 1, so V_current will be 0.)
    
    // Companion model parameters
    double G_N = dt / (2 * L);    // For inductor: dt/(2L)
    double G_C = 2 * C / dt;      // For capacitor: 2C/dt

    // History variables for inductor and capacitor
    // Initialize all history variables to 0 to force a zero starting state.
    double iL_prev = 0.0;         // Previous inductor current (A)
    double vL_prev = 0.0;         // Previous inductor voltage (v0 - v1) (V)
    double iC_prev = 0.0;         // Previous capacitor current (A)
    double vC_prev = 0.0;         // Previous capacitor voltage (v1) (V)

    // Node voltages: v0 = Node A (after R), v1 = Node B (capacitor node)
    double v0 = 0.0, v1 = 0.0;

    // Simulation loop
    for (int n = 0; n < steps; n++) {
        double t = n * dt;
        // Define V(t) = 5u(t-1)
        double V_current = (t >= 1.0 ? 5.0 : 0.0);

        // Compute companion model history terms using trapezoidal rule:
        double I_L_eq = -iL_prev - G_N * vL_prev;  // Should be 0 at t = 0
        double I_C_eq = iC_prev - G_C * vC_prev;      // Should be 0 at t = 0

        // Construct the nodal analysis matrix and current vector:
        // Node A: (1/R + G_N)*v0 - G_N*v1 = V_current/R - I_L_eq
        // Node B: G_N*v0 - (G_N + G_C)*v1 = I_C_eq - I_L_eq
        double G00 = 1.0 / R + G_N;
        double G01 = -G_N;
        double G10 = G_N;
        double G11 = -(G_N + G_C);
        double I0 = V_current / R - I_L_eq;
        double I1 = I_C_eq - I_L_eq;

        // Solve the 2x2 system
        solve2x2(G00, G01, G10, G11, I0, I1, &v0, &v1);

        // Compute the inductor current (from its Norton model)
        double iL = G_N * (v0 - v1) + I_L_eq;
        // In a series circuit, capacitor current equals inductor current
        double iC = iL;

        // For the first few steps, print the values
        if (n < 10) {
            printf("Step %d, t = %lf s: v0 = %lf V, v1 = %lf V, iL = %lf A\n", n, t, v0, v1, iL);
        }
        // Update history for next time step
        iL_prev = iL;
        vL_prev = v0 - v1;
        iC_prev = iC;
        vC_prev = v1;
    }
    return 0;
}
