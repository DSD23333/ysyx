`include "contr_signal.svh"

import "DPI-C" function void assert_irq();

module Decoder (
    /* verilator lint_off UNUSEDSIGNAL */
    input  [31:0] inst,
    /* verilator lint_on UNUSEDSIGNAL */

    // Immediate
    output reg [2:0] ExtOP,
    output reg [1:0] DatatoReg,

    // Register / Memory
    output reg       RegWr,
    output reg       MemWr,
    output reg       MemRe,
    output reg [2:0] MemOP,

    // ALU
    output reg       ALUAsrc,
    output reg [1:0] ALUBsrc,
    output reg [3:0] ALUctr,

    // Branch
    output reg [2:0] Branch,

    // CSR / Trap
    output reg       CsrWr,
    output reg [3:0] CSR_ALUctr,
    output reg [3:0] trap
);

    wire [4:0] op;
    wire [2:0] func3;
    wire [6:0] func7;

    reg legal_inst;

    assign op    = inst[6:2];
    assign func3 = inst[14:12];
    assign func7 = inst[31:25];


    always @(*) begin

        // =========================================================
        // this act as nop
        // =========================================================

        ExtOP     = `immI;
        DatatoReg = `ALU;

        RegWr     = `NOT_WRITE;
        MemWr     = `NOT_WRITE;
        MemRe     = `NOT_READ;
        MemOP     = `len_W;

        ALUAsrc   = `RS1;
        ALUBsrc   = `RS2;
        ALUctr    = `ADD;

        Branch    = `branch_normal;

        CsrWr      = `NOT_WRITE;
        CSR_ALUctr = `CSR_ALU_A;

        trap       = `NO_TRAP;

        legal_inst = 1'b1;

        case (op)

            // =================================================
            // LUI
            // =================================================
            5'b01101: begin
                ExtOP   = `immU;
                RegWr   = `WRITE;
                ALUAsrc = `RS1;
                ALUBsrc = `IMM;
                ALUctr  = `B;
            end

            // =================================================
            // AUIPC
            // =================================================
            5'b00101: begin
                ExtOP   = `immU;
                RegWr   = `WRITE;
                ALUAsrc = `PC;
                ALUBsrc = `IMM;
                ALUctr  = `ADD;
            end

            // =================================================
            // OP-IMM
            // =================================================
            5'b00100: begin
                ExtOP   = `immI;
                RegWr   = `WRITE;
                ALUAsrc = `RS1;
                ALUBsrc = `IMM;
                case (func3)

                    3'b000: ALUctr = `ADD;      // ADDI
                    3'b010: ALUctr = `LESS_S;   // SLTI
                    3'b011: ALUctr = `LESS_U;   // SLTIU
                    3'b100: ALUctr = `XOR;      // XORI
                    3'b110: ALUctr = `OR;       // ORI
                    3'b111: ALUctr = `AND;      // ANDI

                    3'b001: begin               // SLLI
                        if (func7 == 7'b0000000)
                            ALUctr = `SHIFT_L;
                        else
                            legal_inst = 1'b0;
                    end
                    3'b101: begin               // SRLI / SRAI
                        case (func7)
                            7'b0000000:
                                ALUctr = `LOGIC_R;
                            7'b0100000:
                                ALUctr = `ARITH_R;
                            default:
                                legal_inst = 1'b0;
                        endcase
                    end
                    default: legal_inst = 1'b0;
                endcase
            end


            // =================================================
            // OP (R-Type)
            // =================================================
            5'b01100: begin
                ExtOP   = `immI;
                RegWr   = `WRITE;
                ALUAsrc = `RS1;
                ALUBsrc = `RS2;
                case (func3)
                    3'b000: begin               // ADD / SUB
                        case (func7)
                            7'b0000000:
                                ALUctr = `ADD;
                            7'b0100000:
                                ALUctr = `SUB;
                            default:
                                legal_inst = 1'b0;
                        endcase
                    end

                    3'b001: begin               // SLL
                        if (func7 == 7'b0000000)
                            ALUctr = `SHIFT_L;
                        else
                            legal_inst = 1'b0;
                    end

                    3'b010: begin               // SLT
                        if (func7 == 7'b0000000)
                            ALUctr = `LESS_S;
                        else
                            legal_inst = 1'b0;
                    end

                    3'b011: begin               // SLTU
                        if (func7 == 7'b0000000)
                            ALUctr = `LESS_U;
                        else
                            legal_inst = 1'b0;
                    end

                    3'b100: begin               // XOR
                        if (func7 == 7'b0000000)
                            ALUctr = `XOR;
                        else
                            legal_inst = 1'b0;
                    end

                    3'b101: begin               // SRL / SRA
                        case (func7)
                            7'b0000000:
                                ALUctr = `LOGIC_R;
                            7'b0100000:
                                ALUctr = `ARITH_R;
                            default:
                                legal_inst = 1'b0;
                        endcase
                    end

                    3'b110: begin               // OR
                        if (func7 == 7'b0000000)
                            ALUctr = `OR;
                        else
                            legal_inst = 1'b0;
                    end

                    3'b111: begin               // AND
                        if (func7 == 7'b0000000)
                            ALUctr = `AND;
                        else
                            legal_inst = 1'b0;
                    end

                    default: legal_inst = 1'b0;
                endcase
            end


            // =================================================
            // JAL
            // =================================================
            5'b11011: begin
                ExtOP   = `immJ;
                RegWr   = `WRITE;
                Branch  = `jal;
                ALUAsrc = `PC;
                ALUBsrc = `FOUR;
                ALUctr  = `ADD;
            end

            // =================================================
            // JALR
            // =================================================
            5'b11001: begin
                if (func3 == 3'b000) begin
                    ExtOP   = `immI;
                    RegWr   = `WRITE;
                    Branch  = `jalr;
                    ALUAsrc = `PC;
                    ALUBsrc = `FOUR;
                    ALUctr  = `ADD;
                end
                else begin
                    legal_inst = 1'b0;
                end
            end

            // =================================================
            // BRANCH
            // =================================================
            5'b11000: begin
                ExtOP   = `immB;
                ALUAsrc = `RS1;
                ALUBsrc = `RS2;
                case (func3)
                    3'b000: begin Branch = `beq;   ALUctr = `LESS_S; end
                    3'b001: begin Branch = `bneq;  ALUctr = `LESS_S; end
                    3'b100: begin Branch = `bless; ALUctr = `LESS_S; end
                    3'b101: begin Branch = `bbig;  ALUctr = `LESS_S; end
                    3'b110: begin Branch = `bless; ALUctr = `LESS_U; end
                    3'b111: begin Branch = `bbig;  ALUctr = `LESS_U; end
                    default: legal_inst = 1'b0;
                endcase
            end

            // =================================================
            // LOAD
            // =================================================
            5'b00000: begin
                ExtOP     = `immI;
                RegWr     = `WRITE;
                MemRe     = `READ;
                DatatoReg = `MEM;
                ALUAsrc   = `RS1;
                ALUBsrc   = `IMM;
                ALUctr    = `ADD;
                case (func3)
                    3'b000: MemOP = `len_B;     // LB
                    3'b001: MemOP = `len_H;     // LH
                    3'b010: MemOP = `len_W;     // LW
                    3'b100: MemOP = `len_BU;    // LBU
                    3'b101: MemOP = `len_HU;    // LHU
                    default: legal_inst = 1'b0;
                endcase
            end

            // =================================================
            // STORE
            // =================================================

            5'b01000: begin
                ExtOP   = `immS;
                MemWr   = `WRITE;
                ALUAsrc = `RS1;
                ALUBsrc = `IMM;
                ALUctr  = `ADD;
                case (func3)
                    3'b000: MemOP = `len_B;     // SB
                    3'b001: MemOP = `len_H;     // SH
                    3'b010: MemOP = `len_W;     // SW
                    default: legal_inst = 1'b0;
                endcase
            end

            // =================================================
            // csr operation and trap
            // =================================================

            5'b11100: begin
                if (inst == 32'h0000_0073) begin
                    trap = `ECALL_INT;
                end
                else if (inst == 32'h0010_0073) begin
                    trap = `EBREAK_INT;
                end
                else if (inst == 32'h3020_0073) begin
                    trap = `MRET_INT;
                end

                else begin
                    case (func3)
                        3'b001: begin           // CSRRW
                            DatatoReg  = `CSR;
                            RegWr      = `WRITE;
                            CsrWr      = `WRITE;
                            CSR_ALUctr = `CSR_ALU_A;
                        end
                        3'b010: begin           // CSRRS
                            DatatoReg  =  `CSR;
                            RegWr      =  `WRITE;
                            CsrWr      =  `WRITE;
                            CSR_ALUctr = `CSR_ALU_OR;
                        end
                        default: legal_inst = 1'b0;
                    endcase
                end
            end

            default: legal_inst = 1'b0;


        endcase
        if (!legal_inst) begin
            assert_irq();
        end
    end

endmodule

