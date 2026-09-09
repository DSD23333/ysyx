module Branch_Cond(Branch, Zero, Less, PCAsrc, PCBsrc);

    input [2:0] Branch;
    input [0:0] Zero;
    input [0:0] Less;

    output reg [0:0] PCAsrc;
    output reg [0:0] PCBsrc;

    always_comb begin
        case(Branch)
            3'b000:begin
                PCAsrc = 0;
                PCBsrc = 0;
            end
            3'b001: begin
                PCAsrc = 1;
                PCBsrc = 0;
            end
            3'b010: begin
                    PCAsrc = 1;
                    PCBsrc = 1;
            end
            3'b100: begin
                if(Zero == 0) begin
                    PCAsrc = 0;
                    PCBsrc = 0;
                end
                else begin
                    PCAsrc = 1;
                    PCBsrc = 0;
                end
            end
            3'b101: begin
                if(Zero == 0) begin
                    PCAsrc = 1;
                    PCBsrc = 0;
                end
                else begin
                    PCAsrc = 0;
                    PCBsrc = 0;
                end
            end
            3'b110: begin
                if(Less == 0) begin
                    PCAsrc = 0;
                    PCBsrc = 0;
                end
                else begin
                    PCAsrc = 1;
                    PCBsrc = 0;
                end
            end
            3'b111: begin
                if(Less == 0) begin
                    PCAsrc = 1;
                    PCBsrc = 0;
                end
                else begin
                    PCAsrc = 0;
                    PCBsrc = 0;
                end
            end

            default:begin
                PCAsrc = 0;
                PCBsrc = 0;
            end
        endcase
    end

endmodule
