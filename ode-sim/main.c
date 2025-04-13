// main.c
#include "circuit.h"

// tester program


// — Global nodal matrix and RHS —
float G[MAT_SIZE][MAT_SIZE];
float Ivec[MAT_SIZE];
float v[MAT_SIZE], v_prev[MAT_SIZE];
float t = 0.0f;

// — Example input functions —
float step5(float t) { return t >= 1e-4f ? 5.0f : 0.0f; }
float dc5(float t) { return 5.0f; }
float dc10(float t) { return 10.0f; }
float dc0(float t) { return 0.0f; }
float sin5(float t) { return 5.0f * sinf(2.0f * M_PI * 1000.0f * t); }
// two‑tone source: 100 Hz + 10 kHz, 1 V each
float two_tone(float t) {
    return sinf(2.0f * M_PI * 100.0f * t)
         + sinf(2.0f * M_PI * 10000.0f * t);
}

int main(void) {
    // open a CSV for output
    FILE *fp = fopen("results.csv", "w");
    if (!fp) {
        perror("fopen");
        return 1;
    }
    // write a header line
    fprintf(fp, "time,vin,vout\n");

    // sipmple RC circuit
    /*
    add_vsrc(0, -1, 2, step5);
    add_res(0, 1, 10.0f);
    add_ind(1, 3,  1e-3f, 5e-6f);
    add_cap(3, -1, 1e-6f, 5e-6f);
    nnodes = 4;*/

    // simple diode tester
    /*add_isrc(0, -1, dc5);
    add_res(0, -1, 100.0f);
    add_res(0, 1, 10000.0f);
    add_diode(1, -1, 1e-15f, 0.025875f);
    nnodes = 2;*/
    

    // simple diode-cap tester
    /*
    add_vsrc(0, -1, 1, sin5);
    add_res(0, 2, 1.0f);
    add_diode(2, 3, 1e-15f, 0.025875f);
    add_cap(3, -1, 1e-6f, 5e-6f);
    nnodes = 4;*/
    
    // diode voltage doubler
    
    add_vsrc(0, -1, 1, sin5);
    add_res(0, 2, 1.0f);
    add_cap(2, 3, 1e-6f, 5e-6f);
    add_diode(-1, 3, 1e-15f, 0.025875f);
    add_diode(3, 4, 1e-15f, 0.025875f);
    add_cap(4, -1, 1e-6f, 5e-6f);
    nnodes = 5; 

    // vcvs tester (opamp)
    /*
    add_vsrc(1, -1, 0, dc5);
    add_res(2, -1, 1000.0f);
    add_res(2, 3, 1000.0f);
    add_vcvs(3, -1, 1, 2, 4, 100.0f);
    nnodes = 5;*/


    // opamp integrator
    /*add_vsrc(1, -1, 0, dc5);
    add_res(2, 1, 1000.0f);
    add_cap(2, 3, 1e-5f, 5e-6f);
    add_vcvs(3, -1, -1, 2, 4, 1000000.0f);
    nnodes = 5;
    print_components();*/

    // 4th order filter!
    /*
    // 1) Two‑tone voltage source between node 1 → ground(-1), extra I‑unknown = 0
    add_vsrc(1, -1, 0, two_tone);  

    // 2) Stage‑1 Sallen–Key (R1, C1, R2, C2)
    add_res (1, 2, 10000.0f);        // R1 = 10 kΩ 
    add_cap (3, -1, 15.915e-9f, 5e-6f);// C1 = 15.915 nF 
    add_res (2, 3, 10000.0f);        // R2 = 10 kΩ 
    add_cap (2, 4, 15.915e-9f, 5e-6f);// C2 = 15.915 nF 


    add_vcvs(4, -1, 3, 4, 9, 1e6f);  // ideal op‑amp #1

    // 3) Stage‑2 Sallen–Key (identical)
    add_res (4, 5, 10000.0f);        // R1
    add_cap (6, -1, 15.915e-9f, 5e-6f);// C1
    add_res (5, 6, 10000.0f);        // R2
    add_cap (5, 7, 15.915e-9f, 5e-6f);// C2

    //    Non‑inverting gain block for stage‑2: Ra=10 kΩ, Rb≈5.858 kΩ
    add_vcvs(7, -1, 6, 7, 8, 1e6f);  // ideal op‑amp #2:

    // 4) total number of unknowns = highest node/index + 1
    //    nodes 0–9, so:
    // vout: node 7!
    nnodes = 10;
    */

    // simple nmos tester
    /*
    add_vsrc(0, -1, 1, dc5);    // g
    add_vsrc(2, -1, 3, dc5);    // d
    add_nmos(0, 2, -1, 0.02f, 1.5f); // ng=0, nd=2, ns=-1
    nnodes = 4;
    */

    // nmos convergence tester
    /*
    add_vsrc(0, -1, 3, dc5);    // g
    add_vsrc(1, -1, 4, dc10);    // d
    add_res(1, 2, 100.0f); 
    add_nmos(0, 2, -1, 0.02f, 1.5f, 0.005); // ng=0, nd=3, ns=2
    nnodes = 5;
    */
    
    // cmos not gate
    /*
    add_vsrc(0, -1, 4, dc5);    // g
    add_vsrc(1, -1, 3, dc5);    // dd
    add_nmos(0, 2, -1, 0.02f, 1.5f, 0.000); // ng=0, nd=4, ns=-1
    add_pmos(0, 2, 1, 0.02f, 1.5f, 0.000); // ng=0, nd=5, ns=-1
    //add_res(2, -1, 1e10f);
    nnodes = 5;
    */


    memset(v, 0, sizeof v); 

    for (int n = 0; n < 10000; n++) {
        t = n * 5e-6f;
        update_all(t);
        if (n % 100 == 0) {
            // change to fprintf(f, ...) to write to csv
            printf("%.6g,%.6g,%.6g\n",
                    t,
                    v[2],   // vin at node 1
                    v[4]   // vout at node 4
            );
        }
    }
    return 0;
}
