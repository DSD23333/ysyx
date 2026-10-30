`include "contr_signal.svh"

module Contr_Gen (
    input  wire [4:0] op,       // since we use 32I, and the low 2 bits is useless
    input  wire [2:0] func3,      // func3
    input  wire       func7_5,    // func7[5]
    input  wire       inst_20,    // inst[20] for system

    // contr signal
    output reg  [2:0] ExtOP,
    output reg        RegWr,
    output reg  [2:0] Branch,
    output reg        DatatoReg,
    output reg        MemWr,
    output reg  [2:0] MemOP,
    output reg        ALUAsrc,
    output reg  [1:0] ALUBsrc,
    output reg  [3:0] ALUctr,
    
    // for ecall and ebreak
    output reg  [7:0] Eflag
);

    always @(*) begin
        // every time init with default to avoid latch
		// this consider as nop which just goto pc + 4
        ExtOP     = `immI;           // immI
        RegWr     = `NOT_WRITE;      // not write
        Branch    = `branch_normal;  // PC + 4
        DatatoReg = `ALU;            // choose ALU res
        MemWr     = `NOT_WRITE;      // not write
        MemOP     = `len_W;          // load word
        ALUAsrc   = `RS1;
        ALUBsrc   = `RS2;
        ALUctr    = `ADD;
        Eflag     = 8'h00;

        case (op)
            // -------------------------------------------------------------
            // LUI (01101) & AUIPC (00101)
            // -------------------------------------------------------------

            5'b01101: begin // lui
				ExtOP     = `immU;
				RegWr     = `WRITE;
                ALUAsrc   = `RS1;
                ALUBsrc   = `IMM;
                ALUctr    = `B;
            end
            5'b00101: begin // auipc
				ExtOP     = `immU;
				RegWr     = `WRITE;
                ALUAsrc   = `PC;
                ALUBsrc   = `IMM;
                ALUctr    = `ADD;
            end

            // -------------------------------------------------------------
            // I-Type ALU-I  (00100)
            // -------------------------------------------------------------
            5'b00100: begin
                ExtOP    = `immI;
                RegWr    = `WRITE;
                ALUAsrc  = `RS1;
                ALUBsrc  = `IMM;

                case (func3)
                    3'b000:  ALUctr = `ADD;
                    3'b010:  ALUctr = `LESS_S;
                    3'b011:  ALUctr = `LESS_U;
                    3'b100:  ALUctr = `XOR;
                    3'b110:  ALUctr = `OR;
                    3'b111:  ALUctr = `AND;
                    3'b001:  ALUctr = `SHIFT_L;
                    3'b101:  ALUctr = (func7_5) ? `ARITH_R : `LOGIC_R; // srai / srli
                    default: ALUctr = `ADD;
                endcase
            end

            // -------------------------------------------------------------
            // R-Type ALU (01100)
            // -------------------------------------------------------------
            5'b01100: begin
                ExtOP     = `immI;
                RegWr     = `WRITE;
                ALUAsrc   = `RS1;
                ALUBsrc   = `RS2;

                case (func3)
                    3'b000: ALUctr  = (func7_5) ? `SUB : `ADD; // sub / add
                    3'b001: ALUctr  = `SHIFT_L;
                    3'b010: ALUctr  = `LESS_S;
                    3'b011: ALUctr  = `LESS_U;
                    3'b100: ALUctr  = `XOR;
                    3'b101: ALUctr  = (func7_5) ? `ARITH_R : `LOGIC_R; // sra / srl
                    3'b110: ALUctr  = `OR;
                    3'b111: ALUctr  = `AND;
                    default: ALUctr = `ADD;
                endcase
            end

            // -------------------------------------------------------------
            // JAL (11011) & JALR (11001)
            // -------------------------------------------------------------
            5'b11011: begin // jal
                ExtOP     = `immJ;
                RegWr     = `WRITE;
                Branch    = `jal;
                ALUAsrc   = `PC;
                ALUBsrc   = `FOUR;
                ALUctr    = `ADD;
            end
            5'b11001: begin // jalr
                ExtOP     = `immI;
                RegWr     = `WRITE;
                Branch    = `jalr;
                ALUAsrc   = `PC;
                ALUBsrc   = `FOUR;
                ALUctr    = `ADD;
            end

            // -------------------------------------------------------------
            // Branch (11000)
            // -------------------------------------------------------------
            5'b11000: begin
                ExtOP     = `immB;
                ALUAsrc   = `RS1;
                ALUBsrc   = `RS2;

                case (func3)
                    3'b000: begin Branch = `beq;   ALUctr = `LESS_S; end
                    3'b001: begin Branch = `bneq;  ALUctr = `LESS_S; end 
                    3'b100: begin Branch = `bless; ALUctr = `LESS_S; end 
                    3'b101: begin Branch = `bbig;  ALUctr = `LESS_S; end 
                    3'b110: begin Branch = `bless; ALUctr = `LESS_U; end 
                    3'b111: begin Branch = `bbig;  ALUctr = `LESS_U; end 
                    default: begin Branch = `branch_normal; ALUctr = `ADD; end
                endcase
            end

            // -------------------------------------------------------------
            // Load  (00000)
            // -------------------------------------------------------------
            5'b00000: begin
                ExtOP     = `immI;
                RegWr     = `WRITE;
                DatatoReg = `MEM;
                ALUAsrc   = `RS1;
                ALUBsrc   = `IMM;
                ALUctr    = `ADD;

                case (func3)
                    3'b000: MemOP = `len_B;  // lb
                    3'b001: MemOP = `len_H;  // lh
                    3'b010: MemOP = `len_W;  // lw
                    3'b100: MemOP = `len_BU; // lbu
                    3'b101: MemOP = `len_HU; // lhu
                    default: MemOP = `len_W;
                endcase
            end

            // -------------------------------------------------------------
            // Store  (01000)
            // -------------------------------------------------------------
            5'b01000: begin
                ExtOP    = `immS;
                MemWr    = `WRITE;
                ALUAsrc  = `RS1;
                ALUBsrc  = `IMM;
                ALUctr   = `ADD;

                case (func3)
                    3'b000: MemOP = `len_B; // sb
                    3'b001: MemOP = `len_H; // sh
                    3'b010: MemOP = `len_W; // sw
                    default: MemOP = `len_W;
                endcase
            end

            // -------------------------------------------------------------
            // ecall & ebreak (11100)
            // -------------------------------------------------------------
            5'b11100: begin
                case(inst_20)
                    1'b0: begin Eflag = 8'h01; Esystem(Eflag); end // ecall
                    1'b1: begin Eflag = 8'h02; Esystem(Eflag); end // ebreak
                endcase
            end

            default: begin
				// do nothing, since we avoid latch at the begining of this
				// case blk
            end
        endcase
    end

endmodule

// DPI here
import "DPI-C" function void Esystem (input byte Eflag);
