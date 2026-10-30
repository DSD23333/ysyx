// note: SHAMT can be : 1 2 4 8 16
module sub_shifter #(SHAMT = 1)(
    din, dout, en, mode);

    input [31:0] din;
    output reg [31:0]dout;
    input en;
    input [1:0] mode;

    always @(*) begin
        if(!en)begin
            dout = din;
        end
        else begin
            case(mode)
                2'b00: begin
                    dout = {din[31-SHAMT:0], {SHAMT{1'b0}}};
                end
                2'b01: begin
                    // debug: SHAMT * din[31] -> {SHAMT{din[31]}}
                    dout = {{SHAMT{din[31]}}, din[31:SHAMT]};
                end
                2'b10: begin
                    dout = {din[31-SHAMT:0], {SHAMT{1'b0}}};
                end
                2'b11: begin
                    dout = {{SHAMT{1'b0}}, din[31:SHAMT]};
                end

                default: dout = din;
            endcase
        end
    end

endmodule


