module ALU(
    input [3 : 0] ALUctr,
    input [31: 0] A,
    input [31: 0] B,

    output reg [0 : 0] Less,
    output reg [0 : 0] Zero,
    output reg [31: 0] Result
);
	// decoder output
    wire [0:0] AorL;     // 0 is A
    wire [0:0] LorR;     // 0 is L
    wire [0:0] SorU;     // 0 is S
    wire [0:0] AddorSub; // 0 is Add


    ALU_Decoder i_ALU_Decoder(
        .ALUctr(ALUctr),

        .AorL(AorL),
        .LorR(LorR),
        .SorU(SorU),
        .AddorSub(AddorSub)
    );

	// sub module output
    wire [31:0] adder;
    wire [31:0] shift;

    Adder i_Adder(
        .A(A),
        .B(B),
        .AddorSub(AddorSub),
        .SorU(SorU),

        .Result(adder),
        .Less(Less),
        .Zero(Zero)
    );

    Ballel_Shifter i_Ballel_Shifter(
        .Din(A),
        .Shamt(B[4:0]),
        .AorL(AorL),
        .LorR(LorR),

        .shift(shift)
    );

	// the res MUX which use the low bits of ctr to decide the basic type
	// the hi bits is for sub module to choose more subtype of operation
    always @(*) begin
        case(ALUctr[2:0])
            3'd0 : Result = adder;
            3'd1 : Result = shift;  // left
            3'd2 : Result = {31'b0, Less};
            3'd3 : Result = B;
            3'd4 : Result = A ^ B;
            3'd5 : Result = shift;  // right
            3'd6 : Result = A | B;
            3'd7 : Result = A & B;
            default:;
        endcase
    end

endmodule
