`include "contr_signal.svh"
module Imm_Gen(inst, ExtOP, imm);
    input [31:7] inst;
    input [2:0]  ExtOP;

    output reg [31:0] imm;

    wire [31:0]immI = {{20{inst[31]}}, inst[31:20]};
    wire [31:0]immU = {inst[31:12], 12'b0};
    wire [31:0]immS = {{20{inst[31]}}, inst[31:25], inst[11:7]};
    wire [31:0]immB = {{20{inst[31]}}, inst[7], inst[30:25], inst[11:8], 1'b0};
    wire [31:0]immJ = {{12{inst[31]}}, inst[19:12], inst[20], inst[30:21], 1'b0};

    always_comb begin
        case(ExtOP)
            `immI : imm = immI;
            `immU : imm = immU;
            `immS : imm = immS;
            `immB : imm = immB;
            `immJ : imm = immJ;
            default:imm = 0;
        endcase
    end

endmodule
