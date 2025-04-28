#include <backsub.h>

//start = 128

void backsub_init(backsub_t *st, int n){
    st->start = n;
    st->backsub_done = 0;
    st->backsub_error = 0;
    st->i = n - 1;
    st->j = n;
    st->sum = 0.0f;
}

void backsub_tick(backsub_t *st){
    int n = st->start;
    if(!st->backsub_done){
        if (st->j > st->i) {
            st->sum = read_float(get_G(st->i, n));
            st->j = st->i + 1;
        }
        else if (st->j < n) {
            float a_ij = read_float(get_G(st->i, st->j));
            float v_j = read_v(st->j);

            st->sum -= a_ij * v_j;
            st->j++;
        }
        else {
            float diag = read_float(get_G(st->i, st->i));
            if (fabsf(diag) < 1e-12f) {
                st->backsub_error = 1;
            } else {
                write_v(st->i, st->sum / diag);
            }
        }
        st->i--;
        if (st->i < 0) {
            st->backsub_done = 1;
        } else {
            st->j = n;
        }
    }
}

