#pragma once
#include <stdio.h>

// each test must define this:
void setup(void);
void print_header(FILE *f);     // write CSV header line
void print_row(FILE *f);        // write one line of data each timestep