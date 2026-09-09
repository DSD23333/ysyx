module Ram (
    input             clk,
    input             WrEn,
    input      [2:0]  MemOP,
    input      [31:0] Addr,
    input      [31:0] DataIn,
    output reg [31:0] DataOut
);


    reg [7:0] ram [262144];

    always @(negedge clk) begin
        if (WrEn) begin
            case (MemOP)
                3'b000: begin // sb
                    ram[Addr] <= DataIn[7:0];
                end
                3'b001: begin // sh
                    ram[Addr]         <= DataIn[7:0];
                    ram[Addr + 32'd1] <= DataIn[15:8];
                end
                3'b010: begin // sw
                    ram[Addr]         <= DataIn[7:0];
                    ram[Addr + 32'd1] <= DataIn[15:8];
                    ram[Addr + 32'd2] <= DataIn[23:16];
                    ram[Addr + 32'd3] <= DataIn[31:24];
                end
                default: ;
            endcase
        end
    end

    always @(posedge clk)begin
        case (MemOP)
            3'b000: begin // lb
                DataOut <= {{24{ram[Addr][7]}}, ram[Addr]};
            end

            3'b001: begin // lh
                DataOut <= {{16{ram[Addr + 1][7]}}, ram[Addr + 1], ram[Addr]};
            end

            3'b010: begin // lw
                DataOut <= {ram[Addr + 3], ram[Addr + 2], ram[Addr + 1], ram[Addr]};
            end

            3'b100: begin // lbu
                DataOut <= {24'b0, ram[Addr]};
            end

            3'b101: begin // lhu
                DataOut <= {16'b0, ram[Addr + 1], ram[Addr]};
            end

            default: DataOut <= 32'b0;
        endcase
    end



    // initial begin
    //     $readmemh("mem/temp.mem",ram);
    // end

endmodule
