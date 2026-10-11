`include "contr_signal.svh"
module Mux_Alu_B(ALUBsrc, rs2, imm, ALU_B);
    input [1:0]  ALUBsrc;
    input [31:0] rs2;
    input [31:0] imm;

    output reg [31:0] ALU_B;

    always_comb begin
        case(ALUBsrc)
            `RS2 : ALU_B = rs2;
            `IMM : ALU_B = imm;
            `FOUR: ALU_B = 32'd4; //NOTE: for rd = PC + 4
            default: ALU_B = 0;
        endcase

    end

endmodule
