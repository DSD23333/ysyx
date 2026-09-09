// 32 bits OR
module Or (A, B, OR);
    input [31:0] A;
    input [31:0] B;

    output reg [31:0] OR;

    always @(*) begin

        OR = A | B;

    end

endmodule
