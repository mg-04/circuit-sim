#include "pivot.h"
#include "circuit.h"
#include <stdlib.h>

/* 128 by 128 for G, then stores I and v*/
#define MAT_SIZE 128
#define MAT_SHIFT 7
#define FLOAT_SHIFT 2
#define OFFSET 0
char *memory;

// Loop Gaussian.c


