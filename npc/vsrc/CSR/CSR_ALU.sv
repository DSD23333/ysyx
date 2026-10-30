`include "contr_signal.svh"
module CSR_ALU(
	input  [3 : 0] CSR_ALUctr,

	input  [31: 0] A,
	input  [31: 0] B,
	output reg [31: 0] result
);


always_comb begin
	result = A;
	case (CSR_ALUctr)
		`CSR_ALU_A:  result = A;
		`CSR_ALU_OR: result = A | B;
		default:;
	endcase
end

endmodule
