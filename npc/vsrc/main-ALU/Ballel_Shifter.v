// 32 bits barrel shifter
module Ballel_Shifter (
    Din, shift, AorL, LorR, Shamt);

    input [31:0] Din;
    input [4:0] Shamt;
    input [0:0] AorL;
    input [0:0] LorR;
    wire [1:0] mode; assign mode = {AorL, LorR};

    output reg [31:0]shift;

    wire [31:0]w12;
    wire [31:0]w24;
    wire [31:0]w48;
    wire [31:0]w8_16;

    sub_shifter #(1) s1(
        .din(Din),
        .dout(w12),
        .en(Shamt[0]),
        .mode(mode)
    );
    sub_shifter #(2) s2(
        .din(w12),
        .dout(w24),
        .en(Shamt[1]),
        .mode(mode)
    );
    sub_shifter #(4) s4(
        .din(w24),
        .dout(w48),
        .en(Shamt[2]),
        .mode(mode)
    );
    sub_shifter #(8) s8(
        .din(w48),
        .dout(w8_16),
        .en(Shamt[3]),
        .mode(mode)
    );
    sub_shifter #(16) s16(
        .din(w8_16),
        .dout(shift),
        .en(Shamt[4]),
        .mode(mode)
    );


endmodule


