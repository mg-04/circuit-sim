`timescale 1ns/ 1ns

module gaussian_elim_tb
	#(parameter 
	  MAT_SIZE = 15'd128,
	  MAT_N = 5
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
		n = 8'd2;
		mem_wren_in = 1'b1;
		#20;
		
address_in = 15'd0;
mem_data_in = 32'b01000010110001111101000001110001; //   99.91
#20;
address_in = 15'd1;
mem_data_in = 32'b11000010011101000101110110100011; //  -61.09
#20;
address_in = 15'd2;
mem_data_in = 32'b01000010000100001010100101010000; //   36.17
#20;
address_in = 15'd3;
mem_data_in = 32'b01000001111110000101110010000100; //   31.05
#20;
address_in = 15'd4;
mem_data_in = 32'b11000001101111100000100010010110; //  -23.75
#20;
address_in = 15'd128;
mem_data_in = 32'b11000010000100101010111011011100; //  -36.67
#20;
address_in = 15'd129;
mem_data_in = 32'b01000010100101010000110000010000; //   74.52
#20;
address_in = 15'd130;
mem_data_in = 32'b11000010101001010011001100110010; //   -82.6
#20;
address_in = 15'd131;
mem_data_in = 32'b11000010011010000100011010100000; //  -58.07
#20;
address_in = 15'd132;
mem_data_in = 32'b01000010000010110101001111101100; //   34.83
#20;
address_in = 15'd256;
mem_data_in = 32'b01000001101001011001000000111010; //    20.7
#20;
address_in = 15'd257;
mem_data_in = 32'b01000001111000000001100100010001; //   28.01
#20;
address_in = 15'd258;
mem_data_in = 32'b00111111110110010000101011100100; //   1.696
#20;
address_in = 15'd259;
mem_data_in = 32'b01000010110001010101000100100110; //   98.66
#20;
address_in = 15'd260;
mem_data_in = 32'b11000010001110110001010000011001; //  -46.77
#20;
address_in = 15'd384;
mem_data_in = 32'b11000010011001000111000111001110; //  -57.11
#20;
address_in = 15'd385;
mem_data_in = 32'b11000010100001011100010001110110; //  -66.88
#20;
address_in = 15'd386;
mem_data_in = 32'b01000010101010101101010010101111; //   85.42
#20;
address_in = 15'd387;
mem_data_in = 32'b11000001101110101010011011110010; //  -23.33
#20;
address_in = 15'd388;
mem_data_in = 32'b01000010100001100101100001111000; //   67.17
#20;
address_in = 15'd512;
mem_data_in = 32'b11000001110110000001100010001011; //  -27.01
#20;
address_in = 15'd513;
mem_data_in = 32'b01000001000110011100111110100010; //   9.613
#20;
address_in = 15'd514;
mem_data_in = 32'b11000001111110010001001110101111; //  -31.13
#20;
address_in = 15'd515;
mem_data_in = 32'b11000010100111101110100000100111; //  -79.45
#20;
address_in = 15'd516;
mem_data_in = 32'b01000001110100101000100110101000; //   26.32
#20;
address_in = 15'd16384;
mem_data_in = 32'b11000010101011010000011111100110; //  -86.52
#20;
address_in = 15'd16385;
mem_data_in = 32'b11000010100000011000111010010110; //  -64.78
#20;
address_in = 15'd16386;
mem_data_in = 32'b01000010100001111100010110110001; //   67.89
#20;
address_in = 15'd16387;
mem_data_in = 32'b11000010000110001010101001010000; //  -38.17
#20;
address_in = 15'd16388;
mem_data_in = 32'b11000010011101010100000101101110; //  -61.31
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
address_in = 15'd16516;
mem_data_in = 32'b00000000000000000000000000000000; //       0
#20;
		
		mem_wren_in = 1'b0;
		start_in = 1'b1; //keep start on for three cycles
		#60;
		start_in = 1'b0;
		#1000000;
		if(finished == 1'b1) begin
			$display("First Gaussian Computation done in 1000000ns");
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


		reset = 1'b1;
                #100;
                reset = 1'b0;

		n = 8'd2;
                mem_wren_in = 1'b1;
                #20;

address_in = 15'd0;
mem_data_in = 32'b01000010110001111101000001110001; //   99.91
#20;
address_in = 15'd1;
mem_data_in = 32'b11000010011101000101110110100011; //  -61.09
#20;
address_in = 15'd2;
mem_data_in = 32'b01000010000100001010100101010000; //   36.17
#20;
address_in = 15'd3;
mem_data_in = 32'b01000001111110000101110010000100; //   31.05
#20;
address_in = 15'd4;
mem_data_in = 32'b11000001101111100000100010010110; //  -23.75
#20;
address_in = 15'd128;
mem_data_in = 32'b11000010000100101010111011011100; //  -36.67
#20;
address_in = 15'd129;
mem_data_in = 32'b01000010100101010000110000010000; //   74.52
#20;
address_in = 15'd130;
mem_data_in = 32'b11000010101001010011001100110010; //   -82.6
#20;
address_in = 15'd131;
mem_data_in = 32'b11000010011010000100011010100000; //  -58.07
#20;
address_in = 15'd132;
mem_data_in = 32'b01000010000010110101001111101100; //   34.83
#20;
address_in = 15'd256;
mem_data_in = 32'b01000001101001011001000000111010; //    20.7
#20;
address_in = 15'd257;
mem_data_in = 32'b01000001111000000001100100010001; //   28.01
#20;
address_in = 15'd258;
mem_data_in = 32'b00111111110110010000101011100100; //   1.696
#20;
address_in = 15'd259;
mem_data_in = 32'b01000010110001010101000100100110; //   98.66
#20;
address_in = 15'd260;
mem_data_in = 32'b11000010001110110001010000011001; //  -46.77
#20;
address_in = 15'd384;
mem_data_in = 32'b11000010011001000111000111001110; //  -57.11
#20;
address_in = 15'd385;
mem_data_in = 32'b11000010100001011100010001110110; //  -66.88
#20;
address_in = 15'd386;
mem_data_in = 32'b01000010101010101101010010101111; //   85.42
#20;
address_in = 15'd387;
mem_data_in = 32'b11000001101110101010011011110010; //  -23.33
#20;
address_in = 15'd388;
mem_data_in = 32'b01000010100001100101100001111000; //   67.17
#20;
address_in = 15'd512;
mem_data_in = 32'b11000001110110000001100010001011; //  -27.01
#20;
address_in = 15'd513;
mem_data_in = 32'b01000001000110011100111110100010; //   9.613
#20;
address_in = 15'd514;
mem_data_in = 32'b11000001111110010001001110101111; //  -31.13
#20;
address_in = 15'd515;
mem_data_in = 32'b11000010100111101110100000100111; //  -79.45
#20;
address_in = 15'd516;
mem_data_in = 32'b01000001110100101000100110101000; //   26.32
#20;
address_in = 15'd16384;
mem_data_in = 32'b11000010101011010000011111100110; //  -86.52
#20;
address_in = 15'd16385;
mem_data_in = 32'b11000010100000011000111010010110; //  -64.78
#20;
address_in = 15'd16386;
mem_data_in = 32'b01000010100001111100010110110001; //   67.89
#20;
address_in = 15'd16387;
mem_data_in = 32'b11000010000110001010101001010000; //  -38.17
#20;
address_in = 15'd16388;
mem_data_in = 32'b11000010011101010100000101101110; //  -61.31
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
address_in = 15'd16516;
mem_data_in = 32'b00000000000000000000000000000000; //       0
#20;

                mem_wren_in = 1'b0;
                start_in = 1'b1; //keep start on for three cycles
                #60;
                start_in = 1'b0;
                #1000000;
                if(finished == 1'b1) begin
                        $display("Second Gaussian Computation done in 1000000ns");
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
