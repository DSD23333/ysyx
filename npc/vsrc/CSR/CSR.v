module CSR (
	input clk,
	input reset,
	input [11:0] addr,

	output reg [31:0] csr
);


wire [63:0] w_mcycle;

mcycle i_mcycle(
	.clk   (clk),
	.reset (reset),
	.mcycle(w_mcycle)
);

always_comb begin
	csr = 0;
	case (addr)
		12'hB00: csr = w_mcycle[31: 0];
		12'hB80: csr = w_mcycle[63:32];
		default:;
	endcase
end


endmodule
