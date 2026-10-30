module Mux_BusW(
    input [31:0] Alu_res,
    input [31:0] ram_data,
    input [31:0] csr_data,
    input [1:0]  DatatoReg,

    output reg [31:0] busW
);


	always_comb begin
		busW = 0;
		case (DatatoReg)
			2'd0: busW = Alu_res;
			2'd1: busW = ram_data;
			2'd2: busW = csr_data;
			default:;
		endcase
	end

endmodule
