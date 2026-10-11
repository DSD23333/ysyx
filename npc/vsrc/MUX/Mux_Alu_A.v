module Mux_Alu_A(ALUAsrc, pc, rs1, ALU_A);
    input [0:0]  ALUAsrc;
    input [31:0] pc;
    input [31:0] rs1;

    output reg [31:0]ALU_A;

    always_comb begin
        case(ALUAsrc)
            1'b0: ALU_A = rs1;
            1'b1: ALU_A = pc;
        endcase

    end

endmodule
