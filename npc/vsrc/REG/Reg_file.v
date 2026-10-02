// RV32I reg file
module Reg_file (
    input clk,
    input rst, // optional

    input      [4:0]  Ra,
    input      [4:0]  Rb,
    input      [4:0]  Rw,

    input      [31:0] busW,
    input             RegWr,

    output reg [31:0] busA,
    output reg [31:0] busB,
    output reg [31:0] registers [31:0]
);

    integer i;

    always @(posedge clk) begin
        if(rst) begin
            for (i = 0; i <= 31; i++) begin
                registers[i] <= 0;
            end
        end
        else if (RegWr && (Rw != 5'd0)) begin
            registers[Rw] <= busW;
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

