`include "contr_signal.svh"
module Branch_Cond(
    input      [2:0] Branch,
    input      [0:0] Zero,
    input      [0:0] Less,

    output reg [0:0] PCAsrc,
    output reg [0:0] PCBsrc
);

    always_comb begin
        case(Branch)
			// NOTE: normal case
            `branch_normal:begin // default case, which is PC + 4
                PCAsrc = 0;
                PCBsrc = 0;
            end

			// NOTE: J type
            `jal: begin // jal: PC + imm
                PCAsrc = 1;
                PCBsrc = 0;
            end
            `jalr: begin // jalr: PC + rs
                PCAsrc = 1;
                PCBsrc = 1;
            end

			// NOTE: B type( eq/neq part )
            `beq: begin // beq
                if(Zero == 0) begin // if not eq, PC + 4
                    PCAsrc = 0;
                    PCBsrc = 0;
                end
                else begin         // if eq, PC + imm
                    PCAsrc = 1;
                    PCBsrc = 0;
                end
            end
            `bneq: begin // bneq(beq reverse)
                if(Zero == 0) begin // if not eq, PC + imm
                    PCAsrc = 1;
                    PCBsrc = 0;
                end
                else begin          // if eq, PC + 4
                    PCAsrc = 0;
                    PCBsrc = 0;
                end
            end

			// NOTE: B type( less/big part )
			// NOTE: in these case, signed/unsigned comp flag is set in other module
            `bless: begin // blt / bltu
                if(Less == 0) begin // PC + 4
                    PCAsrc = 0;
                    PCBsrc = 0;
                end
                else begin          // PC + imm
                    PCAsrc = 1;
                    PCBsrc = 0;
                end
            end

            `bbig: begin // bge / bgeu
                if(Less == 0) begin // PC + imm
                    PCAsrc = 1;
                    PCBsrc = 0;
                end
                else begin          // PC + 4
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
