module Reg_file (
    input clk,
    input rst, // for reset stage

    input      [4:0]  Ra,
    input      [4:0]  Rb,
    input      [4:0]  Rw,

    input      [31:0] busW,
    input             RegWr,

    output reg [31:0] busA,
    output reg [31:0] busB,
    output reg [31:0] registers [31:0],

	input debug_clk,
	input debug_reg_en,
	input [31: 0] debug_reg_idx,
	input [31: 0] debug_reg
);

    integer i;

    always @(posedge clk or debug_clk) begin

        if(rst && clk && !debug_clk) begin
            for (i = 0; i <= 31; i++) begin
                registers[i] <= 0;
            end
        end

        else if (clk && !debug_clk && RegWr && (Rw != 5'd0)) begin
            registers[Rw] <= busW;
        end
		
		else if (debug_clk && debug_reg_en && !clk && (debug_reg_idx != 0)) begin
			registers[debug_reg_idx] <= debug_reg;
		end

    end

    always @(*) begin
        if (Ra == 5'd0)
            busA = 32'd0;
        else
            busA = registers[Ra];
    end

    always @(*) begin
        if (Rb == 5'd0)
            busB = 32'd0;
        else
            busB = registers[Rb];
    end

endmodule

