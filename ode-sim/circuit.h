/* circuit.h */
#ifndef CIRCUIT_H
#define CIRCUIT_H

#include <stdio.h>
#include <math.h>

#define MAT_SIZE     20    // maximum number of nodes
#define MAX_COMPS    100   // maximum number of components
#define MAX_NR_ITER  20
#define NR_TOL       1e-6f
#define DV_MAX          100.0f

// — Global nodal matrix and RHS —
extern float G[MAT_SIZE][MAT_SIZE];
extern float Ivec[MAT_SIZE];
extern float G_lin[MAT_SIZE][MAT_SIZE];
extern float I_lin[MAT_SIZE];
extern float v[MAT_SIZE], v_prev[MAT_SIZE];

// — Component data types —
// sources
typedef struct { int n1, n2, ni; float (*voltage)(float); } VSrc;
typedef struct { int n1, n2; float (*current)(float); } ISrc;
// dependent sources
typedef struct { int n1, n2, np, nn, ni; float A; } Vcvs;
typedef struct { int n1, n2, np, nn; float A; } Vccs;
typedef struct { int n1, n2, np, nn, ni; float A; } Ccvs;
typedef struct { int n1, n2, np, nn; float A; } Cccs;

// linear components
typedef struct { int n1, n2; float R; } Res;
// time-varying components
typedef struct { int n1, n2; float C, dt, i_prev, v_prev, Ieq; } Cap;
typedef struct { int n1, n2; float L, dt, i_prev, v_prev; } Ind;

// nonlinear components
typedef struct { int n1, n2; float Is, Vt, v_prev, Geq, Ieq; } Diode;
typedef struct { int ng, nd, ns; float beta, Vt, lambda, vgs_prev, vds_prev, Ids_prev; } Nmos;
typedef struct { int ng, nd, ns; float beta, Vt, lambda, vsg_prev, vsd_prev, Isd_prev; } Pmos;

typedef enum { STA_T, LIN_T, NL_T } DevType;
typedef struct Component {
    DevType type;
    void (*stamp_lin)(struct Component*, float[][MAT_SIZE], float[], float);
    void (*stamp_nl) (struct Component*, float[][MAT_SIZE], float[]);
    float (*residue) (struct Component*);
    void (*update)   (struct Component*);
    union {
        VSrc   vsrc;
        ISrc   isrc;
        Vcvs   vcvs;
        Vccs   vccs;
        Ccvs   ccvs;
        Cccs   cccs;
        Res    res;
        Cap    cap;
        Ind    ind;
        Diode  dio;
        Nmos   nmos;
        Pmos   pmos;
    } u;
} Component;

// component registry
extern Component comps[MAX_COMPS];
extern int       ncomps;

// core solver & stamping routines
void clear_system(void);
void solve_system(int n);

void res_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void vsrc_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void isrc_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void vcvs_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void vccs_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void ccvs_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void cccs_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t);

void cap_stamp_lin(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void cap_update(Component *c);

void ind_stamp_lin(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void ind_update(Component *c);

void dio_stamp_nl(Component *c, float Gm[][MAT_SIZE], float I[]);
void dio_update(Component *c);
void dio_residue(Component *c);

void nmos_stamp_nl(Component *c, float Gm[][MAT_SIZE], float I[]);
void nmos_update(Component *c);
void nmos_residue(Component *c);

void pmos_stamp_nl(Component *c, float Gm[][MAT_SIZE], float I[]);
void pmos_update(Component *c);
void pmos_residue(Component *c);

void print_matrix(float m[][MAT_SIZE], float I[MAT_SIZE], int n);

// registration & top‑level
void add_vsrc(int n1, int n2, int ni, float (*volt)(float));
void add_isrc(int n1, int n2, float (*curr)(float));
void add_vcvs(int n1, int n2, int np, int nn, int ni, float A);
void add_vccs(int n1, int n2, int np, int nn, float A);
void add_ccvs(int n1, int n2, int np, int nn, int ni, float A);
void add_cccs(int n1, int n2, int np, int nn, float A);

void add_res (int n1, int n2, float R);
void add_cap (int n1, int n2, float C, float dt);
void add_ind (int n1, int n2, float L, float dt);
void add_diode(int n1, int n2, float Is, float Vt);
void add_nmos(int ng, int nd, int ns, float beta, float Vt, float lambda);
void add_pmos(int ng, int nd, int ns, float beta, float Vt, float lambda);

void update_all(float t);
void print_components(void);


#endif // CIRCUIT_H
