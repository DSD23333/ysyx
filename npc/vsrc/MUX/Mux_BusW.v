module Mux_BusW(Alu_res, ram_data, MemtoReg, busW);

    input [31:0] Alu_res;
    input [31:0] ram_data;
    input [0:0]  MemtoReg;

    output [31:0] busW;
    assign busW = MemtoReg ? ram_data : Alu_res;


endmodule
