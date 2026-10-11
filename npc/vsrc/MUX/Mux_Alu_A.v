`include "contr_signal.svh"
module Mux_Alu_A(ALUAsrc, pc, rs1, ALU_A);
    input [0:0]  ALUAsrc;
    input [31:0] pc;
    input [31:0] rs1;

    output reg [31:0]ALU_A;

    always_comb begin
        case(ALUAsrc)
            `RS1: ALU_A = rs1;
            `PC : ALU_A = pc;
        endcase

    end

endmodule
