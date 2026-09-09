// 32 bits XOR
module Xor (A, B, XOR);
    input [31:0] A;
    input [31:0] B;

    output reg [31:0] XOR;

    always @(*) begin

        XOR = A ^ B;

    end

endmodule
