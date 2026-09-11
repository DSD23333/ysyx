module Ram (
    input             clk,
    input             WrEn,
    input      [2:0]  MemOP,
    input      [31:0] Addr,
    input      [31:0] DataIn,
    output reg [31:0] DataOut
);


    wire [7:0]to_cpp_MemOp = {5'b0, MemOP};

    always @(posedge clk) begin
        ram_write(WrEn, to_cpp_MemOp, DataIn, Addr);
    end

    always @(*)begin
        DataOut = ram_read(to_cpp_MemOp, Addr);
    end

endmodule


// DPI here
import "DPI-C" function int unsigned ram_read (input byte to_cpp_MemOP, input int unsigned Addr);
import "DPI-C" function void ram_write (input bit WrEn,input byte to_cpp_MemOP, input int unsigned DataIn, input int unsigned Addr);
