`include "contr_signal.svh"

module Decoder (
    /* verilator lint_off UNUSEDSIGNAL */
	input [31: 0] inst,
    /* verilator lint_on UNUSEDSIGNAL */

    // contr signal
    output reg  [2:0] ExtOP,
    output reg  [1:0] DatatoReg,

    output reg        RegWr,
    output reg        MemWr,
    output reg  [2:0] MemOP,

    output reg        ALUAsrc,
    output reg  [1:0] ALUBsrc,
    output reg  [3:0] ALUctr,

    output reg  [2:0] Branch,

    output reg        CsrWr,
    output reg  [3:0] CSR_ALUctr,
    output reg  [3:0] CSR_addr_sel,
	output reg  [1:0] csr_jump
);

    wire [4:0] op     ;
    wire [2:0] func3  ;
    wire       func7_5;

	assign op      = inst[6:2];
	assign func3   = inst[14:12];
	assign func7_5 = inst[30];

    always @(*) begin
		// NOTE: this is the default signal, always remember them in mind!!
        ExtOP     = `immI;           // immI

        RegWr     = `NOT_WRITE;      // not write
        DatatoReg = `ALU;            // choose ALU res

        MemWr     = `NOT_WRITE;      // not write
        MemOP     = `len_W;          // load word

        Branch    = `branch_normal;  // PC + 4

        ALUAsrc   = `RS1;
        ALUBsrc   = `RS2;
        ALUctr    = `ADD;

		CsrWr        = `NOT_WRITE;
		CSR_addr_sel = `CSR_ADDR_USE_INST;
		CSR_ALUctr   = `CSR_ALU_A;
		csr_jump     = `NOCSR_INT;
		// NOTE: this is the default signal, always remember them in mind!!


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
				if (inst[31: 7] == 0) begin // ecall
					CSR_addr_sel = `CSR_ADDR_USE_MEPC;
					CSR_ALUctr   = `CSR_ALU_PC;
					CsrWr        = `WRITE;
					csr_jump     = `ECALL_INT;
				end
				else if (inst[31: 7] == 6307840) begin // mret
					csr_jump     = `MRET_INT;
				end
				else if (inst[31: 7] == 8192) begin // ebreak
                	Esystem(8'h02);
				end
				else begin
					case (func3)
						3'b001:begin DatatoReg = `CSR; RegWr = `WRITE; CsrWr = `WRITE; CSR_ALUctr = `CSR_ALU_A ; end // CSRRW
						3'b010:begin DatatoReg = `CSR; RegWr = `WRITE; CsrWr = `WRITE; CSR_ALUctr = `CSR_ALU_OR; end // CSRRS
						default:;
					endcase
				end
            end

            default:;
        endcase
    end

endmodule

// DPI here
import "DPI-C" function void Esystem (input byte Eflag);
