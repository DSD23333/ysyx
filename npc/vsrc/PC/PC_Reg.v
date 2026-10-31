module PC_Reg(
    input             clk,
    input             rst,
    input      [31:0] Addr_rst,
    input      [31:0] NextPC,
    output reg [31:0] PC
);

    always @(posedge clk) begin
        if(rst) begin
            PC <= Addr_rst;
        end
        else begin
            PC <= NextPC;
        end
    end

endmodule
