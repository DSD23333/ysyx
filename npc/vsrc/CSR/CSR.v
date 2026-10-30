module CSR (
	input clk,
	input reset,
	input [11:0] addr, // read also write target
	input CsrWr,
	input [31: 0] data,

	output reg [31:0] csr
);


reg [63: 0] mcycle;

reg [31: 0] mstatus;
reg [31: 0] mepc   ;
reg [31: 0] mcause ;
reg [31: 0] mtvec  ;


// read
always_comb begin
	csr = 0;
	case (addr)
		12'hB00: csr = mcycle[31: 0];
		12'hB80: csr = mcycle[63:32];
		12'hF11: csr = 32'h79737978   ; // vendorid
		12'hF12: csr = 32'd26080252   ; // archid
		12'h300: csr = mstatus        ;
		12'h341: csr = mepc           ;
		12'h342: csr = mcause         ;
		12'h305: csr = mtvec          ;
		default:;
	endcase
end

// write
always_ff @(posedge clk) begin
	// FIXME: add more reset for csr
	if(reset) begin
		mcycle <= 0;
		mstatus<= 32'h1800;
	end else begin
		mcycle <= mcycle + 64'd1;
	end

	if(CsrWr) begin
		case (addr) 
			12'h300: mstatus <= data;
			12'h341: mepc    <= data;
			12'h342: mcause  <= data;
			12'h305: mtvec   <= data;
			default:;
		endcase
	end
end


endmodule
