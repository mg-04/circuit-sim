// pivot.h
#pragma once

#include "math.h"

typedef enum {
    PF_INIT,
    PF_READ_DIAG,
    PF_SCAN_CHECK,
    PF_READ_VAL,
    PF_EVALUATE,
    PF_DONE
  } pf_state_t;
  
  typedef struct {
      int         n;            // matrix size
      int         k;            // pivot column
      int         pivot;        
      int         pivot_done;   
      int         pivot_error;  
      int         row;          // current row index
      pf_state_t  state;        
      float       max_val;      // running maximum
      float       val_buf;      // buffer for the last read
  } pivot_finder_t;
  
  void pivot_finder_init(pivot_finder_t *st, int n_rows, int k_col);
  void pivot_finder_tick(pivot_finder_t *st);
