module Imm_Gen(inst, ExtOP, imm);
    input [31:7] inst;
    input [2:0] ExtOP;

    output reg [31:0] imm;

    wire [31:0]immI = {{20{inst[31]}}, inst[31:20]};
    wire [31:0]immU = {inst[31:12], 12'b0};
    wire [31:0]immS = {{20{inst[31]}}, inst[31:25], inst[11:7]};
    wire [31:0]immB = {{20{inst[31]}}, inst[7], inst[30:25], inst[11:8], 1'b0};
    wire [31:0]immJ = {{12{inst[31]}}, inst[19:12], inst[20], inst[30:21], 1'b0};

    always_comb begin
        case(ExtOP)
            3'b000: imm = immI;
            3'b001: imm = immU;
            3'b010: imm = immS;
            3'b011: imm = immB;
            3'b100: imm = immJ;
            default:imm = 0;
        endcase
    end



endmodule
