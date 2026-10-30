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

wire [31: 0] w_mvendorid;
mvendorid i_mvendorid (
	.mvendorid(w_mvendorid)
);

wire [31: 0] w_marchid;
marchid i_marchid (
	.marchid(w_marchid)
);



always_comb begin
	csr = 0;
	case (addr)
		12'hB00: csr = w_mcycle[31: 0];
		12'hB80: csr = w_mcycle[63:32];
		12'hF11: csr = w_mvendorid    ;
		12'hF12: csr = w_marchid      ;
		default:;
	endcase
end


endmodule
