#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAT_SIZE 8
#define MAT_SHIFT 3
#define FLOAT_SHIFT 2
#define OFFSET 0
#define EPSILON 1e-6f


//extern char* offset;

void *get_G(int i, int j);
void *get_I(int i);
void *get_v(int i);
float read_float(void *addr);
void write_float(void *addr, float val);
