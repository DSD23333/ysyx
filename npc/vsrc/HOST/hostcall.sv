`include "contr_signal.svh"

import "DPI-C" function void host_ebreak(
    input int unsigned pc
);

module hostcall (
	input clk,
	input [31: 0] pc,
	input [3 : 0] trap
);

	always_ff @(posedge clk) begin
		if(trap == `EBREAK_INT) begin
			host_ebreak(pc);
		end
	end

endmodule

