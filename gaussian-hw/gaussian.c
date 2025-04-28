

int k;
int pivot;
int pivot_done = 0;
int pivot_error = 0;

void pivot_finder(int *k, int *pivot, int *pivot_done, int *pivot_error){
    int *i = malloc(4);

    *pivot = *k;
    *i = (*k)+1;






    *pivot_done = 1;
    return *pivot;
}


void swapper(int *pivot, int *swap_done){
    float temp;
}

void inner_elimination();

void back_substitution();

void solve_loop();

typedef struct {
    int       k;
    int       pivot;
    bool      pivot_done;
    bool      pivot_error;
    // … other regs …
  } pivot_finder_t;
  
  pivot_finder_t pivot_finder_state;
  
  // your “evaluate one cycle” function for pivot finder
  void pivot_finder_eval(pivot_finder_t *st) {
      // combinational logic: calculate next_pivot, next_done, next_error
      int next_pivot = st->k;
      bool next_done   = true;
      bool next_error  = false;
      // … any other combinational checks …
  
      // at the end of cycle we’ll update the registers
      st->pivot       = next_pivot;
      st->pivot_done  = next_done;
      st->pivot_error = next_error;
  }
  
  // similar eval functions for elimination, back-sub, …

  
  pivot_finder_t pf;
pivot_finder_init(&pf);    // N = number of unknowns

// ... when you’re ready to start finding pivot for column k:
pf.pivot_done = false;
pf.i          = 0;

// then each cycle:
while (!pf.pivot_done) {
    pivot_finder_tick(&pf, k);
    // you could also drive memory-mem requests here if G were off-chip
}



// at this point:
if (pf.pivot_error) {
    // handle singular-matrix error
} else {
    int pivot_row = pf.pivot;
    // proceed with row swap in your elimination block...
}
  int main(void) {
      // initialize all blocks’ state
      pivot_finder_state.k          = 0;
      pivot_finder_state.pivot      = 0;
      pivot_finder_state.pivot_done = false;
      pivot_finder_state.pivot_error= false;
      // … init others …
  
      for (int cycle = 0; cycle < MAX_CYCLES; cycle++) {
          // 1) drive any inputs or testbench stimuli here
          //    e.g. set pivot_finder_state.k = ...
  
          // 2) evaluate each block’s combinational logic
          pivot_finder_eval(&pivot_finder_state);
          elimination_step_eval(&elim_state);
          backsub_eval(&backsub_state);
          // … etc …
  
          // 3) optionally check for global “done” condition
          if (pivot_finder_state.pivot_done /* && … */)
              break;
      }
  
      // dump results or check correctness
      printf("pivot = %d, v[0] = %f\n",
             pivot_finder_state.pivot,
             backsub_state.v[0]);
      return 0;
  }

