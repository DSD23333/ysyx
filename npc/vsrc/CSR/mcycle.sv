module mcycle (
    input  logic        clk,
    input  logic        reset,
    output logic [63:0] mcycle
);

    always_ff @(posedge clk) begin
        if (!reset) begin
            mcycle <= mcycle + 1'b1;
        end else begin
            mcycle <= 64'd0;
        end
    end

endmodule
