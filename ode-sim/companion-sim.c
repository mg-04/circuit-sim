#include <stdio.h>
#include <stdlib.h>

/*
 * Original Circuit Topology:
 *
 *           V(t)
 *             │
 *            [R]        // Resistor, R
 *             │
 *         Node A (v0)   // Voltage at the junction after R (before L)
 *             │
 *            [L]        // Inductor, L
 *             │         // Voltage across L is (v0 - v1)
 *         Node B (v1)   // Voltage at the junction between L and C (across the capacitor)
 *             │
 *            [C]        // Capacitor, C
 *             │
 *            GND
 *
 * Topology after Companion Model Transformation:
 * 
 *                V(t)
 *                  │
 *                 [R]
 *                  │
 *              Node A (v0)
 *                  │
 *      +-----------┴-----------+
 *      |                       |
 *      |   Inductor Companion  |  <-- Norton equivalent for L:
 *      |  (Parallel branch)    |      • Resistor: conductance G_N = Δt/(2L)
 *      |                       |      • Current source: I_L_eq = iL_prev + G_N*(v0_prev - v1_prev)
 *      +-----------┬-----------+
 *                  │
 *              Node B (v1)
 *                  │
 *      +-----------┴-----------+
 *      |                       |
 *      |   Capacitor Companion |  <-- Norton equivalent for C:
 *      |  (Parallel branch)    |      • Resistor: conductance G_C = 2C/Δt
 *      |                       |      • Current source: I_C_eq = -iC_prev - G_C*vC_prev
 *      +-----------┬-----------+
 *                  │
 *                 GND
 */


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
    double R = 10.0;        // Resistance in Ohm
    double L = 0.01;       // Inductance in Henry
    double C = 1e-6;       // Capacitance in Farad
    double dt = 1e-6;       // Time step in seconds
    int steps = 1500;       // simulate for 1000 steps (i.e. 1e-3 s total)

    // V(t) = 5u(t-1): at t = 0, V_current = 0.
    
    // Companion model parameters:
    double G_N = dt / (2 * L);    // For inductor: dt/(2L)
    double G_C = 2 * C / dt;      // For capacitor: 2C/dt

    // Initialize history variables to force a zero starting operating point.
    double iL_prev = 0.0;  // Previous inductor current (A)
    double vL_prev = 0.0;  // Previous inductor voltage across L (v0 - v1) (V)
    double iC_prev = 0.0;  // Previous capacitor current (A)
    double vC_prev = 0.0;  // Previous capacitor voltage (v1) (V)

    // Also initialize node voltages to zero.
    double v0 = 0.0, v1 = 0.0;

    // Simulation loop
    for (int n = 0; n < steps; n++) {
        double t = n * dt;
        // Define V(t) = 5u(t-1): at t < 1, V(t)=0. For our simulation, t is small, so V_current remains 0.
        double V_current = (t >= 1e-4 ? 5.0 : 0.0);

        // 1. Compute companion model history terms using trapezoidal rule.
        // At t = 0, these are 0.
        double I_L_eq = iL_prev + G_N * vL_prev;
        double I_C_eq = -iC_prev - G_C * vC_prev;

        // 2. Construct the nodal analysis matrix and RHS.
        // Node A (v0): (1/R + G_N)*v0 - G_N*v1 = V_current/R - I_L_eq.
        // Node B (v1): G_N*v0 - (G_N + G_C)*v1 = I_C_eq - I_L_eq.
        double G00 = 1.0 / R + G_N;
        double G01 = -G_N;
        double G10 = -G_N;
        double G11 = (G_N + G_C);
        double I0 = V_current / R - I_L_eq;
        double I1 = -I_C_eq + I_L_eq;

        // 3. Solve the 2x2 system for node voltages.
        // This should be done in HW
        solve2x2(G00, G01, G10, G11, I0, I1, &v0, &v1);

        // 4. For linear circuits, this always converges, so we can use the results directly.

        // 5. Advance the time step, and update the values
        // Compute the inductor current from its Norton model.
        double iL = G_N * (v0 - v1) + I_L_eq;
        // In a series circuit, capacitor current equals inductor current.
        double iC = iL;

        if (n % 10 == 0) {
            printf("Step %d, t = %lf s: v0 = %lf V, v1 = %lf V, iL = %lf A\n", n, t, v0, v1, iL);
        }

        // Update history variables for next time step.
        iL_prev = iL;
        vL_prev = v0 - v1;  // Voltage across inductor
        iC_prev = iC;
        vC_prev = v1;       // Capacitor voltage
    }
    return 0;
}
