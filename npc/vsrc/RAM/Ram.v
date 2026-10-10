module Ram (
    input             clk,
    input             WrEn,
    input      [2:0]  MemOP,
    input      [31:0] Addr,
    input      [31:0] DataIn,
    output reg [31:0] DataOut
);


    wire [7:0]to_cpp_MemOp = {5'b0, MemOP};
	reg [31:0] tmp;

    always @(posedge clk) begin
        ram_write(WrEn, to_cpp_MemOp, DataIn, Addr);
    end




    always @(*)begin
		tmp     = 0;
		DataOut = 0;
		case(MemOP)
			3'b000: begin // lb
				tmp = DPI_paddr_read(Addr, 1);
				DataOut = {{24{tmp[7]}}, tmp[7:0]};
			end
			3'b001: begin // lh
				tmp = DPI_paddr_read(Addr, 2);
				DataOut = {{16{tmp[15]}}, tmp[15:0]};
			end
			3'b010: begin // lw
				tmp = DPI_paddr_read(Addr, 4);
				DataOut = tmp;
			end
			3'b100: begin // lbu
				tmp = DPI_paddr_read(Addr, 1);
				DataOut = {24'd0, tmp[7:0]};
			end
			3'b101: begin // lhu
				tmp = DPI_paddr_read(Addr, 2);
				DataOut = {16'd0, tmp[15:0]};
			end

			default: DataOut = 0;
		endcase
    end

endmodule


// DPI here
import "DPI-C" function int unsigned DPI_paddr_read (input int unsigned Addr, input int len);
import "DPI-C" function void ram_write (input bit WrEn,input byte to_cpp_MemOP, input int unsigned DataIn, input int unsigned Addr);
