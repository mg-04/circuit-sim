#include <stdio.h>
#include <stdlib.h>

// Voltage source function: returns 5V constant in this example.
double V(double t) {
    return 5.0;
}

int main(void) {
    // Circuit parameters (modify these as desired)
    double R = 10;   // Resistance in ohms (2 kΩ)
    double L = 0.001;    // Inductance in henries (1 mH)
    double C = 1e-6;   // Capacitance in farads (100 µF)
    
    // Simulation parameters
    double dt = 1e-7;    // Time step (seconds)
    double t_end = 0.01; // Total simulation time (seconds)

    // Initial conditions: assume the circuit starts at rest.
    double i = 0.0;    // Initial inductor current (A)
    double vC = 0.0;   // Initial capacitor voltage (V)
    double t = 0.0;    // Start time

    // Open a file for output to save simulation data.
    FILE *fp = fopen("lrc_sim.csv", "w");
    if (fp == NULL) {
        perror("Failed to open file for writing");
        return EXIT_FAILURE;
    }
    // Write CSV header
    fprintf(fp, "t,i,vC\n");

    // Main simulation loop using forward Euler integration
    while (t < t_end) {
        // Compute the derivatives based on the circuit equations:
        // di/dt = (V(t) - R*i - vC) / L
        double di_dt = (V(t) - R * i - vC) / L;
        // dvC/dt = i / C
        double dvC_dt = i / C;

        // Update the state variables
        i += di_dt * dt;
        vC += dvC_dt * dt;
        t += dt;

        // Write the current time, inductor current, and capacitor voltage to the file
        fprintf(fp, "%lf,%lf,%lf\n", t, i, vC);
    }
    
    fclose(fp);
    printf("Simulation complete. Data saved to lrc_sim.csv\n");
    return 0;
}
