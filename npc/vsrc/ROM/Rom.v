// DPI here
import "DPI-C" function int unsigned inst_read (input int unsigned Addr);

module Rom(
    input             rst,
    input      [31:0] Addr_rst,
    input      [31:0] PC,
    output reg [31:0] inst
);

    always @(*) begin
        if(rst) begin
            inst = inst_read(Addr_rst);
        end
        else begin
            inst = inst_read(PC);
        end
    end

endmodule


