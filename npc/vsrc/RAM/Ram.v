`include "contr_signal.svh"
module Ram (
    input             clk,
    input             WrEn,
    input             ReEn,
    input      [2:0]  MemOP,
    input      [31:0] Addr,
    input      [31:0] DataIn,
    output reg [31:0] DataOut
);


	// NOTE: ram write
    always @(posedge clk) begin
		if(WrEn) begin
			case(MemOP)
				`len_B: begin // sb
					DPI_paddr_write(Addr, 1, DataIn);
				end
				`len_H: begin // sh
					DPI_paddr_write(Addr, 2, DataIn);
				end
				`len_W: begin // sw
					DPI_paddr_write(Addr, 4, DataIn);
				end
				default:;
			endcase
		end
    end


	// NOTE: ram read
	reg [31:0] tmp;
    always_comb begin
		tmp     = 0;
		DataOut = 0;
		if ( ReEn == `READ ) begin

			case(MemOP)
				`len_B: begin // lb
					tmp = DPI_paddr_read(Addr, 1);
					DataOut = {{24{tmp[7]}}, tmp[7:0]};
				end
				`len_H: begin // lh
					tmp = DPI_paddr_read(Addr, 2);
					DataOut = {{16{tmp[15]}}, tmp[15:0]};
				end
				`len_W: begin // lw
					tmp = DPI_paddr_read(Addr, 4);
					DataOut = tmp;
				end
				`len_BU: begin // lbu
					tmp = DPI_paddr_read(Addr, 1);
					DataOut = {24'd0, tmp[7:0]};
				end
				`len_HU: begin // lhu
					tmp = DPI_paddr_read(Addr, 2);
					DataOut = {16'd0, tmp[15:0]};
				end

				default: DataOut = 0;
			endcase

		end

    end // always_comb

endmodule


// DPI here
import "DPI-C" function int unsigned DPI_paddr_read (input int unsigned Addr, input int len);
import "DPI-C" function void DPI_paddr_write (input int unsigned Addr, input int len, input int unsigned data);
