module Mux_BusW(Alu_res, ram_data, DatatoReg, busW);

    input [31:0] Alu_res;
    input [31:0] ram_data;
    input [0:0]  DatatoReg;

    output [31:0] busW;

    assign busW = DatatoReg ? ram_data : Alu_res;

endmodule
