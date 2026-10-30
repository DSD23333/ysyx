`include "contr_signal.svh"
module ALU_Control(
    input [3:0] ALUctr,

    output reg [0:0] AorL,    // 0 is A
    output reg [0:0] LorR,    // 0 is L

    output reg [0:0] UorS,    // 1 is U, 0 is S
    output reg [0:0] SuborAdd // 1 is sub...
);

    always @(*) begin
		AorL     = 0;
		LorR     = 0;
		UorS     = 0;
		SuborAdd = 0;
        case(ALUctr)
            `ADD: SuborAdd = 0;
            `SUB: SuborAdd = 1;

            // note L = 0, R = 1
            `SHIFT_L: LorR     = 0;

            `LESS_S:begin
                SuborAdd = 1;
                UorS     = 0;
            end
            `LESS_U: begin
                SuborAdd = 1;
                UorS     = 1;
            end

            // 4'b?011:; // B
            // 4'b?100:; // XOR

            `LOGIC_R: begin
                AorL = 1;
                LorR = 1;
            end
            `ARITH_R: begin
                AorL = 0;
                LorR = 1;
            end

            // 4'b?110:; // OR
            // 4'b?111:; // AND

            default begin
                SuborAdd = 0;
                LorR = 0;
                UorS = 0;
                AorL = 0;
            end
        endcase
    end

endmodule
