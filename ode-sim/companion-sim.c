#include "circuit.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>


// — Global nodal matrix and RHS —
float G[MAT_SIZE][MAT_SIZE];
float Ivec[MAT_SIZE];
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

/*
 * Voltage‐Controlled Voltage Source (VCVS):
 *    v(n1)-v(n2) = gain * (v(np)-v(nn))
 * adds one extra current‐unknown at index ni.
 */
void vcvs_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    Vcvs *s = &c->u.vcvs;
    int n1   = s->n1,
        n2   = s->n2,
        np   = s->np,
        nn   = s->nn,
        ni   = s->ni;
    float mu = s->A;

    /* KCL at n1: +i_ni */
    if (n1) Gm[n1][ni] +=  1.0f;
    /* KCL at n2: –i_ni */
    if (n2) Gm[n2][ni] += -1.0f;

    /* KVL‐like row (the extra eqn):
     *   v(n1) - v(n2) - mu*(v(np)-v(nn)) = 0
     */
    /* v(n1) coeff */
    if (n1) Gm[ni][n1] +=  1.0f;
    /* v(n2) coeff */
    if (n2) Gm[ni][n2] += -1.0f;
    /* v(np) coeff */
    if (np) Gm[ni][np] += -mu;
    /* v(nn) coeff */
    if (nn) Gm[ni][nn] +=  mu;

    /* no direct RHS contribution for a pure dependent source */
}

/*
 * Voltage‐Controlled Current Source (VCCS):
 *    i = gm * (v(np)-v(nn))
 * injects between n1 → n2.
 */
void vccs_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    Vccs *s = &c->u.vccs;
    int   n1 = s->n1,
          n2 = s->n2,
          np = s->np,
          nn = s->nn;
    float gm = s->A;

    /* Current injection: +i at n1, -i at n2, with
     * i = gm*(v(np)-v(nn))
     * so we add into Gm (since i depends on node voltages)
     */
    if (n1 && np) Gm[n1][np] +=  -gm;
    if (n1 && nn) Gm[n1][nn] += gm;
    if (n2 && np) Gm[n2][np] += gm;
    if (n2 && nn) Gm[n2][nn] +=  -gm;
}

/*
 * Current‐Controlled Voltage Source (CCVS):
 *    v(n1)-v(n2) = gain * I_ctrl
 * adds one extra current‐unknown at index ni.
 */
void ccvs_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    Ccvs *s = &c->u.ccvs;
    int   n1    = s->n1,
          n2    = s->n2,
          ic    = s->n2,   /* index of controlling current */
          ni    = s->ni;   /* index of this source’s current */
    float gain  = s->A;

    /* KCL at n1: +i_ni */
    if (n1) Gm[n1][ni] +=  1.0f;
    /* KCL at n2: –i_ni */
    if (n2) Gm[n2][ni] += -1.0f;

    /* KVL‐like row:
     *   v(n1) - v(n2) - gain*I_ctrl = 0
     */
    if (n1) Gm[ni][n1] +=  1.0f;
    if (n2) Gm[ni][n2] += -1.0f;
    /* dependence on the controlling current */
    Gm[ni][ic]      += -gain;
}

/*
 * Current‐Controlled Current Source (CCCS):
 *    i = gain * I_ctrl
 * injects between n1 → n2.
 */
void cccs_stamp(Component *c, float Gm[][MAT_SIZE], float I[], float t) {
    Cccs *s = &c->u.cccs;
    int   n1   = s->n1,
          n2   = s->n2,
          ic   = s->n2;    /* index of controlling current */
    float gain = s->A;

    /* injection: +gain*I_ctrl at n1, -gain*I_ctrl at n2 */
    Gm[n1][ic] +=  gain;
    Gm[n2][ic] += -gain;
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

// — NMOS nonlinear companion stamp —
void nmos_stamp_nl(Component *c, float Gm[][MAT_SIZE], float I[]) {
    Nmos *m = &c->u.nmos;
    int ng = m->ng, nd = m->nd, ns = m->ns;
    float beta = m->beta, VT = m->Vt;

    // 1) Read last iteration's voltages
    float Vgs = m->vgs_prev;
    float Vds = m->vds_prev;

    // 2) Compute Ids and small‑signal gains g_d = ∂Ids/∂Vds, g_g = ∂Ids/∂Vgs
    float Ids, g_d, g_g;
    if (Vgs <= VT) {
        // cutoff
        Ids = 1e-8f * Vds; // small cutoff current
        g_d = 1e-8f;
        g_g = 0.0f;
    }
    else {
        float Vov = Vgs - m->Vt;
        if (Vds < Vov) {
            // triode
            Ids = m->beta*(Vds*Vov - 0.5f*Vds*Vds);
            g_d       = m->beta*(Vov - Vds);
            g_g       = m->beta*Vds;
        } else {
            // saturation w/ λ
            Ids = 0.5f*m->beta*Vov*Vov*(1 + m->lambda*Vds);
            g_d       = 0.5f*m->beta*Vov*Vov*m->lambda;
            g_g       = m->beta*Vov*(1 + m->lambda*Vds);
        }
    }
    // 3) Companion current source offset:
    //    Ieq = Ids_prev - g_d*Vds_prev - g_g*Vgs_prev
    float Ieq = Ids - g_d * Vds - g_g * Vgs;

    // 4) Stamp the “resistor” part g_d between drain↔source
    if (nd != -1) {
        Gm[nd][nd] +=  g_d;
        if (ns != -1) Gm[nd][ns] -=  g_d;
    }
    if (ns != -1) {
        Gm[ns][ns] +=  g_d;
        if (nd != -1) Gm[ns][nd] -=  g_d;
    }

    // 5) Stamp the transconductance g_g as a controlled source:
    //    current g_g*(Vg−Vs) flowing from drain→source
    if (ng != -1) {
        // injection at drain: −g_g·Vg + g_g·Vs
        if (nd != -1) {
            Gm[nd][ng] += g_g;
            if (ns != -1) Gm[nd][ns] +=  -g_g;
        }
        // injection at source: +g_g·Vg − g_g·Vs
        if (ns != -1) {
            Gm[ns][ng] +=  -g_g;
            Gm[ns][ns] += +g_g;
        }
    }

    // 6) Stamp the Ieq current source (from drain→source)
    if (nd != -1) I[nd] -= Ieq;
    if (ns != -1) I[ns] += Ieq;
    printf("nmos_stamp_nl: vds=%.6g vgs=%.6g Ids=%.6g, g_g=%.6g g_d=%.6g Ieq=%.6g\n", m->vds_prev, m->vgs_prev,  Ids, g_g, g_d, Ieq);
}

// — NMOS update: grab the new operating point voltages —
void nmos_update(Component *c) {
    Nmos *m = &c->u.nmos;
    // 1) read the raw node voltages
    float vg = (m->ng != -1 ? v[m->ng] : 0.0f);
    float vd = (m->nd != -1 ? v[m->nd] : 0.0f);
    float vs = (m->ns != -1 ? v[m->ns] : 0.0f);

    float new_vgs = vg - vs;
    float new_vds = vd - vs;

    // 2) clamp each delta
    float dgs = new_vgs - m->vgs_prev;
    if      (dgs >  DV_MAX) new_vgs = m->vgs_prev + DV_MAX;
    else if (dgs < -DV_MAX) new_vgs = m->vgs_prev - DV_MAX;

    float dds = new_vds - m->vds_prev;
    if      (dds >  DV_MAX) new_vds = m->vds_prev + DV_MAX;
    else if (dds < -DV_MAX) new_vds = m->vds_prev - DV_MAX;

    // 3) store the clamped values
    m->vgs_prev = new_vgs;
    m->vds_prev = new_vds;

    printf("nmos_update (clamped): vgs=%.6g  vds=%.6g\n",
           m->vgs_prev, m->vds_prev);
}

// — PMOS nonlinear companion stamp —
void pmos_stamp_nl(Component *c, float Gm[][MAT_SIZE], float I[]) {
    Pmos *m = &c->u.pmos;
    int ng = m->ng, nd = m->nd, ns = m->ns;
    float beta = m->beta, VT = m->Vt, lambda = m->lambda;

    // 1) get last‐step Vsg, Vsd
    float Vsg = m->vsg_prev;
    float Vsd = m->vsd_prev;

    // 2) piecewise Ids, small‐signal gains
    float Ids, g_d, g_g;
    if (Vsg <= VT) {
        // cutoff
        Ids = 1e-8f * Vsd; // small cutoff current
        g_d = 1e-8f;
        g_g = 0.0f;
    } else {
        float Vov = Vsg - VT;
        if (Vsd < Vov) {
            // triode
            Ids = beta * (Vsd*Vov - 0.5f*Vsd*Vsd);
            g_d = beta * (Vov - Vsd);
            g_g = beta * Vsd;
        } else {
            // saturation w/ λ
            Ids = 0.5f * beta * Vov*Vov * (1 + lambda*Vsd);
            g_d = 0.5f * beta * Vov*Vov * lambda;
            g_g = beta * Vov * (1 + lambda*Vsd);
        }
    }

    // 3) companion current offset: Ieq = Ids - g_d*Vsd - g_g*Vsg
    float Ieq = Ids - g_d*Vsd - g_g*Vsg;

    // 4) stamp g_d resistor between D↔S
    if (nd != -1) {
        Gm[nd][nd] +=  g_d;
        if (ns != -1) Gm[nd][ns] -=  g_d;
    }
    if (ns != -1) {
        Gm[ns][ns] +=  g_d;
        if (nd != -1) Gm[ns][nd] -=  g_d;
    }

    // 5) stamp transconductance g_g*(Vsg) as a ctrl source from S→D
    //    (i = g_g*(Vs - Vg), flows source→drain)
    if (ng != -1) {
        // injection at drain: +i = +(-g_g*Vg + g_g*Vs)
        if (nd != -1) {
            Gm[nd][ng] += g_g;
            if (ns != -1) Gm[nd][ns] +=  -g_g;
        }
        // injection at source: -i = +(g_g*Vg - g_g*Vs)
        if (ns != -1) {
            Gm[ns][ng] +=  -g_g;
            Gm[ns][ns] += +g_g;
        }
    }

    // 6) stamp Ieq current source from S→D:
    //    +Ieq at drain, -Ieq at source
    if (nd != -1) I[nd] += Ieq;
    if (ns != -1) I[ns] -= Ieq;

    printf("pmos_stamp_nl: Vsd=%.6g Vsg=%.6g Ids=%.6g, g_g=%.6g g_d=%.6g Ieq=%.6g\n",
           Vsd, Vsg, Ids, g_g, g_d, Ieq);
}

// — PMOS update: read new voltages, step‑limit, store Vsg/Vsd —
void pmos_update(Component *c) {
    Pmos *m = &c->u.pmos;
    float vg = (m->ng != -1 ? v[m->ng] : 0.0f);
    float vd = (m->nd != -1 ? v[m->nd] : 0.0f);
    float vs = (m->ns != -1 ? v[m->ns] : 0.0f);

    // raw new source‐gate and source‐drain voltages
    float new_vsg = vs - vg;
    float new_vsd = vs - vd;

    // clamp each to ±DV_MAX
    float dsg = new_vsg - m->vsg_prev;
    if      (dsg >  DV_MAX) new_vsg = m->vsg_prev + DV_MAX;
    else if (dsg < -DV_MAX) new_vsg = m->vsg_prev - DV_MAX;

    float dsd = new_vsd - m->vsd_prev;
    if      (dsd >  DV_MAX) new_vsd = m->vsd_prev + DV_MAX;
    else if (dsd < -DV_MAX) new_vsd = m->vsd_prev - DV_MAX;

    // store for next residue()
    m->vsg_prev = new_vsg;
    m->vsd_prev = new_vsd;

    printf("pmos_update (clamped): Vsg=%.6g  Vsd=%.6g\n",
           m->vsg_prev, m->vsd_prev);
}


// — Component registration —
void add_vsrc(int n1,int n2, int ni, float (*volt)(float)) {
    // ni for an internal node for an extra row in the equation.
    Component *c = &comps[ncomps++];
    c->type      = LIN_T;
    c->stamp_lin = vsrc_stamp;
    c->stamp_nl  = NULL;
    c->update    = NULL;
    c->u.vsrc     = (VSrc){n1,n2, ni, volt};
}
void add_isrc(int n1,int n2, float (*curr)(float)) {
    Component *c = &comps[ncomps++];
    c->type      = LIN_T;
    c->stamp_lin = isrc_stamp;
    c->stamp_nl  = NULL;
    c->update    = NULL;
    c->u.isrc     = (ISrc){n1,n2, curr};
}
void add_vcvs(int n1,int n2, int np, int nn, int ni, float A) {
    Component *c = &comps[ncomps++];
    c->type      = STA_T;
    c->stamp_lin = vcvs_stamp;
    c->stamp_nl  = NULL;
    c->update    = NULL;
    c->u.vcvs    = (Vcvs){n1,n2, np, nn, ni, A};
}
void add_vccs(int n1,int n2, int np, int nn, float A) {
    Component *c = &comps[ncomps++];
    c->type      = STA_T;
    c->stamp_lin = vccs_stamp;
    c->stamp_nl  = NULL;
    c->update    = NULL;
    c->u.vccs     = (Vccs){n1,n2, np, nn, A};
}
void add_res(int n1,int n2, float R) {
    Component *c = &comps[ncomps++];
    c->type      = STA_T;
    c->stamp_lin = res_stamp;
    c->stamp_nl  = NULL;
    c->update    = NULL;
    c->u.res     = (Res){n1,n2,R};
}
void add_cap(int n1,int n2,float C,float dt) {
    Component *c = &comps[ncomps++];
    c->type      = LIN_T;
    c->stamp_lin = cap_stamp_lin;
    c->stamp_nl  = NULL;
    c->update    = cap_update;
    c->u.cap     = (Cap){n1,n2,C,dt,0,0,0};
}
void add_ind(int n1,int n2,float L,float dt) {
    Component *c = &comps[ncomps++];
    c->type      = LIN_T;
    c->stamp_lin = ind_stamp_lin;
    c->stamp_nl  = NULL;
    c->update    = ind_update;
    c->u.ind     = (Ind){n1,n2,L,dt,0,0};
}
void add_diode(int n1,int n2,float Is,float Vt) {
    Component *c = &comps[ncomps++];
    c->type      = NL_T;
    c->stamp_lin = NULL;
    c->stamp_nl  = dio_stamp_nl;
    c->update    = dio_update;
    c->u.dio     = (Diode){n1,n2,Is,Vt,1.0f,0,0};
}
void add_nmos(int ng,int nd, int ns, float beta, float Vt, float lambda) {
    // Linear: beta * [(Vgs-Vt) * Vds - Vds^2 / 2]
    // Saturation: 0.5 beta * (Vgs-Vt)^2
    Component *c = &comps[ncomps++];
    c->type      = NL_T;
    c->stamp_lin = NULL;
    c->stamp_nl  = nmos_stamp_nl;
    c->update    = nmos_update;
    c->u.nmos     = (Nmos){ng,nd,ns,beta,Vt, lambda, 0.01f, 0.01f};
}
void add_pmos(int ng,int nd, int ns, float beta, float Vt, float lambda) {
    // everything's negative
    Component *c = &comps[ncomps++];
    c->type      = NL_T;
    c->stamp_lin = NULL;
    c->stamp_nl  = pmos_stamp_nl; // same as NMOS
    c->update    = pmos_update;   // same as NMOS
    c->u.pmos     = (Pmos){ng,nd,ns,beta,Vt, lambda, 0.01f, 0.01f};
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
        print_matrix(G, Ivec, nnodes);
        solve_system(nnodes);

        // 3.4 compute dv, check for convergence
        float maxdv = 0.0f;
        for (int n = 0; n < nnodes; n++) {
            float dv = fabsf(v[n] - prev_v[n]);
            if (dv > maxdv) maxdv = dv;
        }
        printf("iter %d: max_res=%.6g\n", iter, maxdv);
        if (maxdv < NR_TOL) {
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
        print_vector(v, nnodes);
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
    // open the CSV file
    FILE *fp = fopen("results.csv", "w");
    if (!fp) {
        perror("fopen");
        return 1;
    }
    // write a header line
    fprintf(fp, "time,vin,vout\n");
    // node indices: -1=GND, 0,1,2...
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
    

    /* simple diode-cap tester*/
    /*
    add_vsrc(0, -1, 1, sin5);
    add_res(0, 2, 1.0f);
    add_diode(2, 3, 1e-15f, 0.025875f);
    add_cap(3, -1, 1e-6f, 5e-6f);
    nnodes = 4;*/
    
    // diode voltage doubler
    /*
    add_vsrc(0, -1, 1, sin5);
    add_res(0, 2, 1.0f);
    add_cap(2, 3, 1e-6f, 5e-6f);
    add_diode(-1, 3, 1e-15f, 0.025875f);
    add_diode(3, 4, 1e-15f, 0.025875f);
    add_cap(4, -1, 1e-6f, 5e-6f);
    nnodes = 5; */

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
    add_vsrc(0, -1, 4, dc5);    // g
    add_vsrc(1, -1, 3, dc5);    // dd
    add_nmos(0, 2, -1, 0.02f, 1.5f, 0.000); // ng=0, nd=4, ns=-1
    add_pmos(0, 2, 1, 0.02f, 1.5f, 0.000); // ng=0, nd=5, ns=-1
    //add_res(2, -1, 1e10f);
    nnodes = 5;
    memset(v, 0, sizeof v); 

    for (int n = 0; n < 1; n++) {
        float t = n * 5e-6f;
        update_all(t);
        if (n % 1 == 0) {
            // write one line of CSV
            printf("%.6g,%.6g,%.6g\n",
                    t,
                    v[2],   // vin at node 1
                    comps[2].u.nmos.Ids_prev    // vout at node 4
            );
        }
    }
    return 0;
}
