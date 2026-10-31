`include "contr_signal.svh"
module ALU_Decoder(
    input [3:0] ALUctr,

    output reg [0:0] AorL,    // 0 is A
    output reg [0:0] LorR,    // 0 is L
    output reg [0:0] SorU,    // 0 is S
    output reg [0:0] AddorSub // 0 is add
);

    always_comb begin
		AorL     = 0;
		LorR     = 0;
		SorU     = 0;
		AddorSub = 0;
        case(ALUctr)
            `ADD: AddorSub = 0;
            `SUB: AddorSub = 1;

            `SHIFT_L: LorR     = 0;

            `LESS_S: begin AddorSub = 1; SorU = 0; end
            `LESS_U: begin AddorSub = 1; SorU = 1; end

            // 4'b?011:; // B
            // 4'b?100:; // XOR

            `LOGIC_R: begin AorL = 1; LorR = 1; end
            `ARITH_R: begin AorL = 0; LorR = 1; end

            // 4'b?110:; // OR
            // 4'b?111:; // AND

            default:;
        endcase
    end

endmodule
