module PC_Gen(PCAsrc, PCBsrc, imm, rs1, PC, NextPC);

    input [0:0] PCAsrc;
    input [0:0] PCBsrc;

    // input 32'd4
    input [31:0] imm;

    input [31:0] rs1;
    input [31:0] PC;

    output [31:0] NextPC;
    assign NextPC = (PCAsrc ? imm : 32'd4) + (PCBsrc ? rs1 : PC);


endmodule

