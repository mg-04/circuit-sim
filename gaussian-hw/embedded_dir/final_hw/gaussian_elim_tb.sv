`timescale 1ns/ 1ns

module gaussian_elim_tb
	#(parameter 
	  MAT_SIZE = 15'd128,
	  MAT_N = 4
  	 )();
	logic CLOCK_50;

	logic start_in;
	logic reset;
	logic [7:0] n;
	logic done;
	logic success;
	logic singular;
	
	logic [14:0] address_in;
	logic [31:0] mem_data_in;
	logic mem_wren_in;
	logic [31:0] mem_result_out;
	
	logic [14:0] i;
	logic finished;

	always #10 CLOCK_50 = ~CLOCK_50;
	always #10 finished = finished == 1'b1 ? 1'b1 : done;

	gaussian_elim_compat_tb test(
		.clock(CLOCK_50),
		.start_in(start_in),
		.reset(reset),
		.n(n),
		.done(done),
		.success(success),
		.singular_out(singular),

		.address_in(address_in),
		.mem_data_in(mem_data_in),
		.mem_wren_in(mem_wren_in),
		.mem_result_out(mem_result_out));

	initial begin
		$display("Starting up!");
		CLOCK_50 = 1'b0;
		finished = 1'b0;
		reset = 1'b1;
		#100;
		reset = 1'b0;
		n = 8'd4;
		mem_wren_in = 1'b1;
		#20;
		
address_in = 15'd0;
mem_data_in = 32'b11000001010010001001111111011101; //  -12.54
#20;
address_in = 15'd1;
mem_data_in = 32'b01000010011000100101010110100011; //   56.58
#20;
address_in = 15'd2;
mem_data_in = 32'b00111111100100011011000000011000; //   1.138
#20;
address_in = 15'd3;
mem_data_in = 32'b11000010100011010010111000110101; //  -70.59
#20;
address_in = 15'd128;
mem_data_in = 32'b11000001001001010000011111101101; //  -10.31
#20;
address_in = 15'd129;
mem_data_in = 32'b01000010001101010100101110000110; //   45.32
#20;
address_in = 15'd130;
mem_data_in = 32'b11000010001011101101000101000110; //   -43.7
#20;
address_in = 15'd131;
mem_data_in = 32'b01000010011100101100011010010110; //   60.69
#20;
address_in = 15'd256;
mem_data_in = 32'b01000010101001011100011111110100; //   82.89
#20;
address_in = 15'd257;
mem_data_in = 32'b11000010011010110100011101110000; //  -58.82
#20;
address_in = 15'd258;
mem_data_in = 32'b01000001100000011111100110011100; //   16.25
#20;
address_in = 15'd259;
mem_data_in = 32'b01000010011101010110000100110000; //   61.34
#20;
address_in = 15'd384;
mem_data_in = 32'b01000001101111111110100100100110; //   23.99
#20;
address_in = 15'd385;
mem_data_in = 32'b11000001100111001100011000011000; //   -19.6
#20;
address_in = 15'd386;
mem_data_in = 32'b01000010000101110101111011101110; //   37.84
#20;
address_in = 15'd387;
mem_data_in = 32'b01000001101100110010000011111100; //   22.39
#20;
address_in = 15'd16384;
mem_data_in = 32'b11000010100100011000110001111100; //  -72.77
#20;
address_in = 15'd16385;
mem_data_in = 32'b01000010101000011110100100001111; //   80.96
#20;
address_in = 15'd16386;
mem_data_in = 32'b01000001010111110110111101101010; //   13.96
#20;
address_in = 15'd16387;
mem_data_in = 32'b11000010101111101011011111001101; //  -95.36
#20;
address_in = 15'd16512;
mem_data_in = 32'b00000000000000000000000000000000; //       0
#20;
address_in = 15'd16513;
mem_data_in = 32'b00000000000000000000000000000000; //       0
#20;
address_in = 15'd16514;
mem_data_in = 32'b00000000000000000000000000000000; //       0
#20;
address_in = 15'd16515;
mem_data_in = 32'b00000000000000000000000000000000; //       0
#20;
		mem_wren_in = 1'b0;
		start_in = 1'b1;
		#20;
		start_in = 1'b0;
		#1000000;
		if(finished == 1'b1) begin
			$display("Done in 1000000ns");
			for(i = 15'b0; i < {7'b0,n}; i = i + 1) begin
				address_in = 129 * 128 + i;
				#60;
				$display("%h: %f, hex: %h",address_in,mem_result_out,mem_result_out);
				#20;
			end
			
		end
		else begin
			$display("Not done in 1000000ns");
		end
		$finish;
	end
endmodule
