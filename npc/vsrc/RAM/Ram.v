module Ram (
    input             clk,
    input             WrEn,
    input      [2:0]  MemOP,
    input      [31:0] Addr,
    input      [31:0] DataIn,
    output reg [31:0] DataOut
);


    reg [7:0] ram [396512];

    always @(posedge clk) begin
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

    wire to_cpp_MemOp = {{5{0}}, MemOP};
    always @(*)begin
        DataOut = ram_read(to_cpp_MemOp, Addr);
    end

initial begin
    $readmemh("mem/sum.mem",ram);
end
endmodule


// DPI here
import "DPI-C" function int unsigned ram_read (input byte to_cpp_MemOP, input int unsigned Addr);
