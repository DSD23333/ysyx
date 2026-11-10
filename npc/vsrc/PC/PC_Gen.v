`include "contr_signal.svh"
module PC_Gen(
    input [0:0]  PCAsrc,
    input [0:0]  PCBsrc,

	// Ascr
	input [31:0] imm,

	// Bscr
    input [31:0] rs1,
    input [31:0] PC,

	// we consider csr as high level jump target when ecall int happen
	input [3 : 0] trap,
	input [31: 0] mtvec,
	input [31: 0] mepc ,

    output reg [31:0] NextPC
);

always_comb begin
	case (trap)
		`EBREAK_INT: NextPC = PC;
		`ECALL_INT : NextPC = mtvec;
		`MRET_INT  : NextPC = mepc;
		default:     NextPC = (PCAsrc ? imm : 32'd4) + (PCBsrc ? rs1 : PC);
	endcase
end




endmodule

