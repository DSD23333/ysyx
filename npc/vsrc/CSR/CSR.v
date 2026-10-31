`include "contr_signal.svh"
module CSR (
	input clk,
	input reset,
	input [11:0] addr, // read also write target
	input CsrWr,
	input [31: 0] data,

	input [3 : 0] trap,
	input [31: 0] trap_cause,
	input [31: 0] trap_pc,

	output reg [31: 0] csr,
	output wire[31: 0] w_mtvec,
	output wire[31: 0] w_mepc
);


reg [63: 0] mcycle;

reg [31: 0] mstatus;
reg [31: 0] mepc   ;
reg [31: 0] mcause ;
reg [31: 0] mtvec  ;

assign w_mtvec = mtvec;
assign w_mepc  = mepc;

// read
always_comb begin
    case (addr)
        `CSR_ADDR_MCYCLE:    csr = mcycle[31:0];
        `CSR_ADDR_MCYCLEH:   csr = mcycle[63:32];
        `CSR_ADDR_MVENDORID: csr = 32'h79737978;
        `CSR_ADDR_MARCHID:   csr = 32'd26080252;
        `CSR_ADDR_MSTATUS:   csr = mstatus;
        `CSR_ADDR_MEPC:      csr = mepc;
        `CSR_ADDR_MCAUSE:    csr = mcause;
        `CSR_ADDR_MTVEC:     csr = mtvec;
        default:             csr = 32'h0;
    endcase
end

// write
always_ff @(posedge clk) begin
	// NOTE: reset
	if(reset) begin
		mcycle <= 0;
		mstatus<= 32'h1800;
	end else begin
		mcycle <= mcycle + 64'd1;
	end

	// NOTE: normal csr logic
	if(CsrWr) begin
		case (addr) 
			`CSR_ADDR_MSTATUS: mstatus <= data;
			`CSR_ADDR_MEPC:    mepc    <= data;
			`CSR_ADDR_MCAUSE:  mcause  <= data;
			`CSR_ADDR_MTVEC:   mtvec   <= data;
			default:;
		endcase
	end

	// NOTE: trap logic
	case (trap)
		`ECALL_INT: begin mstatus <= trap_cause; mepc <= trap_pc; end
		default:;
	endcase

end

endmodule
