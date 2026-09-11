module Rom(rst, Addr_rst, PC, inst);
    input rst;
    input [31:0] Addr_rst;
    input [31:0] PC;

    output reg [31:0] inst;

    always @(*) begin
        if(rst) begin
            inst = rom_read(Addr_rst);
        end
        else begin
            inst = rom_read(PC);
        end
    end

endmodule

// DPI here
import "DPI-C" function int unsigned rom_read (input int unsigned addr);

