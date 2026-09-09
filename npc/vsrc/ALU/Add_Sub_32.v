// 32 bits 2's comp add & sub
module Add_Sub_32 (A, B, Cin, Carry, Zero, Overflow, Result);
    input [31:0] A;
    input [31:0] B;
    input [0:0]  Cin; // 0: ADD, 1: SUB

    output reg [31:0] Result;
    output reg [0:0]  Carry;
    output reg [0:0]  Zero;
    output reg [0:0]  Overflow;

    wire [31:0] B_xor;

    assign B_xor = B ^ {32{Cin}};

    always @(*) begin
        {Carry, Result} = A + B_xor + Cin;

        Zero = ~(|Result);

        Overflow = (A[31] ^ B[31] ^ Cin) ? 1'b0 : (Result[31] ^ A[31]);
    end

endmodule
