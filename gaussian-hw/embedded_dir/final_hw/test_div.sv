module test_div
	#(parameter
    	  DIV_LATENCY = 11)
    (input clock,

    input [31:0] div_a,
    input [31:0] div_b,
    input div_en,

    input reset,
    output [31:0] div_result);

    fp_sub div_u(
	    .clk(clock),
		 .areset(reset),
		 .en(div_en),
		 .a(div_a),
		 .b(div_b),
		 .q(div_result));
	 endmodule	 

