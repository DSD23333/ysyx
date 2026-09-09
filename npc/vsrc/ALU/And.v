// 32 bits AND
module And (A, B, AND);
    input [31:0] A;
    input [31:0] B;

    output reg [31:0] AND;

    always @(*) begin

        AND = A & B;

    end

endmodule
