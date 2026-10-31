module Adder(
    input [31:0] A,
    input [31:0] B,
    input [0:0]  AddorSub,
    input [0:0]  SorU,

    output reg [31:0] Result,
    output reg [0 :0] Less,
    output reg [0 :0] Zero
);

	wire [0:0] Cin;
	assign Cin = AddorSub;

    wire [31:0] B_xor;
    assign B_xor = B ^ {32{Cin}};


    reg [0:0]  Carry;
    reg [0:0]  Overflow;

	// adder logic
    always_comb  begin
        {Carry, Result} = A + B_xor + {31'd0, Cin};
        Zero = ~(|Result);
        Overflow = (A[31] ^ B[31] ^ Cin) ? 1'b0 : (Result[31] ^ A[31]);
    end

	// less logic
    always_comb begin
        case(SorU)
            1'b0: Less = Overflow ^ Result[31];
            1'b1: Less = Cin ^ Carry;
            default:;
        endcase
    end

endmodule
