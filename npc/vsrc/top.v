


module top(
  input clk,
  input rst,
  input [7:0] sw,
  output [15:0] ledr
);
    
    wire led = sw[0] ^ sw[1];

  assign ledr = {{15'b0} , led};
endmodule
