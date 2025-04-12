/* circuit.h */
#ifndef CIRCUIT_H
#define CIRCUIT_H

#include <stdio.h>
#include <math.h>

#define MAT_SIZE     20    // maximum number of nodes
#define MAX_COMPS    100   // maximum number of components
#define MAX_NR_ITER  50
#define NR_TOL       1e-6f

// — Global nodal matrix and RHS —
extern float G[MAT_SIZE][MAT_SIZE];
extern float Ivec[MAT_SIZE];
extern float G_lin[MAT_SIZE][MAT_SIZE];
extern float I_lin[MAT_SIZE];
extern float v[MAT_SIZE], v_prev[MAT_SIZE];

// — Component data types —
typedef struct { int n1, n2, ni; float (*voltage)(float); } VSrc;
typedef struct { int n1, n2; float (*current)(float); } ISrc;
typedef struct { int n1, n2; float R; } Res;
typedef struct { int n1, n2; float C, dt, i_prev, v_prev, Ieq; } Cap;
typedef struct { int n1, n2; float L, dt, i_prev, v_prev; } Ind;
typedef struct { int n1, n2; float Is, Vt, v_prev, Geq, Ieq; } Diode;

typedef enum { VSRC_T, ISRC_T, RES_T, CAP_T, IND_T, DIO_T } DevType;
typedef struct Component {
    DevType type;
    void (*stamp_lin)(struct Component*, float[][MAT_SIZE], float[], float);
    void (*stamp_nl) (struct Component*, float[][MAT_SIZE], float[]);
    void (*update)   (struct Component*);
    union {
        VSrc   vsrc;
        ISrc   isrc;
        Res    res;
        Cap    cap;
        Ind    ind;
        Diode  dio;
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

void cap_stamp_lin(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void cap_update(Component *c);

void ind_stamp_lin(Component *c, float Gm[][MAT_SIZE], float I[], float t);
void ind_update(Component *c);

void dio_stamp_nl(Component *c, float Gm[][MAT_SIZE], float I[]);
void dio_update(Component *c);

void print_matrix(float m[][MAT_SIZE], float I[MAT_SIZE], int n);

// registration & top‑level
void add_vsrc(int n1, int n2, int ni, float (*volt)(float));
void add_isrc(int n1, int n2, float (*curr)(float));
void add_res (int n1, int n2, float R);
void add_cap (int n1, int n2, float C, float dt);
void add_ind (int n1, int n2, float L, float dt);
void add_diode(int n1, int n2, float Is, float Vt);

void update_all(float t);
void print_components(void);

// example stimulus
float step5(float t);

#endif // CIRCUIT_H
