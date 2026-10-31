`include "contr_signal.svh"
module CSR_addr_MUX(
	input [3 : 0] CSR_addr_sel,
	input [11: 0] inst31_20,

	output reg [11: 0] CSR_addr
);
always_comb begin
	case (CSR_addr_sel)
		`CSR_ADDR_USE_INST: begin CSR_addr = inst31_20;           end
		`CSR_ADDR_USE_MEPC: begin CSR_addr = `CSR_ADDR_MEPC; end
		default: CSR_addr = inst31_20;
	endcase
end


endmodule
