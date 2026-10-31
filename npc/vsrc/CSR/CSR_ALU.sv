`include "contr_signal.svh"
module CSR_ALU(
	input  [3 : 0] CSR_ALUctr,

	input  [31: 0] rs1,
	input  [31: 0] csr,
	input  [31: 0] PC,
	output reg [31: 0] result
);


always_comb begin
	result = rs1;
	case (CSR_ALUctr)
		`CSR_ALU_A:  result = rs1;
		`CSR_ALU_OR: result = rs1 | csr;
		`CSR_ALU_PC: result = PC;
		default:;
	endcase
end

endmodule
