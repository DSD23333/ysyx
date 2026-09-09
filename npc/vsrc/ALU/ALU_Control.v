module ALU_Control(ALUctr, AorL, LorR, UorS, SuborAdd);
    input [3:0] ALUctr;

    output reg [0:0] AorL; // 0 is A
    output reg [0:0] LorR; // 0 is L

    output reg [0:0] UorS; // 1 is U, 0 is S
    output reg [0:0] SuborAdd; // 1 is sub...

    // latch is OK here :)
    // B XOR AND OR do nothing really
    always_latch @(*) begin
        casez(ALUctr)
            4'b0000: SuborAdd = 0;
            4'b1000: SuborAdd = 1;

            // note L = 0, R = 1
            4'b?001: LorR     = 0;

            4'b0010:begin
                SuborAdd = 1;
                UorS     = 0;
            end
            4'b1010: begin
                SuborAdd = 1;
                UorS     = 1;
            end

            // 4'b?011:; // B
            // 4'b?100:; // XOR

            4'b0101: begin
                AorL = 1;
                LorR = 1;
            end
            4'b1101: begin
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
