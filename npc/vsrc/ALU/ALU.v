module ALU(ALUctr, A, B, Less, Zero, ALUout);
    input [3:0] ALUctr;

    input [31:0] A;
    input [31:0] B;

    output reg [0:0] Less;
    output reg [0:0] Zero;
    output reg [31:0] ALUout;


    wire [0:0] AorL; // 0 is A
    wire [0:0] LorR; // 0 is L
    wire [0:0] UorS; // 1 is U, 0 is S
    wire [0:0] SuborAdd; // 1 is sub...

    // -=-=-=-=-=-=-=--=-=-=-=-==-==-=
    wire [31:0] adder;
    wire [31:0] shift;
    wire [31:0] slt;
    wire [31:0] b; assign b = B;
    wire [31:0] XOR;
    // wire [31:0] shift;// the same
    wire [31:0] OR;
    wire [31:0] AND;


    always @(*) begin
        case(ALUctr[2:0])
            3'd0 : ALUout = adder;
            3'd1 : ALUout = shift;
            3'd2 : ALUout = slt;
            3'd3 : ALUout = b;
            3'd4 : ALUout = XOR;
            3'd5 : ALUout = shift;
            3'd6 : ALUout = OR;
            3'd7 : ALUout = AND;
            default:;
        endcase
    end

    ALU_Control my_alu_ctr(
        .ALUctr(ALUctr),
        .AorL(AorL),
        .LorR(LorR),
        .UorS(UorS),
        .SuborAdd(SuborAdd)
    );

    Adder_Less my_adder_less(
        .A(A),
        .B(B),
        .Cin(SuborAdd),
        .UorS(UorS),

        .adder(adder),
        .Less(Less),
        .Zero(Zero)
    );

    Ballel_Shifter my_shifter(
        .Din(A),
        .Shamt(B[4:0]),
        .AorL(AorL),
        .LorR(LorR),

        .shift(shift)
    );

    Slt my_slt(
        .Less(Less),

        .slt(slt)
    );

    Xor my_xor(
        .A(A),
        .B(B),

        .XOR(XOR)
    );
    Or my_or(
        .A(A),
        .B(B),

        .OR(OR)
    );
    And my_and(
        .A(A),
        .B(B),

        .AND(AND)
    );




endmodule
