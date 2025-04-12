#include "circuit.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAT_SIZE     20    // maximum number of nodes
#define MAX_COMPS    100   // maximum number of components
#define MAX_NR_ITER  50
#define NR_TOL       1e-6f

// — Global nodal matrix and RHS —
float G[MAT_SIZE][MAT_SIZE];
float Ivec[MAT_SIZE];
float G_lin[MAT_SIZE][MAT_SIZE];
float I_lin[MAT_SIZE];
float v[MAT_SIZE], v_prev[MAT_SIZE];


Component comps[MAX_COMPS];
int       ncomps = 0;
int       nnodes = 0;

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

// — Resistor (and Norton‐equiv Vsrc) stamp with -1 = ground —
void res_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    Res *r = &c->u.res;
    float G = 1.0f / r->R;
    int   n1 = r->n1, n2 = r->n2;

    if (n1 != -1) Gm[n1][n1] += G;
    if (n2 != -1) Gm[n2][n2] += G;
    if (n1 != -1 && n2 != -1) {
        Gm[n1][n2] -= G;
        Gm[n2][n1] -= G;
    }
}

// — Voltage source stamp (ideal via large‑g Norton) —
void vsrc_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    // Adding an ideal voltage source
    // adds a new "virtual" node (ni) to the circuit.
    VSrc *s = &c->u.vsrc;
    float E = s->voltage(t);
    //printf("vsrc_stamp: E=%.6g\n", E);
    int   n1 = s->n1, n2 = s->n2, ni = s->ni;

    if (n1 != -1) {
        Gm[n1][ni] += 1.0f;
        Gm[ni][n1] += 1.0f;  // symmetry for the voltage equation
    }
    if (n2 != -1) {
        Gm[n2][ni] -= 1.0f;
        Gm[ni][n2] -= 1.0f;
    }

    // 3) Voltage equation: v(n1) - v(n2) = E
    //    stamped as  +1·v(n1)  -1·v(n2)  +0·I_vs  = E
    I[ni] += E;
}

void isrc_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    // simple
    ISrc *s = &c->u.isrc;
    float Ieq = s->current(t);
    int   n1 = s->n1, n2 = s->n2;

    if (n1 != -1) I[n1] += Ieq;
    if (n2 != -1) I[n2] -= Ieq;
}

void print_matrix(float m[][MAT_SIZE], float I[MAT_SIZE], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%8.4g ", m[i][j]);
        printf(" | %8.4g\n", I[i]);
    }
    printf("\n");
}

// — Capacitor companion stamp & update —
void cap_stamp_lin(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    Cap *p = &c->u.cap;
    float Gc  = p->C / p->dt;

    float i_prev = p->i_prev;
    int n1 = p->n1, n2 = p->n2;
    if (n1 != -1) Gm[n1][n1] += Gc;
    if (n2 != -1) Gm[n2][n2] += Gc;
    if (n1 != -1 && n2 != -1) {
        Gm[n1][n2] -= Gc;
        Gm[n2][n1] -= Gc;
    }
    if (n1 != -1) I[n1] -= i_prev; // Ieq is defined leaving n1, entering n2
    if (n2 != -1) I[n2] += i_prev;
}
void cap_update(Component *c) {
    Cap *p = &c->u.cap;
    float vc  = (p->n1!=-1? v[p->n1]:0) - (p->n2!=-1? v[p->n2]:0);
    float Gc  = p->C / p->dt;
    float Ieq = -Gc * vc;
    p->i_prev = Ieq;
    p->v_prev = vc;
    //printf("cap_update: i_prev=%.6g  v_prev=%.6g Ieq=%.6g\n", p->i_prev, p->v_prev, Ieq);
}

// — Inductor companion stamp & update —
void ind_stamp_lin(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    Ind *p = &c->u.ind;
    float Gn  = p->dt / p->L;

    float i_prev = p->i_prev;
    int n1 = p->n1, n2 = p->n2;
    if (n1 != -1) Gm[n1][n1] += Gn;
    if (n2 != -1) Gm[n2][n2] += Gn;
    if (n1 != -1 && n2 != -1) {
        Gm[n1][n2] -= Gn;
        Gm[n2][n1] -= Gn;
    }
    if (n1 != -1) I[n1] -= i_prev;
    if (n2 != -1) I[n2] += i_prev;
}
void ind_update(Component *c) {
    Ind *p = &c->u.ind;
    float vl  = (p->n1!=-1? v[p->n1]:0) - (p->n2!=-1? v[p->n2]:0);
    float Gn  = p->dt / p->L;
    float Ieq = Gn * vl;
    p->i_prev = p->i_prev + Ieq;
    p->v_prev = vl;
    //printf("ind_update: i_prev=%.6g  v_prev=%.6g\n", p->i_prev, p->v_prev);
}

// — Diode (nonlinear) stamp & update companion model —
void dio_stamp_nl(Component *c, float Gm[][MAT_SIZE], float I[]) {
    Diode *d = &c->u.dio;
    // Compute new companion parameters
    //float Vd   = (d->n1!=-1? v_prev[d->n1]:0) - (d->n2!=-1? v_prev[d->n2]:0);
    float Vd = d->v_prev;
    float ExpV = expf(Vd / d->Vt);  
    float Geq_prev = d->Geq;
    float Ieq_prev  = d->Ieq;
    d->Geq      = (d->Is / d->Vt) * ExpV;   // Geq = Is/Vt * exp(Vd/Vt)
    d->Ieq     = d->Is * (ExpV - 1.0f) - d->Geq * Vd;   // Ieq = Id - Geq*Vd
    //printf("diode_stamp_nl: Vd=%.6g  Geq=%.6g  Ieq=%.6g Geq_prev=%.6g\n", Vd, d->Geq, d->Ieq, Geq_prev);

    // Update the matrix
    int n1 = d->n1, n2 = d->n2;
    if (n1 != -1) Gm[n1][n1] += (d->Geq);
    if (n2 != -1) Gm[n2][n2] += (d->Geq);
    if (n1 != -1 && n2 != -1) {
        Gm[n1][n2] -= (d->Geq);
        Gm[n2][n1] -= (d->Geq);
    }
    if (n1 != -1) I[n1] -= (d->Ieq);
    if (n2 != -1) I[n2] += (d->Ieq);
}
void dio_update(Component *c) {
    Diode *d = &c->u.dio;
    d->v_prev = (d->n1!=-1? v[d->n1]:0) - (d->n2!=-1? v[d->n2]:0);
    //printf("diode_update: v_prev=%.6g\n", d->v_prev);
}

// — Component registration —
void add_vsrc(int n1,int n2, int ni, float (*volt)(float)) {
    // ni for an internal node for an extra row in the equation.
    Component *c = &comps[ncomps++];
    c->type      = VSRC_T;
    c->stamp_lin = vsrc_stamp;
    c->stamp_nl  = NULL;
    c->update    = NULL;
    c->u.vsrc     = (VSrc){n1,n2, ni, volt};
}
void add_isrc(int n1,int n2, float (*curr)(float)) {
    Component *c = &comps[ncomps++];
    c->type      = ISRC_T;
    c->stamp_lin = isrc_stamp;
    c->stamp_nl  = NULL;
    c->update    = NULL;
    c->u.isrc     = (ISrc){n1,n2, curr};
}
void add_res(int n1,int n2, float R) {
    Component *c = &comps[ncomps++];
    c->type      = RES_T;
    c->stamp_lin = res_stamp;
    c->stamp_nl  = NULL;
    c->update    = NULL;
    c->u.res     = (Res){n1,n2,R};
}
void add_cap(int n1,int n2,float C,float dt) {
    Component *c = &comps[ncomps++];
    c->type      = CAP_T;
    c->stamp_lin = cap_stamp_lin;
    c->stamp_nl  = NULL;
    c->update    = cap_update;
    c->u.cap     = (Cap){n1,n2,C,dt,0,0,0};
}
void add_ind(int n1,int n2,float L,float dt) {
    Component *c = &comps[ncomps++];
    c->type      = IND_T;
    c->stamp_lin = ind_stamp_lin;
    c->stamp_nl  = NULL;
    c->update    = ind_update;
    c->u.ind     = (Ind){n1,n2,L,dt,0,0};
}
void add_diode(int n1,int n2,float Is,float Vt) {
    Component *c = &comps[ncomps++];
    c->type      = DIO_T;
    c->stamp_lin = NULL;
    c->stamp_nl  = dio_stamp_nl;
    c->update    = dio_update;
    c->u.dio     = (Diode){n1,n2,Is,Vt,1.0f,0,0};
}

// — Single update call —
// — the single update_all(t) call —
void update_all(float t) {
    // 1) stamp all linear parts once
    clear_system();
    for (int i = 0; i < ncomps; i++) {
        if (comps[i].stamp_lin) {
            comps[i].stamp_lin(&comps[i], G, Ivec, t);
        }
    }
    //printf("Linear components stamped\n");
    //print_matrix(G, Ivec, nnodes);

    // 2) Newton loop for nonlinear parts
    float G_cpy[MAT_SIZE][MAT_SIZE];
    float Ivec_cpy[MAT_SIZE];
    memcpy(G_cpy, G, sizeof G);
    memcpy(Ivec_cpy, Ivec, sizeof Ivec);
    memcpy(v_prev, v, sizeof v);
    for (int iter = 0; iter < MAX_NR_ITER; iter++) {

        //printf("Update all\n");

        // re‐stamp *only* the diode linearization
        for (int i = 0; i < ncomps; i++) {
            if (comps[i].stamp_nl)
                comps[i].stamp_nl(&comps[i], G, Ivec);
        }


        solve_system(nnodes);
        //print_matrix(G, Ivec, nnodes);


        // compute max nonlinear residue across all diodes
        float max_res = 0.0f;
        for (int i = 0; i < ncomps; i++) {
            if (comps[i].type == DIO_T) {

                Diode *d = &comps[i].u.dio;
                // new diode voltage
                float Vd = v[d->n1] - v[d->n2];
                // true nonlinear current
                float I_nl = d->Is * (expf(Vd/d->Vt) - 1.0f);
                // linearized current = Gd*Vd + Ieq
                float I_lin_approx = d->Geq * Vd + d->Ieq;
                // residual = mismatch
                float res = fabsf(I_nl - I_lin_approx);
                if (res > max_res) max_res = res;
            }
        }

        //printf("iter %d: max_res=%.6g\n", iter, max_res);
        for (int i = 0; i < ncomps; i++) {
            if (comps[i].update && comps[i].type == DIO_T) {
                comps[i].update(&comps[i]); // update diode only
            }
        }

        // prepare next iter
        memcpy(G, G_cpy, sizeof G);
        memcpy(Ivec, Ivec_cpy, sizeof Ivec);
        memcpy(v_prev, v, sizeof v);


        if (max_res < NR_TOL) {
            // nonlinear devices have converged
            break;
        }
    }

    // 3) update histories for C, L, D
    for (int i = 0; i < ncomps; i++)
        if (comps[i].update)
            comps[i].update(&comps[i]); 
    
}

void print_components(void) {
    for (int i = 0; i < ncomps; i++) {
        switch (comps[i].type) {
            case VSRC_T: printf("Vsrc %d: %d %.6g\n", i, comps[i].u.vsrc.n1, comps[i].u.vsrc.n2); break;
            case ISRC_T: printf("Isrc %d: %d %.6g\n", i, comps[i].u.isrc.n1, comps[i].u.isrc.n2); break;
            case RES_T: printf("Res  %d: %d %d %.6g\n", i, comps[i].u.res.n1, comps[i].u.res.n2, comps[i].u.res.R); break;
            case CAP_T: printf("Cap  %d: %d %d %.6g\n", i, comps[i].u.cap.n1, comps[i].u.cap.n2, comps[i].u.cap.C); break;
            case IND_T: printf("Ind  %d: %d %d %.6g\n", i, comps[i].u.ind.n1, comps[i].u.ind.n2, comps[i].u.ind.L); break;
            case DIO_T: printf("Dio  %d: %d %d %.6g\n", i, comps[i].u.dio.n1, comps[i].u.dio.n2, comps[i].u.dio.Is); break;
        }
    }
}

// — Example step function —
float step5(float t) { return t >= 1e-4f ? 5.0f : 0.0f; }
float uni5(float t) { return 0.1f; }
float sin5(float t) { return 5.0f * sinf(2.0f * M_PI * 1000.0f * t); }

int main(void) {
    // node indices: -1=GND, 0,1,2...
    /*
    add_vsrc(0, -1, 2, step5);
    add_res(0, 1, 10.0f);
    add_ind(1, 3,  1e-3f, 5e-6f);
    add_cap(3, -1, 1e-6f, 5e-6f);
    nnodes = 4;*/

    /* simple diode tester
    add_isrc(0, -1, uni5);
    add_res(0, -1, 100.0f);
    add_res(0, 1, 10000.0f);
    add_diode(1, -1, 1e-15f, 0.025875f);
    nnodes = 2;
    */

    /* simple diode-cap tester*/
    add_vsrc(0, -1, 1, sin5);
    add_res(0, 2, 1.0f);
    add_diode(2, 3, 1e-15f, 0.025875f);
    add_cap(3, -1, 1e-6f, 5e-6f);
    nnodes = 4;
    print_components();

    memset(v, 0, sizeof v);

    for (int n = 0; n < 200; n++) {
        float t = n * 5e-6f;
        update_all(t);
        if (n % 10 == 0) {
            printf("t=%.6g  vin=%.6g  vc=%.6g \n",
                   t,
                   v[0], v[3]
            );
        }
    }
    return 0;
}
