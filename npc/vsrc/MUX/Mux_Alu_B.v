module Mux_Alu_B(ALUBsrc, rs2, imm, ALU_B);
    input [1:0]  ALUBsrc;
    input [31:0] rs2;
    input [31:0] imm;

    output reg [31:0] ALU_B;

    always_comb begin
        case(ALUBsrc)
            2'b00: ALU_B = rs2;
            2'b01: ALU_B = imm;
            2'b10: ALU_B = 32'd4; //NOTE: for rd = PC + 4
            default: ALU_B = 0;
        endcase

    end

endmodule
