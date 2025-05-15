`timescale 1ns/1ns

module gaussian_elim_tb;
  // match the DUT's parameters
  parameter MAT_SIZE = 15'd128,
            DIV_LATENCY = 11,
            SUB_LATENCY = 2,
            MUL_LATENCY = 2,
            MAT_SHIFT = 7,
            FLOAT_SHIFT = 2;

  // smaller N so we only use a 4×4
  localparam N = 4;

  logic clk, reset, start;
  logic [7:0] n = N;
  logic done, success, singular_out;

  // memory interface
  logic [14:0] addr;
  logic [31:0] din;
  logic        wren;
  logic [31:0] dout;

  // DUT instantiation
  gaussian_elim_compat_tb #(
    .MAT_SIZE(MAT_SIZE),
    .DIV_LATENCY(DIV_LATENCY),
    .SUB_LATENCY(SUB_LATENCY),
    .MUL_LATENCY(MUL_LATENCY),
    .MAT_SHIFT(MAT_SHIFT),
    .FLOAT_SHIFT(FLOAT_SHIFT)
  ) dut (
    .clock(clk),
    .start_in(start),
    .reset(reset),
    .n(n),
    .address_in(addr),
    .mem_data_in(din),
    .mem_wren_in(wren),
    .mem_result_out(dout),
    .done(done),
    .success(success),
    .singular_out(singular_out)
  );

  // clock gen
  always #5 clk = ~clk;

  // Test matrices in IEEE‑754 hex
  // invertible:
  // |  5  2  1  3 |
  // |  1  4  2  1 |
  // |  3  1  3  2 |
  // |  2  0  1  4 |
  logic [31:0] mat_good [0:N*N-1] = '{
    32'h40A00000, // 5
    32'h40000000, // 2
    32'h3F800000, // 1
    32'h40400000, // 3
    32'h3F800000, // 1
    32'h40800000, // 4
    32'h40000000, // 2
    32'h3F800000, // 1
    32'h40400000, // 3
    32'h3F800000, // 1
    32'h40400000, // 3
    32'h40000000, // 2
    32'h40000000, // 2
    32'h00000000, // 0
    32'h3F800000, // 1
    32'h40800000  // 4
  };

  // singular (make row0 == row1)
  logic [31:0] mat_bad [0:N*N-1] = mat_good;
  initial mat_bad[0 + 4*1] = mat_good[0 + 4*0]; // row1, col0 = row0,col0
  initial mat_bad[1 + 4*1] = mat_good[1 + 4*0];
  initial mat_bad[2 + 4*1] = mat_good[2 + 4*0];
  initial mat_bad[3 + 4*1] = mat_good[3 + 4*0];

  task load_matrix(input logic [31:0] data [0:15]);
    integer i;
    begin
      // write into memory one element per cycle
      for (i = 0; i < N*N; i++) begin
        @(posedge clk);
        addr  <= i;
        din   <= data[i];
        wren  <= 1'b1;
      end
      @(posedge clk);
      wren <= 1'b0;
    end
  endtask

  task run_case(input string name, input logic expect_success);
    begin
      // reset + init
      @(posedge clk);
      reset <= 1;
      start <= 0;
      @(posedge clk);
      reset <= 0;

      // load the matrix
      if (name == "GOOD") load_matrix(mat_good);
      else                load_matrix(mat_bad);

      // kick it off
      @(posedge clk);
      start <= 1;
      @(posedge clk);
      start <= 0;

      // wait for done
      wait (done == 1);
      #10; // hold for flags to settle

      $display("[%0s] done: success=%0b, singular=%0b (expected success=%0b)",
               name, success, singular_out, expect_success);

      if (success !== expect_success)
        $error("  >>> %s case FAILED <<<", name);
      else
        $display("  >>> %s case PASSED <<<", name);
      $display("");
    end
  endtask

  initial begin
    // init signals
    clk    = 0;
    reset  = 0;
    start  = 0;
    addr   = 0;
    din    = 0;
    wren   = 0;

    // Give a little time then run both cases
    #20;
    run_case("GOOD", 1'b1);
    run_case("BAD",  1'b0);

    $display("All tests complete.");
    $finish;
  end

endmodule

