// vector.c
#include "vector.h"

// static storage
static float v_data[MAX_N];

void write_v(int idx, float val) {
    v_data[idx] = val;
}

float read_v(int idx) {
    return v_data[idx];
}
