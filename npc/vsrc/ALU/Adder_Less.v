// if A less B
module Adder_Less (A, B, Cin, UorS, adder, Less, Zero);
    input [31:0] A;
    input [31:0] B;
    input [0:0]  Cin;
    input [0:0] UorS;

    output [31:0]  adder; assign adder = Result;
    output reg [0:0] Less;
    output [0:0] Zero;

    reg [0:0]  Carry;
    reg [0:0]  Zero;
    reg [0:0]  Overflow;
    reg [31:0] Result;

    Add_Sub_32 add_sub (
       .A(A),
       .B(B),
       .Cin(Cin),
       .Result(Result),
       .Carry(Carry),
       .Zero(Zero),
       .Overflow(Overflow)
    );

    always @(*) begin
        case(UorS)
            1'b0: Less = Overflow ^ Result[31]; // S
            1'b1: Less = Cin ^ Carry; // U
            default:;
        endcase
    end

endmodule

