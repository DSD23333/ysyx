module Slt(Less, slt);
    input [0:0] Less;
    output [31:0] slt;

    assign slt = {31'b0, Less};

endmodule
