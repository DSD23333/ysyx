module PC(clk, rst,Addr_rst, NextPC, PC);
    input clk;
    input rst;
    input [31:0] Addr_rst;
    input [31:0] NextPC; // gen by outside module

    output reg [31:0] PC;

    always @(negedge clk) begin
        if(rst) begin
            PC <= Addr_rst;
        end
        else begin
            PC <= NextPC;
        end
    end

endmodule
