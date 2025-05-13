`timescale 1ns/ 1ns

module test_div_tb();
	logic CLOCK_50;
	
	logic [31:0] div_a;
	logic [31:0] div_b;
	logic div_en;
	logic reset;	
	logic [31:0] div_result;
	
	test_div td(.clock(CLOCK_50),
		.div_a(div_a),
		.div_b(div_b),
		.div_en(div_en),
		.reset(reset),
		.div_result(div_result));

	always #10 CLOCK_50 = ~CLOCK_50;

	initial begin
		CLOCK_50 = 1'b1;
		reset = 1'b1;
		#20;
		reset = 1'b0;
		div_a = 32'h40f00000; //7.5
		div_b = 32'h40200000; //2.5;
		div_en = 1'b1;
		//#60;
		//div_en = 1'b0;
		//#240;
		#60;
		div_en = 1'b0;
		#40;
		$display("Output: %f",div_result);
		$finish;
	end
endmodule

