module PC_Reg(
    input             clk,
    input             rst,
    input      [31:0] Addr_rst,
    input      [31:0] NextPC,
    output reg [31:0] PC,
	
	input debug_clk,
	input debug_pc_en,
	input [31: 0]debug_pc
);

    always @(posedge clk or posedge debug_clk) begin
        if(clk && rst) begin
            PC <= Addr_rst;
        end

		else if(debug_clk && debug_pc_en) begin
			PC <= debug_pc;
		end

        else if(clk && !debug_clk && !debug_pc_en)begin
            PC <= NextPC;
        end
    end

endmodule
