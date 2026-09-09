module Rom(clk, rst, Addr_rst, NextPC, inst);
    input clk;
    input rst;
    input [31:0] Addr_rst;
    input [31:0] NextPC;

    output reg [31:0] inst;

    reg [7:0] rom [262144];

    // little endian
    always @(negedge clk) begin
        if(rst) begin
            inst <= {rom[Addr_rst + 3], rom[Addr_rst + 2], rom[Addr_rst + 1], rom[Addr_rst]};
        end
        else begin
            inst <= {rom[NextPC + 3], rom[NextPC + 2], rom[NextPC + 1], rom[NextPC]};
        end
    end

    // initial begin
    //     $readmemh("mem/temp.mem",rom);
    // end

endmodule
