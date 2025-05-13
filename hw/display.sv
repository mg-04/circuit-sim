module display (
    input logic        CLOCK_50,
    output logic [6:0] HEX0, HEX1, HEX2, HEX3, HEX4, HEX5
);

    logic [31:0] value = 0;

    // we only read from memory
    memory memory(
        .address(0),
        .data(0),
        .write_enable(0), 
        .clock(CLOCK_50)
        .q(value)
    );

    hex7seg hex5(.a(value[23:20]), .y(HEX5));
    hex7seg hex4(.a(value[19:16]), .y(HEX4));
    hex7seg hex3(.a(value[15:12]), .y(HEX3));
    hex7seg hex2(.a(value[11:8]), .y(HEX2));
    hex7seg hex1(.a(value[7:4]), .y(HEX1));
    hex7seg hex0(.a(value[3:0]), .y(HEX0));   
    
    
endmodule